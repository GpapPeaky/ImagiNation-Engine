#include "KENG_Clock.hpp"

namespace KENG {
    Clock::Clock(void) {}
    Clock::~Clock(void) {}

    void Clock::Update(void) {
        daysPassed++;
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
}