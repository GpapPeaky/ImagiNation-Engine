#include "KENG_Clock.hpp"

namespace KENG {
    Clock::Clock(void) {}
    Clock::~Clock(void) {}

    // On da clockie 🗣️🗣️🗣️🗣️🗣️🗣️
    bool Clock::Update(void) {
        daysPassed++;
        return calendar.AdvanceDay();
    }

    ClockSpeed Clock::GetSpeed(void) {
        return currentSpeed;
    }

    void Clock::SetSpeed(ClockSpeed spd) {
        currentSpeed = spd;
    }

    bool Clock::IsPaused(void) {
        return isPaused;
    }

    void Clock::TogglePause(void) {
        isPaused = !isPaused;
    }

    llui Clock::GetDaysPassed(void) {
        return daysPassed;
    }

    std::string Clock::SpeedName(ClockSpeed spd) {
        switch(spd) {
            case ClockSpeed::ONE:
                return "ONE";
            case ClockSpeed::TWO:
                return "TWO";
            case ClockSpeed::THREE:
                return "THREE";
            case ClockSpeed::FOUR:
                return "FOUR";
            case ClockSpeed::FIVE:
                return "FIVE";
            case ClockSpeed::SIX:
                return "SIX";
            default:
                return "BAD";
        }
    }

    Calendar& Clock::GetCalendar(void) {
        return calendar;
    }
}