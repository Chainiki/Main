
#include "common.h"
#include "rating.h"

struct RatingStudent
{
    string id;
    string name;
    string group;
    double average;
    double scholarship;
};

// Получение базовой суммы стипендии
static double getRatingBase()
{
    Rows settings = loadCSV("settings.csv");

    if (!settings.empty() && !settings[0].empty())
    {
        try
        {
            double base = stod(settings[0][0]);

            if (isfinite(base) && base > 0)
                return base;
        }
        catch (...)
        {
        }
    }

    return 150.0;
}

// Формирование рейтинга студентов
static vector<RatingStudent> buildRating(
    const string& group = "")
{
    Rows students = loadCSV("students.csv");
    Rows grades = loadCSV("grades.csv");

    vector<RatingStudent> result;

    double base = getRatingBase();

    for (const auto& student : students)
    {
        if (student.size() < 5)
            continue;

        if (!group.empty() && student[2] != group)
            continue;

        double sum = 0;
        int count = 0;
        bool debt = false;

        for (const auto& grade : grades)
        {
            if (grade.size() < 3)
                continue;

            if (grade[0] != student[0])
                continue;

            try
            {
                size_t pos = 0;
                int mark = stoi(grade[2], &pos);

                if (pos != grade[2].size())
                    continue;

                if (mark < 0 || mark > 10)
                    continue;

                sum += mark;
                count++;

                if (mark < 4)
                    debt = true;
            }
            catch (...)
            {
                continue;
            }
        }

        double average = 0;

        if (count > 0)
            average = sum / count;

        double scholarship = 0;

        if (student[4] == "1" && !debt && count > 0)
        {
            if (average >= 9)
                scholarship = base * 1.5;
            else if (average >= 8)
                scholarship = base * 1.25;
            else if (average >= 6)
                scholarship = base;
        }

        scholarship = round(scholarship * 100) / 100;

        result.push_back({
            student[0],
            student[1],
            student[2],
            average,
            scholarship
            });
    }

    // Сортировка по убыванию среднего балла
    stable_sort(
        result.begin(),
        result.end(),
        [](const RatingStudent& a,
            const RatingStudent& b)
        {
            return a.average > b.average;
        }
    );

    return result;
}

// Вывод рейтинга в консоль
static void showRating(const string& group = "")
{
    vector<RatingStudent> rating = buildRating(group);

    if (rating.empty())
    {
        cout << "\nСтуденты не найдены.\n";
        return;
    }

    int recipients = 0;
    double total = 0;

    cout << "\n========================================\n";
    cout << "           РЕЙТИНГ СТУДЕНТОВ\n";
    cout << "========================================\n\n";

    cout << fixed << setprecision(2);

    for (size_t i = 0; i < rating.size(); i++)
    {
        const auto& student = rating[i];

        cout << i + 1 << ". "
            << student.name << "\n";

        cout << "   Группа: " << student.group
            << " | Средний балл: " << student.average
            << " | Стипендия: " << student.scholarship
            << " BYN\n\n";

        if (student.scholarship > 0)
            recipients++;

        total += student.scholarship;
    }

    cout << "----------------------------------------\n";
    cout << "Всего студентов: " << rating.size() << "\n";
    cout << "Стипендиатов: " << recipients << "\n";
    cout << "Общий фонд: " << total << " BYN\n";
    cout << "----------------------------------------\n";
}

// Экспорт рейтинга в CSV
static void exportRating()
{
    vector<RatingStudent> rating = buildRating();

    ofstream file("rating.csv");

    if (!file.is_open())
    {
        cout << "\nОшибка создания файла.\n";
        return;
    }

    file << "\xEF\xBB\xBF";

    file << "Место;ID;ФИО;Группа;"
        << "Средний балл;Стипендия\n";

    file << fixed << setprecision(2);

    for (size_t i = 0; i < rating.size(); i++)
    {
        const auto& student = rating[i];

        file << i + 1 << ";"
            << student.id << ";"
            << student.name << ";"
            << student.group << ";"
            << student.average << ";"
            << student.scholarship << "\n";
    }

    file.close();

    if (file.fail())
        cout << "\nОшибка сохранения файла.\n";
    else
        cout << "\nРейтинг сохранён в rating.csv\n";
}

// Главное меню модуля
void ratingMenu()
{
    while (true)
    {
        cout << "\n================================\n";
        cout << "       РЕЙТИНГ СТУДЕНТОВ\n";
        cout << "================================\n\n";

        cout << "1. Общий рейтинг\n";
        cout << "2. Рейтинг по группе\n";
        cout << "3. Экспорт рейтинга в CSV\n";
        cout << "0. Выход\n\n";

        cout << "Ваш выбор: ";

        string choice;

        if (!getline(cin, choice))
            return;

        if (choice == "1")
        {
            showRating();
        }
        else if (choice == "2")
        {
            string group;

            cout << "Введите номер группы: ";
            getline(cin, group);

            if (!group.empty())
                showRating(group);
            else
                cout << "Введите номер группы.\n";
        }
        else if (choice == "3")
        {
            exportRating();
        }
        else if (choice == "0")
        {
            return;
        }
        else
        {
            cout << "\nНекорректный выбор.\n";
        }
    }
}
