#include "worker.hpp"
#include <ctime>
#include <ostream>
#include <stdexcept>
#include <utility>

namespace {
std::string required(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        throw std::invalid_argument("Заполните текстовое поле.");
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}
}

int currentYear() {
    const auto now = std::time(nullptr);
    const auto* local = std::localtime(&now);
    if (!local) throw std::runtime_error("Не удалось определить текущий год.");
    return local->tm_year + 1900;
}

WORKER::WORKER() : WORKER("Не указана", "—", "Не указана", 0, currentYear()) {}

WORKER::WORKER(std::string surname, std::string initials, std::string position, int year)
    : WORKER(std::move(surname), std::move(initials), std::move(position), 0, year) {}

WORKER::WORKER(std::string surname, std::string initials, std::string position,
               int salary, int year) {
    setSurname(surname);
    setInitials(initials);
    setPosition(position);
    setSalary(salary);
    setHireYear(year);
}

void WORKER::setSurname(const std::string& value) { surname_ = required(value); }
void WORKER::setInitials(const std::string& value) { initials_ = required(value); }
void WORKER::setPosition(const std::string& value) { position_ = required(value); }

void WORKER::setSalary(int rubles) {
    if (rubles < 0) throw std::invalid_argument("Зарплата не может быть отрицательной.");
    salary_ = rubles;
}

void WORKER::setHireYear(int year) {
    if (year < 1900 || year > currentYear())
        throw std::invalid_argument("Год приёма должен быть от 1900 до текущего года.");
    hireYear_ = year;
}

int WORKER::experience(int referenceYear) const {
    if (referenceYear < hireYear_)
        throw std::invalid_argument("Расчётный год раньше года приёма.");
    return referenceYear - hireYear_;
}

void WORKER::print(std::ostream& out) const {
    out << surname_ << ' ' << initials_ << " | " << position_
        << " | " << salary_ << " руб. | " << hireYear_;
}

std::vector<std::string> selectSurnames(const std::vector<WORKER>& staff,
                                        int referenceYear, int threshold) {
    if (threshold < 0) throw std::invalid_argument("Порог стажа не может быть отрицательным.");
    std::vector<std::string> result;
    for (const auto& worker : staff) {
        if (worker.experience(referenceYear) > threshold)
            result.push_back(worker.surname());
    }
    return result;
}
