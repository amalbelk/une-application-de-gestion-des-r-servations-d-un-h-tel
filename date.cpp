#include "date.h"

#include <stdexcept>
#include <string>

bool Date::isDate(int year, int month, int day) {
    if (year < 2026 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth = 31;

    if (month == 2) {
        bool leapYear = (year % 400 == 0) ||
                        (year % 4 == 0 && year % 100 != 0);
        daysInMonth = leapYear ? 29 : 28;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        daysInMonth = 30;
    }

    return day <= daysInMonth;
}

Date::Date(int year, int month, int day)
    : year_(year), month_(month), day_(day) {
    if (!isDate(year, month, day)) {
        throw std::invalid_argument(
            "Invalid date: " + std::to_string(year) + "/" +
            std::to_string(month) + "/" + std::to_string(day));
    }
}

int Date::year() const {
    return year_;
}

int Date::month() const {
    return month_;
}

int Date::day() const {
    return day_;
}