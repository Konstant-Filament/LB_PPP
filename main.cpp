#include "app.h"

#include <iostream>
#include <string>

int main()
{
    std::cout << "ПЛАНУВАЛЬНИК ДЕДЛАЙНІВ\n";

    std::cout << "Введіть початкову дату та кількість "
                 "робочих днів\n";

    std::cout << "у форматі ДД.ММ.РРРР N: ";

    std::string input;
    std::getline(std::cin, input);

    std::cout << process(input);

    return 0;
}