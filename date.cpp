#include "date.h"

namespace
{
    bool isLeapYear(int year)
    {
        return (year % 400 == 0) ||
               (year % 4 == 0 && year % 100 != 0);
    }

    int daysInMonth(int month, int year)
    {
        static const int days[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        if (month < 1 || month > 12)
            return 0;

        if (month == 2 && isLeapYear(year))
            return 29;

        return days[month - 1];
    }
}

bool isValidDate(const Date& date)
{
    if (date.year < 1 || date.year > 9999)
        return false;

    if (date.month < 1 || date.month > 12)
        return false;

    return date.day >= 1 &&
           date.day <= daysInMonth(date.month, date.year);
}