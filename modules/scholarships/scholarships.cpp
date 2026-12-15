#include "scholarships.h"
#include "common.h"

namespace {

double baseAmount() {
    Rows r = load("settings.csv");
    if (r.size() != 1 || r[0].size() != 1)
        throw runtime_error("Ошибка settings.csv");
    size_t p; double b = stod(r[0][0], &p);
    if (p != r[0][0].size() || !isfinite(b) || b <= 0 || b > 1000000)
        throw runtime_error("Некорректная база");
    return b;
}

string money(double x) {
    ostringstream s; s << fixed << setprecision(2) << x;
    return s.str();
}

void changeBase() {
    string s = ask("Новая база: ");
    replace(s.begin(), s.end(), ',', '.');
    size_t p; double b = stod(s, &p);
    if (p != s.size() || !isfinite(b) || b < 0.01 || b > 1000000)
        throw runtime_error("Некорректная сумма");
    save("settings.csv", {{money(b)}});
    cout << "База сохранена.\n";
}

Rows calculate() {
    Rows students = load("students.csv"), grades = load("grades.csv");
    double base = baseAmount(); Rows results;
    for (const auto& s : students) {
        if (s.size() != 5) throw runtime_error("Ошибка students.csv");
        int count = 0, sum = 0; bool debt = false;
        for (const auto& g : grades) {
            if (g.size() != 3) throw runtime_error("Ошибка grades.csv");
            if (g[0] != s[0]) continue;
            size_t p; int mark = stoi(g[2], &p);
            if (p != g[2].size() || mark < 0 || mark > 10)
                throw runtime_error("Некорректная оценка");
            sum += mark; ++count; debt = debt || mark < 4;
        }
        double avg = count ? double(sum) / count : 0;
        double k = 0; string reason;
        if (s[4] != "1") reason = "Платное обучение";
        else if (!count) reason = "Нет оценок";
        else if (debt) reason = "Задолженность";
        else if (avg >= 9) { k = 1.5; reason = "Повышенная"; }
        else if (avg >= 8) { k = 1.25; reason = "Повышенная"; }
        else if (avg >= 6) { k = 1; reason = "Базовая"; }
        else reason = "Низкий балл";
        results.push_back({s[0], s[1], s[2], money(avg),
            money(round(base * k * 100) / 100), reason});
    }
    return results;
}

void show() {
    int recipients = 0; double total = 0;
    for (const auto& r : calculate()) {
        cout << r[1] << " | " << r[3] << " | " << r[4]
             << " BYN | " << r[5] << '\n';
        double amount = stod(r[4]);
        total += amount; if (amount > 0) ++recipients;
    }
    cout << "Стипендиатов: " << recipients
         << "\nОбщий фонд: " << money(total) << " BYN\n";
}

void exportResults() {
    Rows r = calculate();
    r.insert(r.begin(), {"ID", "ФИО", "Группа", "Средний балл",
        "Стипендия", "Основание"});
    save("scholarships.csv", r);
    cout << "Экспорт выполнен.\n";
}

}

void scholarshipsMenu() {
    while (true) {
        cout << "\n1. Рассчитать  2. Изменить базу\n"
             << "3. Экспорт CSV  0. Назад\n";
        int c = number("Выбор: ", 0, 3);
        if (!c) return;
        try {
            if (c == 1) show();
            if (c == 2) changeBase();
            if (c == 3) exportResults();
        } catch (const exception& e) { cout << e.what() << '\n'; }
    }
}
