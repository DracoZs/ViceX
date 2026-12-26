// Taking a vehicle's trackers off, a look at a time. A vehicle the game has
// just made has no list of parts yet, and the game's own removal faults on it
// (LarpMoreBetter, 2026-12-25: three spawns in a row, and ViceX stopped using
// the removal for the rest of the session while still saying "done"). So: wait
// until the list is there and still, take the trackers off, and look again
// before saying anything. Nothing here depends on Windows.
#pragma once

namespace vicex::gta6 {

class TrackerWork {
public:
    struct Look {
        int items = 0;     // parts on the vehicle; 0 or less: its list isn't there (yet)
        int trackers = 0;  // of them, trackers
    };
    enum class Do {
        Wait,        // look again in a moment
        TakeOff,     // the game's own removal, as its Pay 'n' Spray does it
        TakeOffOld,  // the other way: out of the vehicle's list
        End,         // see Result()
    };
    enum class Result { Working, Removed, NoTracker, Stuck, NoList };

    Do Next(const Look& look) {
        if (result_ != Result::Working) return Do::End;
        if (look.items <= 0) {
            items_ = 0;
            return ++blind_ >= kMostBlind ? End(Result::NoList) : Do::Wait;
        }
        if (look.items != items_ && moving_ < kMostMoving) {  // still being put together
            items_ = look.items;
            ++moving_;
            return Do::Wait;
        }
        if (look.trackers == 0) return End(tried_ == 0 ? Result::NoTracker : Result::Removed);
        if (tried_ == 0) found_ = look.trackers;
        ++tried_;
        if (tried_ == 1) return Do::TakeOff;
        if (tried_ == 2) return Do::TakeOffOld;
        return tried_ > kMostTries ? End(Result::Stuck) : Do::Wait;
    }
    Result Ended() const { return result_; }
    int Found() const { return found_; }

    static constexpr int kMostBlind = 60;  // looks without a list
    static constexpr int kMostMoving = 30;
    static constexpr int kMostTries = 5;

private:
    Do End(Result result) {
        result_ = result;
        return Do::End;
    }
    Result result_ = Result::Working;
    int items_ = 0, blind_ = 0, moving_ = 0, tried_ = 0, found_ = 0;
};

}  // namespace vicex::gta6
