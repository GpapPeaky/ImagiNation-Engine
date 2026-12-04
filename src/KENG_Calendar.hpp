#pragma once

#include "KENG_Utils.hpp"
#include <string>

namespace KENG {
    class Calendar {
        private:
            ui8  day   = 1;
            ui8  month = 1;
            llui year  = 1215;

            static ui8 DaysInMonth(ui8 month);

        public:
            // Called once per day tick; rolls over month/year as needed
            bool AdvanceDay(void); // Note month tick
            void AdvanceMonth(void);
            void AdvanceYear(void);

            ui8  GetDay(void)   const;
            ui8  GetMonth(void) const;
            llui GetYear(void)  const;

            std::string MonthName(void) const;
            std::string ToString(void)  const;   // "3 March 1215"
    };
}