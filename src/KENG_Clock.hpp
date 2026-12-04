#pragma once

#include "KENG_Calendar.hpp"

namespace KENG {
    enum class ClockSpeed : ui8 {
        ONE = 100,
        TWO = 70,
        THREE = 40,
        FOUR = 15,
        FIVE = 6,
        SIX = 1,
    };

    class Clock {
        private:
            llui daysPassed = 0;
            ClockSpeed currentSpeed = ClockSpeed::ONE;
            Calendar calendar;
            bool isPaused = true;
        public:
            Clock(void);
            ~Clock(void);

            bool Update(void); // return if a monthly tick has passed -> notify for other updates 

            void SetSpeed(ClockSpeed spd);

            ClockSpeed GetSpeed(void);

            bool IsPaused(void);

            void TogglePause(void);

            llui GetDaysPassed(void);

            std::string SpeedName(ClockSpeed spd);

            Calendar& GetCalendar(void);
    };
} // KENG