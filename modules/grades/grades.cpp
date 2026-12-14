#include "grades.h"
#include "common.h"
namespace {
    void show(const Rows& rows, const string& id = "") {
        bool found = false;
        for (const auto& g : rows) {
            if (g.size() != 3 || (!id.empty() && g[0] != id)) continue;
            found = true;
            cout << g[0] << " | " << g[1] << " | " << g[2] << '\n';
        }

        if (!found) cout << "Нет оценок.\n";
    }

    void add(Rows& rows) {
        string id = ask("ID студента: ");

        if (!exists(load("students.csv"), id)) {
            cout << "Студент не найден.\n"; return;
        }

        string subject = ask("Предмет: ");

        if (!valid(subject)) throw runtime_error("Некорректный предмет");
            for (const auto& g : rows)
        if (g.size() == 3 && g[0] == id && g[1] == subject) {
            cout << "Оценка уже есть.\n"; return;
        }  

        int mark = number("Оценка (0-10): ", 0, 10);
        rows.push_back({id, subject, to_string(mark)});
        save("grades.csv", rows); cout << "Добавлено.\n";
    }  

    void change(Rows& rows, bool deleting) {
        string id = ask("ID: "), subject = ask("Предмет: ");
        auto it = find_if(rows.begin(), rows.end(), [&](const Row& g) {
        return g.size() == 3 && g[0] == id && g[1] == subject;
        });

        if (it == rows.end()) { cout << "Не найдено.\n"; return; }
        
        if (deleting) {
            if (!number("Удалить? 1/0: ", 0, 1)) return;
            rows.erase(it);
        } else (*it)[2] = to_string(number("Новая оценка: ", 0, 10));
        
        save("grades.csv", rows); cout << "Сохранено.\n";
    }

    void average(const Rows& rows) {
        string id = ask("ID: ");
        
        if (!exists(load("students.csv"), id)) {
        cout << "Студент не найден.\n"; return;
        }
        
        int count = 0, sum = 0; bool debt = false;
        
        for (const auto& g : rows) {
            if (g.size() != 3 || g[0] != id) continue;
        
            size_t p; int mark = stoi(g[2], &p);
            
            if (p != g[2].size() || mark < 0 || mark > 10)
            throw runtime_error("Ошибка в CSV");
            
            sum += mark; ++count; debt = debt || mark < 4;
        }
        
        if (!count) { cout << "Нет оценок.\n"; return; }
    
        cout << fixed << setprecision(2) << "Средний балл: "
         << double(sum) / count << "\nЗадолженность: "
         << (debt ? "Есть" : "Нет") << '\n';
    }

    }
    void gradesMenu() {
    while (true) {
        cout << "\n1. Все оценки  2. Добавить  3. Изменить\n"
             << "4. Удалить  5. По студенту  6. Средний балл\n0. Назад\n";
        int c = number("Выбор: ", 0, 6);

        if (!c) return;
        
        try {
            Rows rows = load("grades.csv");
            if (c == 1) show(rows);
            if (c == 2) add(rows);
            if (c == 3) change(rows, false);
            if (c == 4) change(rows, true);
            if (c == 5) {
                string id = ask("ID: ");
                if (exists(load("students.csv"), id)) show(rows, id);
                else cout << "Студент не найден.\n";
            }
            
            if (c == 6) average(rows);
        } catch (const exception& e) { cout << e.what() << '\n'; }
    }
}

