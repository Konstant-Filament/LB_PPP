
#include "date.h"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <vector>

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

    bool moveToNextDay(Date& date)
    {
        if (date.day < daysInMonth(date.month, date.year))
        {
            ++date.day;
            return true;
        }

        date.day = 1;

        if (date.month < 12)
        {
            ++date.month;
            return true;
        }

        if (date.year < 9999)
        {
            date.month = 1;
            ++date.year;
            return true;
        }

        return false;
    }

    bool moveToPreviousDay(Date& date)
    {
        if (date.day > 1)
        {
            --date.day;
            return true;
        }

        if (date.month > 1)
        {
            --date.month;
            date.day = daysInMonth(date.month, date.year);
            return true;
        }

        if (date.year > 1)
        {
            --date.year;
            date.month = 12;
            date.day = 31;
            return true;
        }

        return false;
    }

    int weekdaySundayZero(const Date& date)
    {
        // 0 — воскресенье, 1 — понедельник, ..., 6 — суббота.
        static const int offsets[] = {
            0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4
        };

        int year = date.year;

        if (date.month < 3)
            --year;

        return (year + year / 4 - year / 100 + year / 400 +
                offsets[date.month - 1] + date.day) % 7;
    }
    bool isHoliday(
    const Date& date,
    const std::vector<Date>& holidays)
    {
        for (const Date& holiday : holidays)
        {
            if (date.day == holiday.day &&
                date.month == holiday.month &&
                date.year == holiday.year)
            {
                return true;
            }
        }

        return false;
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

bool isWeekend(const Date& date)
{
    if (!isValidDate(date))
        return false;

    const int weekday = weekdaySundayZero(date);

    return weekday == 0 || weekday == 6;
}
bool loadHolidays(
    const std::string& filename,
    std::vector<Date>& holidays)
{
    std::ifstream file(filename);

    if (!file.is_open())
        return false;

    holidays.clear();

    std::string line;

    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        Date holiday{};

        if (!parseDate(line, holiday))
            return false;

        holidays.push_back(holiday);
    }

        return file.eof();
}

bool calculateDeadline(
    const Date& startDate,
    int workingDays,
    const std::vector<Date>& holidays,
    Date& resultDate)
{
    if (!isValidDate(startDate))
        return false;

    resultDate = startDate;

    long long remaining = workingDays;

    while (remaining != 0)
    {
        bool moved = false;

        if (remaining > 0)
            moved = moveToNextDay(resultDate);
        else
            moved = moveToPreviousDay(resultDate);

        if (!moved)
            return false;

        if (!isWeekend(resultDate) &&
            !isHoliday(resultDate, holidays))
        {
            if (remaining > 0)
                --remaining;
            else
                ++remaining;
        }
    }

    return true;
}