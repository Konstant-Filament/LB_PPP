#ifndef DEADLINE_DATE_H
#define DEADLINE_DATE_H

#include <string>
#include <vector>

struct Date
{
    int day;
    int month;
    int year;
};

bool isValidDate(const Date& date);
bool parseDate(const std::string& text, Date& date);
bool isWeekend(const Date& date);
std::string formatDate(const Date& date);

bool loadHolidays(
    const std::string& filename,
    std::vector<Date>& holidays
);

bool calculateDeadline(
    const Date& startDate,
    int workingDays,
    const std::vector<Date>& holidays,
    Date& resultDate
);

#endif