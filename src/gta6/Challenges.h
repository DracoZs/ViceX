#pragma once
// The rules of Chaos mode, the challenges and the drive timers, with nothing
// of the game in them, so the tests can play them through: when the next
// surprise comes, what a run at the wheel or a jump was worth, how cruise
// control corrects the speed, and the records and names kept as text.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace vicex::gta6 {

// ---------- Chaos mode ----------

// Counts down to the next surprise. The time that passes while the game loads
// or shows a scene doesn't count.
class ChaosClock {
public:
    // True when a surprise is due now. `seconds`: how often they come.
    bool Step(double dt, bool paused, double seconds) {
        if (seconds != every_) {
            every_ = seconds;
            left_ = left_ < 0.0 ? seconds : std::min(left_, seconds);
        }
        if (paused) return false;
        left_ -= std::clamp(dt, 0.0, 1.0);  // a long stall isn't play
        if (left_ > 0.0) return false;
        left_ = every_;
        return true;
    }
    void Reset() {
        left_ = -1.0;
        every_ = 0.0;
    }
    double Left() const { return std::max(0.0, left_); }

private:
    double left_ = -1.0, every_ = 0.0;
};

// Which of those that can come does: any but the last one, when there's
// another. -1: none can.
inline int PickSurprise(const std::vector<bool>& can, int last, unsigned random) {
    std::vector<int> open;
    for (int i = 0; i < static_cast<int>(can.size()); ++i) {
        if (can[static_cast<std::size_t>(i)]) open.push_back(i);
    }
    if (open.size() > 1) open.erase(std::remove(open.begin(), open.end(), last), open.end());
    return open.empty() ? -1 : open[random % open.size()];
}

// ---------- Survive the police ----------

class Survival {
public:
    enum class End { None, Escaped, Died, NoStars };

    void Start() {
        on_ = true;
        chased_ = false;
        seconds_ = 0.0;
        waited_ = 0.0;
    }
    void Stop() { on_ = false; }
    bool On() const { return on_; }
    bool Chased() const { return chased_; }  // the stars came: the clock runs
    double Seconds() const { return seconds_; }

    End Step(double dt, int stars, bool dead) {
        if (!on_) return End::None;
        dt = std::clamp(dt, 0.0, 1.0);
        if (!chased_) {
            waited_ += dt;
            if (stars > 0) chased_ = true;
            if (chased_ || waited_ < 6.0) return End::None;
            on_ = false;
            return End::NoStars;
        }
        if (dead || stars <= 0) {
            on_ = false;
            return dead ? End::Died : End::Escaped;
        }
        seconds_ += dt;
        return End::None;
    }

private:
    bool on_ = false, chased_ = false;
    double seconds_ = 0.0, waited_ = 0.0;
};

// ---------- At the wheel ----------

struct Spot3 {
    float x = 0.0f, y = 0.0f, z = 0.0f;
};

// The speed from where you've been over the last instants. The game moves you
// at its own frame rate, not at ours, so two looks alone are up to a tenth
// off: this is the slope of the line that fits all of them best.
class SpeedSampler {
public:
    static constexpr double kWindow = 0.4;  // seconds
    struct Reading {
        double at = 0.0;      // the middle of the window: the moment the speed is from
        double metres = 0.0;  // how far you'd driven then
        float speed = 0.0f;   // m/s
    };
    enum class Look { Moved, Early, Ok };  // moved by a teleport or a stall; not enough looks yet

    Look Add(double at, const Spot3& p, Reading& out) {
        bool jumped = false;
        if (!seen_.empty()) {
            const Sample& last = seen_.back();
            const double dt = at - last.at;
            if (dt <= 0.0) return Look::Early;
            const float moved = Between(last.p, p);
            jumped = dt > 1.0 || moved > 15.0f + 150.0f * static_cast<float>(dt);
            if (jumped) {
                seen_.clear();
            } else {
                metres_ += moved;
            }
        }
        seen_.push_back({at, metres_, p});
        while (seen_.size() > 2 && at - seen_[1].at >= kWindow) seen_.pop_front();
        if (jumped) return Look::Moved;
        if (at - seen_.front().at < kWindow * 0.75) return Look::Early;
        const auto n = static_cast<double>(seen_.size());
        double t = 0, m = 0, x = 0, y = 0, z = 0;
        for (const Sample& s : seen_) {
            t += s.at / n;
            m += s.metres / n;
            x += s.p.x / n;
            y += s.p.y / n;
            z += s.p.z / n;
        }
        double tt = 0, tx = 0, ty = 0, tz = 0;
        for (const Sample& s : seen_) {
            const double d = s.at - t;
            tt += d * d;
            tx += d * (s.p.x - x);
            ty += d * (s.p.y - y);
            tz += d * (s.p.z - z);
        }
        out = {t, m, static_cast<float>(std::sqrt(tx * tx + ty * ty + tz * tz) / tt)};
        return Look::Ok;
    }
    double Metres() const { return metres_; }  // driven since the last Reset
    void Reset() {
        seen_.clear();
        metres_ = 0.0;
    }

