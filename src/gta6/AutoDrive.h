// The vehicle drives itself: to the map's waypoint, or around with no end.
// The game's own driver does it, from commands given to the player's
// character; what's here is what goes around them: which order to give, that
// the vehicle really gets closer, and that it ends when it should. The way it's
// asked for (the driving flag that follows the map's route, a road near the
// waypoint, CLEAR_PED_TASKS to end) comes from Kerosene's documented Auto
// Drive; the code is ViceX's own. The vehicle keeps orders of its own, which
// CLEAR_PED_TASKS leaves: 2.1.1's first build gave the wheel back and the
// vehicle still held the accelerator and the brake. Nothing here depends on Windows or runs by
// itself: GameActionsMore.cpp calls Step on the game's thread, only while on.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#include "gta6/NativeHashes.h"

namespace vicex::gta6::autodrive {

constexpr std::uint64_t kWander = 0x62CC82FFB7FEBD6A;         // TASK_VEHICLE_DRIVE_WANDER(ped, vehicle, speed, flags, bool)
constexpr std::uint64_t kDriveToCoord = 0x9A6288581D5D55D0;   // TASK_VEHICLE_DRIVE_TO_COORD(ped, vehicle, place, speed, 1, 0, flags, stop at, -1f)
constexpr std::uint64_t kCruiseSpeed = 0x82CE26F7A3647B42;    // SET_DRIVE_TASK_CRUISE_SPEED(ped, speed)
constexpr std::uint64_t kDrivingStyle = 0x827750982531E41C;   // SET_DRIVE_TASK_DRIVING_STYLE(ped, flags)
constexpr std::uint64_t kRoadNear = 0x34DBCCABDC3002B3;       // GET_CLOSEST_VEHICLE_NODE_WITH_HEADING(place, out, out, 1, 3f, 0)
constexpr std::uint64_t kInSeat = 0x8F49AC9944BF22DD;         // GET_PED_IN_VEHICLE_SEAT(vehicle, seat, -1 the driver's)
constexpr std::uint64_t kModelIsBoat = 0xA48BC4EA86630383;    // IS_THIS_MODEL_A_BOAT(model), and the ones like it
constexpr std::uint64_t kModelIsJetski = 0xB9874E62FB539C94;
constexpr std::uint64_t kModelIsHeli = 0x6241EB3F464A92E9;
constexpr std::uint64_t kModelIsPlane = 0x535078529427C5E3;

// The vehicle's own two lists of orders. The game empties both, in this order,
// when it hands a vehicle back to the player; the second also lets go of the
// accelerator and the brake.
constexpr std::uint64_t kClearVehicleOrders = 0x6C140CF048131153;   // CLEAR_VEHICLE_TASKS(vehicle)
constexpr std::uint64_t kClearVehicleControls = 0x7283AAD6EBE439B3; // _CLEAR_VEHICLE_TASKS_IMMEDIATELY(vehicle)

constexpr std::uint32_t kFollowRoute = 0x4000000;  // a driving flag: along the route the map draws to the waypoint

constexpr float kThere = 15.0f;          // metres from the end: arrived
constexpr float kLastStretch = 80.0f;    // from here on, slowly
constexpr float kLastSpeed = 11.0f;      // m/s
constexpr float kPastEnd = 40.0f;        // this much further than the closest it came: it drove past
constexpr float kMoved = 25.0f;          // the waypoint moved, or the vehicle got closer
constexpr float kRoadWithin = 120.0f;    // a road further than this from the waypoint isn't the one
constexpr unsigned long long kLookEvery = 250;       // ms
constexpr unsigned long long kStill = 8000;          // standing still this long, it's stuck...
constexpr unsigned long long kStillCalm = 25000;     // ...or at a red light, when it stops at them
constexpr unsigned long long kNoStart = 5000;       // it hasn't moved at all since it was asked: that way doesn't work
constexpr unsigned long long kNoCloser = 45000;      // driving this long without getting closer
constexpr unsigned long long kArmAnyway = 3000;      // a driving key still held from before counts from here on
constexpr unsigned long long kBrakeFor = 4000;
constexpr unsigned long long kRestyle = 500;         // after the last change of style
constexpr int kMostStuck = 3;

struct Style {
    float speed = 28.0f;         // m/s
    std::uint32_t flags = 786603;
    bool straight = false;       // straight at the waypoint first, off the road
    bool patient = true;         // it stops at red lights
};

enum class Goal { None, Waypoint, Around };
// How it's being taken there, tried one after another.
enum class Way { Route, Road, Straight, Around };

// What happened, for the player and the log.
enum class Event {
    None,
    Going, GoingAround,                                  // it started
    NoSeat, NotACar, NoWaypoint, AlreadyThere,           // it didn't
    Arrived, YouDrive, LeftSeat, WaypointGone, Stuck,    // it ended
    OtherWay                                             // still on, asked for in another way
};

inline std::uint64_t Slot(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
inline float FromSlot(std::uint64_t slot, int half = 0) {
    const auto bits = static_cast<std::uint32_t>(slot >> (half * 32));
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

struct Place {
    float x = 0.0f, y = 0.0f, z = 0.0f;
    std::uint64_t Xy() const { return Slot(x) | Slot(y) << 32; }
    bool Ok() const { return std::isfinite(x) && std::isfinite(y) && std::isfinite(z); }
};
inline float Flat(const Place& a, const Place& b) { return std::hypot(a.x - b.x, a.y - b.y); }

// `call(hash, {arguments}, out)` runs a command, with its result in out[4];
// false when the game doesn't have it. References are two slots.
class Driver {
public:
    bool On() const { return goal_ != Goal::None; }
    Goal Now() const { return goal_; }
    Way By() const { return way_; }
    float Left() const { return left_; }     // metres to the waypoint, at the last look
    float Speed() const { return speed_; }   // m/s, at the last look

    template <typename Call>
    Event Start(Goal goal, const Style& style, const std::uint64_t me[2], const std::uint64_t car[2], unsigned long long now, Call&& call) {
        if (On()) End(me, car_, call);
        if (car[0] == 0 || !AtTheWheel(me, car, call)) return Event::NoSeat;
        if (!DrivesOnRoads(car, call)) return Event::NotACar;
        *this = Driver();
        style_ = wanted_ = style;
        car_[0] = car[0], car_[1] = car[1];
        if (goal == Goal::Waypoint) {
            Place at, to;
            if (!PlaceOf(car, at, call)) return Event::NoSeat;
            if (!Waypoint(at, to, call)) return Event::NoWaypoint;
            if (Flat(at, to) < kThere) return Event::AlreadyThere;
            Aim(to, at, call);
        } else {
            way_ = Way::Around;
        }
        goal_ = goal;
        began_ = now;
        Order(me, call);
        return goal == Goal::Waypoint ? Event::Going : Event::GoingAround;
    }

    // Takes the order away, from you and from the vehicle: the one it drives,
    // or `car` when it isn't on. Not CLEAR_PED_TASKS_IMMEDIATELY: that one
    // throws you out of the seat.
    template <typename Call>
    void End(const std::uint64_t me[2], const std::uint64_t car[2], Call&& call) {
        std::uint64_t out[4] = {};
        const std::uint64_t vehicle[2] = {On() ? car_[0] : car[0], On() ? car_[1] : car[1]};
        call(native::kClearPedTasks, {me[0], me[1], 0, 0}, out);
        LetGo(vehicle, call);
        goal_ = Goal::None;
        braking_ = 0;
    }

    // `style`: as it's set in the menu now. `yours`: a driving key or the
    // controller's stick or triggers are held.
    template <typename Call>
    Event Step(const Style& style, const std::uint64_t me[2], const std::uint64_t car[2], bool yours, unsigned long long now, Call&& call) {
        if (!On()) return Event::None;
        if (!yours) armed_ = true;
        if (yours && (armed_ || now - began_ > kArmAnyway)) return Finish(Event::YouDrive, me, call);
        if (now < next_) return Event::None;
        const unsigned long long since = looked_ == 0 ? 0 : std::min<unsigned long long>(now - looked_, 1000);
        looked_ = now;
        next_ = now + kLookEvery;
        if (car[0] != car_[0] || car[1] != car_[1] || !AtTheWheel(me, car, call)) return Finish(Event::LeftSeat, me, call);

        std::uint64_t out[4] = {};
        if (call(native::kIsPedDeadOrDying, {me[0], me[1], 1}, out) && (out[0] & 0xFF) != 0) {
            LetGo(car_, call);  // nobody left to take the other one from
            goal_ = Goal::None;
            return Event::None;
        }
        speed_ = call(native::kGetEntitySpeed, {car[0], car[1]}, out) && std::isfinite(FromSlot(out[0])) ? FromSlot(out[0]) : 0.0f;
        if (braking_ != 0) {
            const bool stopped = speed_ < 1.0f || now > braking_;
            call(native::kSetVehicleForwardSpeed, {car[0], car[1], Slot(stopped ? 0.0f : speed_ * 0.6f), 0}, out);
            if (stopped) goal_ = Goal::None, braking_ = 0;
            return stopped ? Event::Arrived : Event::None;
        }
        Place at;
        if (!PlaceOf(car, at, call)) return Event::None;
        if (Changed(style, now, me, at, call)) return Event::None;

        if (goal_ == Goal::Waypoint) {
            Place to;
            if (!Waypoint(at, to, call)) {
                // The game takes the waypoint away once you reach it.
                return left_ < kLastStretch ? Brake(now, me, call) : Finish(Event::WaypointGone, me, call);
            }
            if (Flat(to, to_) > kMoved) {
                Aim(to, at, call);
                Order(me, call);
                return Event::None;
            }
            // Far away, the roads by the waypoint may not have been loaded yet.
            if (!sawEnd_ && Flat(at, to_) < 250.0f) {
                sawEnd_ = true;
                const Place before = road_;
                road_ = Road(to_, at.z, call);
                if (way_ == Way::Road && Flat(before, road_) > 5.0f) Order(me, call);
            }
            left_ = Flat(at, to_);
            if (way_ != Way::Straight) left_ = std::min(left_, Flat(at, road_));
            if (left_ < kThere) return Brake(now, me, call);
            const bool last = left_ < kLastStretch;
            if (last != slow_) {
                slow_ = last;
                call(kCruiseSpeed, {me[0], me[1], Slot(Pace())}, out);
            }
            closest_ = std::min(closest_, left_);
            if (left_ < mark_ - kMoved) mark_ = left_, wasted_ = 0;
            else if (speed_ >= 3.0f) wasted_ += since;
            // Past the end of the route, or no route to follow at all.
            if (wasted_ >= kNoCloser || (closest_ < kLastStretch && left_ > closest_ + kPastEnd)) return Otherwise(me, call);
        }

        if (speed_ >= 1.0f) {
            // Rolling on from before the order isn't driving yet.
            if (rolling_ >= 4000) moved_ = true;
            still_ = 0;
            rolling_ += since;
            if (rolling_ >= 5000) stuck_ = 0;
            return Event::None;
        }
        rolling_ = 0;
        still_ += since;
        if (still_ < Patience()) return Event::None;
        return Otherwise(me, call);
    }

    // The vehicle's own orders, away. One that's gone is left alone by the game.
    template <typename Call>
    static void LetGo(const std::uint64_t car[2], Call&& call) {
        std::uint64_t out[4] = {};
        if (car[0] == 0) return;
        call(kClearVehicleOrders, {car[0], car[1]}, out);
        call(kClearVehicleControls, {car[0], car[1]}, out);
    }

private:
    template <typename Call>
    static bool AtTheWheel(const std::uint64_t me[2], const std::uint64_t car[2], Call&& call) {
        std::uint64_t out[4] = {};
        if (car[0] == 0) return false;
        // A game without the command: being in it is all that can be told.
        return !call(kInSeat, {car[0], car[1], 0xFFFFFFFFu}, out) || out[1] == me[1];
    }
    template <typename Call>
    static bool DrivesOnRoads(const std::uint64_t car[2], Call&& call) {
        std::uint64_t model[4] = {}, out[4] = {};
        if (!call(native::kGetEntityModel, {car[0], car[1]}, model)) return true;
        for (std::uint64_t is : {kModelIsBoat, kModelIsJetski, kModelIsHeli, kModelIsPlane}) {
            if (call(is, {model[0]}, out) && (out[0] & 0xFF) != 0) return false;
        }
        return true;
    }
    template <typename Call>
    static bool PlaceOf(const std::uint64_t car[2], Place& at, Call&& call) {
        std::uint64_t out[4] = {};
        if (!call(native::kGetEntityCoords, {car[0], car[1], 0}, out)) return false;
        at = {FromSlot(out[0]), FromSlot(out[0], 1), FromSlot(out[1])};
        return at.Ok();
    }
    template <typename Call>
    static bool Waypoint(const Place& at, Place& to, Call&& call) {
        std::uint64_t out[4] = {};
        if (!call(native::kIsWaypointActive, {}, out) || (out[0] & 0xFF) == 0) return false;
        if (!call(native::kGetWaypointCoords, {}, out)) return false;
        to = {FromSlot(out[0]), FromSlot(out[0], 1), FromSlot(out[1])};
        // The map often has no height for it.
        if (!std::isfinite(to.z) || std::fabs(to.z) < 0.01f || to.z < -100.0f || to.z > 2000.0f) to.z = at.z;
        return to.Ok();
    }
    // The road nearest the waypoint: the game's driver keeps to roads, and
    // circles a place that isn't on one. The waypoint itself when none is near.
    template <typename Call>
    static Place Road(const Place& to, float carZ, Call&& call) {
        Place best = to;
        float nearest = kRoadWithin;
        for (float z : {to.z, carZ}) {
            alignas(16) float node[8] = {}, heading[4] = {};
            std::uint64_t out[4] = {};
            if (!call(kRoadNear, {to.Xy(), Slot(z), reinterpret_cast<std::uint64_t>(node), reinterpret_cast<std::uint64_t>(heading), 1,
                                  Slot(3.0f), 0}, out) || (out[0] & 0xFF) == 0) {
                continue;
            }
            const Place found{node[0], node[1], node[2]};
            if (!found.Ok() || Flat(found, to) >= nearest) continue;
            nearest = Flat(found, to);
            best = found;
        }
        return best;
    }

    // How long it may stand still. One that never set off isn't waiting at a
    // red light; with another way to try, it's tried soon.
    unsigned long long Patience() const {
        if (!moved_) return way_ == Way::Route || way_ == Way::Straight ? kNoStart : kStill;
        return style_.patient ? kStillCalm : kStill;
    }

    float Pace() const { return slow_ ? std::min(style_.speed, kLastSpeed) : style_.speed; }

    template <typename Call>
    void Aim(const Place& to, const Place& at, Call&& call) {
        to_ = to;
        road_ = Road(to, at.z, call);
        way_ = style_.straight ? Way::Straight : Way::Route;
        left_ = closest_ = mark_ = Flat(at, to);
        slow_ = sawEnd_ = false;
        wasted_ = still_ = rolling_ = 0;
        stuck_ = 0;
    }

    template <typename Call>
    void Order(const std::uint64_t me[2], Call&& call) {
        std::uint64_t out[4] = {};
        const std::uint64_t pace = Slot(Pace());
        moved_ = false;
        if (way_ == Way::Around || way_ == Way::Route) {
            const std::uint32_t flags = style_.flags | (way_ == Way::Route ? kFollowRoute : 0u);
            call(kWander, {me[0], me[1], car_[0], car_[1], pace, flags, way_ == Way::Route ? 1u : 0u}, out);
            call(kDrivingStyle, {me[0], me[1], flags}, out);
        } else {
            const Place& end = way_ == Way::Road ? road_ : to_;
            call(kDriveToCoord, {me[0], me[1], car_[0], car_[1], end.Xy(), Slot(end.z), pace, 1, 0, style_.flags, Slot(kThere * 0.5f), Slot(-1.0f)}, out);
            call(kDrivingStyle, {me[0], me[1], style_.flags}, out);
        }
        call(kCruiseSpeed, {me[0], me[1], pace}, out);
    }

    // The speed goes to the order it has; another style is another order, once
    // the menu has stopped on it.
    template <typename Call>
    bool Changed(const Style& style, unsigned long long now, const std::uint64_t me[2], const Place& at, Call&& call) {
        if (style.speed != style_.speed) {
            std::uint64_t out[4] = {};
            style_.speed = style.speed;
            call(kCruiseSpeed, {me[0], me[1], Slot(Pace())}, out);
        }
        if (style.flags != wanted_.flags) wanted_ = style, restyle_ = now + kRestyle;
        if (restyle_ == 0 || now < restyle_) return false;
        restyle_ = 0;
        if (wanted_.flags == style_.flags) return false;
        const float speed = style_.speed;
        style_ = wanted_;
        style_.speed = speed;
        if (goal_ == Goal::Waypoint) Aim(to_, at, call);
        Order(me, call);
        return true;
    }

    // It doesn't get there like this: the next way, or the same again, a few times.
    template <typename Call>
    Event Otherwise(const std::uint64_t me[2], Call&& call) {
        const bool lost = still_ < Patience();
        still_ = rolling_ = wasted_ = 0;
        closest_ = mark_ = left_;
        if (way_ == Way::Straight) way_ = Way::Route;
        else if (way_ == Way::Route) way_ = Way::Road;
        else if (lost || ++stuck_ >= kMostStuck) return Finish(Event::Stuck, me, call);
        Order(me, call);
        return Event::OtherWay;
    }

    template <typename Call>
    Event Brake(unsigned long long now, const std::uint64_t me[2], Call&& call) {
        const Goal goal = goal_;
        End(me, car_, call);
        goal_ = goal;
        braking_ = now + kBrakeFor;
        return Event::None;
    }
    template <typename Call>
    Event Finish(Event why, const std::uint64_t me[2], Call&& call) {
        End(me, car_, call);
        return why;
    }

    Goal goal_ = Goal::None;
    Way way_ = Way::Route;
    Style style_, wanted_;
    std::uint64_t car_[2] = {};
    Place to_, road_;                 // the waypoint, and the road by it
    float left_ = 0.0f, closest_ = 0.0f, mark_ = 0.0f, speed_ = 0.0f;
    bool slow_ = false, armed_ = false, sawEnd_ = false, moved_ = false;
    int stuck_ = 0;
    unsigned long long began_ = 0, next_ = 0, looked_ = 0, braking_ = 0, restyle_ = 0;
    unsigned long long still_ = 0, rolling_ = 0, wasted_ = 0;  // ms
};

}  // namespace vicex::gta6::autodrive
