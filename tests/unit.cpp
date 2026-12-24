#include "worker.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
int count = 0;
void check(bool ok, const char* name) {
    if (!ok) throw std::runtime_error(name);
    std::cout << "OK " << ++count << ". " << name << '\n';
}
template<typename F>
bool rejects(F action) {
    try { action(); }
    catch (const std::invalid_argument&) { return true; }
    return false;
}
}

int main() {
    try {
        WORKER w;
        check(w.salary() == 0 && w.hireYear() == currentYear(), "Конструктор по умолчанию");
        WORKER a(" Миронова ", "А. В.", "Старший преподаватель", 92000, 2018);
        WORKER b("Орлов", "И. С.", "Методист", 2021);
        WORKER c("Лебедева", "Е. П.", "Инженер", 86000, 2024);
        check(a.surname() == "Миронова" && a.salary() == 92000 &&
              a.position() == "Старший преподаватель" && a.initials() == "А. В." &&
              a.hireYear() == 2018, "Полный конструктор и удаление краевых пробелов");
        check(b.salary() == 0 && b.hireYear() == 2021, "Конструктор без зарплаты");
        w.setSurname("Марков");
        w.setInitials("П. А.");
        w.setPosition("Доцент");
        w.setSalary(85000);
        w.setHireYear(2015);
        std::ostringstream stream;
        w.print(stream);
        check(stream.str() == "Марков П. А. | Доцент | 85000 руб. | 2015", "Изменение и вывод полей");
        check(a.experience(2026) == 8 && a.experience(2018) == 0, "Разность лет");
        check(selectSurnames({a,b,c},2026,5) == std::vector<std::string>{"Миронова"},
              "Стаж 8, 5 и 2 года при пороге 5");
        check(selectSurnames({a,b,c},2026,8).empty(), "Ни один стаж не превышает порог");
        check(selectSurnames({},2026,0).empty(), "Пустой массив");
        check(selectSurnames({a,b,a},2026,0) ==
              std::vector<std::string>{"Миронова","Орлов","Миронова"}, "Порядок и повторы");
        check(rejects([&]{ w.setSalary(-1); }) && w.salary() == 85000, "Защита зарплаты при ошибке");
        check(rejects([&]{ w.setPosition("  "); }) && w.position() == "Доцент", "Пустая должность");
        check(rejects([&]{ w.setHireYear(currentYear()+1); }) &&
              rejects([&]{ w.setHireYear(1899); }), "Год приёма за границами");
        check(rejects([&]{ a.experience(2017); }), "Расчёт до приёма");
        check(rejects([&]{ selectSurnames({a},2026,-1); }), "Отрицательный порог");
    } catch (const std::exception& e) {
        std::cerr << "Ошибка теста: " << e.what() << '\n';
        return 1;
    }
}
