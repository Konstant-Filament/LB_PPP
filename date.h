#ifndef DEADLINE_DATE_H
#define DEADLINE_DATE_H

#include <string>

struct Date
{
    int day;
    int month;
    int year;
};

bool isValidDate(const Date& date);

#endif