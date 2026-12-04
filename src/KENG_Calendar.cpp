#include "KENG_Calendar.hpp"

namespace KENG {
    // No leap years, like most grand-strategy games. See note below.
    static const ui8 days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    static const char* monthNames[12] = {
        "January","February","March","April","May","June",
        "July","August","September","October","November","December"
    };

    ui8 Calendar::DaysInMonth(ui8 m) {
        return days[m - 1];
    }

    bool Calendar::AdvanceDay(void) {
        if (++day > DaysInMonth(month)) {
            day = 1;
            AdvanceMonth();

            return true;
        }

        return false;
    }

    void Calendar::AdvanceMonth(void) {
        if (++month > 12) {
            month = 1;
            AdvanceYear();
        }
    }

    void Calendar::AdvanceYear(void) {
        year++;
    }

    ui8  Calendar::GetDay(void)   const { return day; }
    ui8  Calendar::GetMonth(void) const { return month; }
    llui Calendar::GetYear(void)  const { return year; }

    std::string Calendar::MonthName(void) const {
        return monthNames[month - 1];
    }

    std::string Calendar::ToString(void) const {
        return std::to_string(day) + " " + MonthName() + " " + std::to_string(year);
    }
}