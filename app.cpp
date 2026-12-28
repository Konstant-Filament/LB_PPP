
#include "app.h"
#include "date.h"
#include <sstream>

namespace
{
    bool parseWorkingDays(
        const std::string& text,
        int& workingDays)
    {
        if (text.empty())
            return false;

        std::size_t position = 0;
        bool negative = false;

        if (text[position] == '-' || text[position] == '+')
        {
            negative = text[position] == '-';
            ++position;
        }

        if (position == text.size())
            return false;

        int value = 0;

        for (; position < text.size(); ++position)
        {
            char ch = text[position];

            if (ch < '0' || ch > '9')
                return false;

            int digit = ch - '0';

            if (value > (1000000 - digit) / 10)
                return false;

            value = value * 10 + digit;
        }

        workingDays = negative ? -value : value;

        return true;
    }
}

std::string process(const std::string& input)
{
    std::istringstream inputStream(input);

    std::string dateText;
    std::string daysText;
    std::string extraText;

    if (!(inputStream >> dateText))
    {
        return "Помилка: порожній ввід. "
               "Введіть дату та кількість робочих днів.\n";
    }

    if (!(inputStream >> daysText))
    {
        return "Помилка: після дати вкажіть "
               "кількість робочих днів.\n";
    }

    if (inputStream >> extraText)
    {
        return "Помилка: після кількості робочих днів "
               "є зайві дані.\n";
    }

    Date startDate{};

    if (!parseDate(dateText, startDate))
    {
        return "Помилка: дата має бути реальною та записаною "
               "у форматі ДД.ММ.РРРР.\n";
    }

    int workingDays = 0;

    if (!parseWorkingDays(daysText, workingDays))
    {
        return "Помилка: кількість робочих днів має бути "
               "цілим числом від -1000000 до 1000000.\n";
    }

    std::vector<Date> holidays;

    if (!loadHolidays("holidays.txt", holidays))
    {
        return "Помилка: не вдалося завантажити "
               "файл святкових днів.\n";
    }

    Date deadline{};

    if (!calculateDeadline(
            startDate,
            workingDays,
            holidays,
            deadline))
    {
        return "Помилка: кінцева дата виходить за "
               "підтримуваний діапазон років 0001-9999.\n";
    }
    std::ostringstream output;

    output << "Початкова дата: "
           << formatDate(startDate) << '\n';

    output << "Кількість робочих днів: "
           << workingDays << '\n';

    output << "Кінцева дата: "
           << formatDate(deadline) << '\n';

    return output.str();
}
