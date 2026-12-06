#include "date.h"
#include <iomanip>
#include <sstream>

namespace
{
    bool isDigits(const std::string& text)
    {
        if (text.empty())
            return false;

        for (char ch : text)
        {
            if (ch < '0' || ch > '9')
                return false;
        }

        return true;
    }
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
bool parseDate(const std::string& text, Date& date)
{
    if (text.size() != 10 ||
        text[2] != '.' ||
        text[5] != '.')
    {
        return false;
    }

    const std::string dayText = text.substr(0, 2);
    const std::string monthText = text.substr(3, 2);
    const std::string yearText = text.substr(6, 4);

    if (!isDigits(dayText) ||
        !isDigits(monthText) ||
        !isDigits(yearText))
    {
        return false;
    }

    date.day =
        (dayText[0] - '0') * 10 +
        (dayText[1] - '0');

    date.month =
        (monthText[0] - '0') * 10 +
        (monthText[1] - '0');

    date.year =
        (yearText[0] - '0') * 1000 +
        (yearText[1] - '0') * 100 +
        (yearText[2] - '0') * 10 +
        (yearText[3] - '0');

    return isValidDate(date);
}
std::string formatDate(const Date& date)
{
    std::ostringstream output;

    output << std::setfill('0')
           << std::setw(2) << date.day << '.'
           << std::setw(2) << date.month << '.'
           << std::setw(4) << date.year;

    return output.str();
}