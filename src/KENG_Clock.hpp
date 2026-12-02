#pragma once

#include "KENG_Utils.hpp"

namespace KENG {
    enum class ClockSpeed : ui8 {
        ONE = 0,
        TWO,
        THREE,
        FOUR,
        FIVE
    };

    class Clock {
        private:
            llui daysPassed = 0;
            ClockSpeed currentSpeed = ClockSpeed::ONE;
            bool isPaused = true;
        public:
            Clock(void);
            ~Clock(void);

            void Update(void);

            void SetSpeed(ClockSpeed spd);

            ClockSpeed GetSpeed(void);

            bool IsPaused(void);

            void TogglePause(void);

            llui GetDaysPassed(void);
    };
} // KENG