#include "students.h"
#include "common.h"
namespace {


    void show(const Rows& rows, const string& query = "") {
        bool found = false;
        for (const auto& s : rows) {
            if (s.size() != 5 || s[1].find(query) == string::npos)
                continue;
            found = true;
            cout << s[0] << " | " << s[1] << " | " << s[2]
                << " | курс " << s[3] << " | "
                << (s[4] == "1" ? "Бюджет" : "Платное") << '\n';
        }
        if (!found) cout << "Нет записей.\n";
    }

    Row readStudent(const string& id) {
        string name = ask("ФИО: ");
        string group = ask("Группа: ");
        if (!valid(name) || !valid(group))
            throw runtime_error("Некорректное ФИО или группа");
        int course = number("Курс (1-6): ", 1, 6);
        int budget = number("Бюджет 1, платное 0: ", 0, 1);
        return { id, name, group, to_string(course), to_string(budget) };
    }

    void add(Rows& rows) {
        int id = 0;
        for (const auto& s : rows)
            if (s.size() == 5) id = max(id, stoi(s[0]));
        rows.push_back(readStudent(to_string(id + 1)));
        save("students.csv", rows);
        cout << "Добавлено.\n";
    }

    void edit(Rows& rows) {
        string id = ask("ID: ");
        for (auto& s : rows) {
            if (s.size() == 5 && s[0] == id) {
                s = readStudent(id);
                save("students.csv", rows);
                cout << "Изменено.\n"; return;
            }
        }
        cout << "Студент не найден.\n";
    }

    void removeStudent(Rows& rows) {
        string id = ask("ID: ");
        auto it = find_if(rows.begin(), rows.end(), [&](const Row& s) {
            return s.size() == 5 && s[0] == id;
            });
        if (it == rows.end()) { cout << "Не найден.\n"; return; }
        for (const auto& g : load("grades.csv")) {
            if (!g.empty() && g[0] == id) {
                cout << "Сначала удалите оценки.\n"; return;
            }
        }
        if (!number("Удалить? 1/0: ", 0, 1)) return;
        rows.erase(it); save("students.csv", rows);
        cout << "Удалено.\n";
    }
}

void studentsMenu() {
    while (true) {
        cout << "\n1. Список  2. Добавить  3. Изменить\n"
            << "4. Удалить  5. Поиск  0. Назад\n";
        int c = number("Выбор: ", 0, 5);
        if (!c) return;
        try {
            Rows rows = load("students.csv");
            if (c == 1) show(rows);
            if (c == 2) add(rows);
            if (c == 3) edit(rows);
            if (c == 4) removeStudent(rows);
            if (c == 5) show(rows, ask("Часть ФИО: "));
        }
        catch (const exception& e) { cout << e.what() << '\n'; }
    }
}