    static float Between(const Spot3& a, const Spot3& b) {
        const float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

private:
    struct Sample {
        double at, metres;
        Spot3 p;
    };
    std::deque<Sample> seen_;
    double metres_ = 0.0;
};

constexpr float kKmh100 = 100.0f / 3.6f, kKmh200 = 200.0f / 3.6f;

// Times each run from a standstill, and measures each stop from 100 km/h.
class DragTimer {
public:
    // 0: not reached in this run.
    struct Run {
        double to100 = 0.0, to200 = 0.0, to400m = 0.0;
        float at400m = 0.0f, top = 0.0f, metres = 0.0f;  // speeds in m/s
        float brake = 0.0f;                              // metres from 100 km/h to a stop
        bool Any() const { return to100 > 0.0 || to400m > 0.0 || brake > 0.0f; }
    };
    // What the last step finished, to say it and to keep the best.
    enum Done : unsigned { kNothing = 0, kTo100 = 1, kTo200 = 2, kTo400m = 4, kBraked = 8 };

    void Reset() {
        sampler_.Reset();
        Forget();
        run_ = {};
    }
    const Run& Now() const { return run_; }
    bool Running() const { return running_; }
    bool Ready() const { return still_; }  // standing still: the next move starts the clock
    double Elapsed(double at) const { return running_ ? at - from_ : 0.0; }

    unsigned Step(double at, const Spot3& p) {
        const double before = lastAt_, metresBefore = sampler_.Metres();
        lastAt_ = at;
        SpeedSampler::Reading now;
        const SpeedSampler::Look look = sampler_.Add(at, p, now);
        if (look == SpeedSampler::Look::Moved) Forget();  // that run doesn't count
        if (look != SpeedSampler::Look::Ok) return kNothing;
        const double metres = sampler_.Metres();
        const SpeedSampler::Reading was = read_ ? was_ : now;
        was_ = now;
        read_ = true;
        unsigned done = kNothing;

        if (now.speed < 0.3f) {
            if (braking_) {
                run_.brake = static_cast<float>(metres - brakeFrom_);
                done |= kBraked;
            }
            if (!still_ || now.speed < 0.1f) rest_ = p;
            braking_ = running_ = false;
            still_ = true;
        }
        if (still_) {
            // The clock starts when the car leaves its place, not when it's
            // known to be moving.
            if (SpeedSampler::Between(rest_, p) < 0.03f) {
                from_ = at;
                fromMetres_ = metres;
            } else if (now.speed > 1.0f) {
                still_ = false;
                running_ = true;
                run_ = {};
            }
        }
        if (running_) {
            // The moment a speed was crossed, between this reading and the last.
            const auto crossed = [&](float mark) {
                const double part = now.speed > was.speed ? std::clamp((mark - was.speed) / (now.speed - was.speed), 0.0f, 1.0f) : 1.0f;
                return std::max(0.001, was.at + (now.at - was.at) * part - from_);
            };
            run_.top = std::max(run_.top, now.speed);
            run_.metres = static_cast<float>(metres - fromMetres_);
            if (run_.to100 == 0.0 && now.speed >= kKmh100) {
                run_.to100 = crossed(kKmh100);
                done |= kTo100;
            }
            if (run_.to200 == 0.0 && now.speed >= kKmh200) {
                run_.to200 = crossed(kKmh200);
                done |= kTo200;
            }
            if (run_.to400m == 0.0 && run_.metres >= 400.0f) {
                const double moved = metres - metresBefore;
                const double part = moved > 0.0 ? std::clamp((fromMetres_ + 400.0 - metresBefore) / moved, 0.0, 1.0) : 1.0;
                run_.to400m = std::max(0.001, before + (at - before) * part - from_);
                run_.at400m = now.speed;
                done |= kTo400m;
            }
        }
        if (now.speed >= kKmh100) {
            braking_ = true;
            brakeFrom_ = now.metres;
            slowest_ = now.speed;
        } else if (braking_) {
            slowest_ = std::min(slowest_, now.speed);
            // Going again, or only coasting: that's no stop.
            if (now.speed > slowest_ + 3.0f || metres - brakeFrom_ > 400.0) braking_ = false;
        }
        return done;
    }

private:
    void Forget() {
        still_ = running_ = braking_ = read_ = false;
    }
    SpeedSampler sampler_;
    SpeedSampler::Reading was_;
    Run run_;
    Spot3 rest_;
    double lastAt_ = 0.0, from_ = 0.0, fromMetres_ = 0.0, brakeFrom_ = 0.0;
    float slowest_ = 0.0f;
    bool read_ = false, still_ = false, running_ = false, braking_ = false;
};

// A vehicle's jumps: how long it flew, how far and how high.
class JumpMeter {
public:
    struct Jump {
        float seconds = 0.0f, metres = 0.0f, height = 0.0f;
    };
    static constexpr double kLeast = 0.6, kMost = 20.0;  // a bump isn't a jump, and a plane isn't jumping

