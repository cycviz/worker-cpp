#pragma once
#include <iosfwd>
#include <string>
#include <vector>

// Одна запись. Зарплата хранится в целых рублях, стаж — в календарных годах.
class WORKER {
public:
    WORKER();
    WORKER(std::string surname, std::string initials, std::string position, int year);
    WORKER(std::string surname, std::string initials, std::string position,
           int salary, int year);
    ~WORKER() = default;

    const std::string& surname() const { return surname_; }
    const std::string& initials() const { return initials_; }
    const std::string& position() const { return position_; }
    int salary() const { return salary_; }
    int hireYear() const { return hireYear_; }

    void setSurname(const std::string& value);
    void setInitials(const std::string& value);
    void setPosition(const std::string& value);
    void setSalary(int rubles);
    void setHireYear(int year);
    int experience(int referenceYear) const;
    void print(std::ostream& out) const;

private:
    std::string surname_, initials_, position_;
    int salary_ = 0;
    int hireYear_ = 0;
};

int currentYear();
std::vector<std::string> selectSurnames(const std::vector<WORKER>& staff,
                                        int referenceYear, int threshold);
