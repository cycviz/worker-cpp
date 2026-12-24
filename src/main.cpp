#include "worker.hpp"
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {
std::string readLine(const std::string& prompt) {
    for (;;) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line))
            throw std::runtime_error("Ввод прерван.");
        if (line.find_first_not_of(" \t\r") != std::string::npos) return line;
        std::cout << "Пустое поле. Повторите ввод.\n";
    }
}

int readInt(const std::string& prompt, int low, int high) {
    for (;;) {
        std::istringstream input(readLine(prompt));
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= low && value <= high)
            return value;
        std::cout << "Введите целое число от " << low << " до " << high << ".\n";
    }
}
}

int main() {
    try {
        const int year = currentYear();
        std::cout << "Отбор сотрудников по стажу. Расчётный год — " << year << ".\n";
        const int count = readInt("Количество сотрудников: ", 0, 100000);
        std::vector<WORKER> staff;
        staff.reserve(count);
        for (int i = 0; i < count; ++i) {
            std::cout << "\nСотрудник № " << i + 1 << '\n';
            const auto surname = readLine("Фамилия: ");
            const auto initials = readLine("Инициалы: ");
            const auto position = readLine("Должность: ");
            const int salary = readInt("Зарплата, руб.: ", 0, std::numeric_limits<int>::max());
            const int hireYear = readInt("Год приёма: ", 1900, year);
            staff.emplace_back(surname, initials, position, salary, hireYear);
        }
        const int threshold = readInt("\nПорог стажа, лет: ", 0, std::numeric_limits<int>::max());
        const auto names = selectSurnames(staff, year, threshold);
        std::cout << "\nРезультат\n";
        if (names.empty()) std::cout << "Сотрудников с таким стажем нет.\n";
        for (const auto& name : names) std::cout << name << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