    // True on landing from one that counts.
    bool Step(double at, const Spot3& p, bool inAir, bool driving) {
        if (!driving) {
            flying_ = false;
            return false;
        }
        if (inAir) {
            if (!flying_) {
                flying_ = true;
                from_ = at;
                start_ = p;
                top_ = p.z;
            }
            top_ = std::max(top_, p.z);
            return false;
        }
        if (!flying_) return false;
        flying_ = false;
        const double seconds = at - from_;
        const float metres = std::hypot(p.x - start_.x, p.y - start_.y);
        // Nobody flies at 150 m/s: a teleport did that.
        if (seconds < kLeast || seconds > kMost || metres > 150.0f * static_cast<float>(seconds)) return false;
        last_ = {static_cast<float>(seconds), metres, top_ - start_.z};
        return true;
    }
    const Jump& Last() const { return last_; }

private:
    bool flying_ = false;
    double from_ = 0.0;
    Spot3 start_;
    float top_ = 0.0f;
    Jump last_;
};

// How much faster (or slower) the car should go right now, in m/s along its
// nose. `held`: the speed cruise control keeps, 0 for none; it follows your
// own while you accelerate and is dropped by the brake or a crash.
inline float CruiseChange(float& held, float speed, bool cruise, bool gas, bool brake, float limit, float dt) {
    if (!cruise || brake) held = 0.0f;
    if (cruise && gas) held = speed > 3.0f ? speed : 0.0f;
    float change = 0.0f;
    if (held > 0.0f && !gas && !brake) {
        if (speed < held * 0.5f) {
            held = 0.0f;  // it hit something
        } else if (speed < held) {
            change = std::min(held - speed, 8.0f * dt);
        }
    }
    if (limit > 0.0f) {
        if (held > limit) held = limit;
        // At the limit it just stops there; well over it, it slows down first.
        const float over = speed + change - limit;
        if (over > 0.0f) change -= over < 1.5f ? over : std::max(1.5f, 25.0f * dt);
    }
    return change;
}

// ---------- Records and names, as text ----------

// "name=number" lines: records.txt. What isn't one is left out.
using Records = std::map<std::string, double>;

inline Records ReadRecords(const std::string& text) {
    Records records;
    for (std::size_t from = 0; from < text.size();) {
        std::size_t end = text.find('\n', from);
        if (end == std::string::npos) end = text.size();
        const std::string line = text.substr(from, end - from);
        from = end + 1;
        const std::size_t equals = line.find('=');
        if (equals == std::string::npos || equals == 0) continue;
        const double value = std::strtod(line.c_str() + equals + 1, nullptr);
        if (std::isfinite(value) && value > 0.0) records[line.substr(0, equals)] = value;
    }
    return records;
}

inline std::string WriteRecords(const Records& records) {
    std::string text;
    char number[32];
    for (const auto& [name, value] : records) {
        std::snprintf(number, sizeof(number), "%.3f", value);
        text += name + "=" + number + "\n";
    }
    return text;
}

// Keeps `value` when it beats the one there. True: a new record.
inline bool KeepBest(Records& records, const std::string& name, double value, bool lowerWins) {
    if (!std::isfinite(value) || value <= 0.0) return false;
    const auto old = records.find(name);
    if (old != records.end() && (lowerWins ? value >= old->second : value <= old->second)) return false;
    records[name] = value;
    return true;
}

// "2:05", or "1:02:05".
inline std::string ClockText(double seconds) {
    const int all = std::max(0, static_cast<int>(seconds));
    char text[32];
    if (all >= 3600) {
        std::snprintf(text, sizeof(text), "%d:%02d:%02d", all / 3600, all / 60 % 60, all % 60);
    } else {
        std::snprintf(text, sizeof(text), "%d:%02d", all / 60, all % 60);
    }
    return text;
}

}  // namespace vicex::gta6
