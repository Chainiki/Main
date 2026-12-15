
#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cmath>

using namespace std;

using Row = vector<string>;
using Rows = vector<Row>;

// Чтение CSV-файла
inline Rows loadCSV(const string& filename)
{
    Rows rows;
    ifstream file(filename);

    string line;
    bool first = true;

    while (getline(file, line))
    {
        if (first)
        {
            if (line.rfind("\xEF\xBB\xBF", 0) == 0)
                line.erase(0, 3);

            first = false;
        }

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty())
            continue;

        Row row;
        string cell;
        stringstream ss(line);

        while (getline(ss, cell, ';'))
            row.push_back(cell);

        rows.push_back(row);
    }

    return rows;
}

// Сохранение CSV-файла
inline bool saveCSV(const string& filename, const Rows& rows)
{
    ofstream file(filename);

    if (!file.is_open())
        return false;

    for (const auto& row : rows)
    {
        for (size_t i = 0; i < row.size(); i++)
        {
            if (i > 0)
                file << ";";

            file << row[i];
        }

        file << "\n";
    }

    file.flush();

    return file.good();
}

// Ввод текста
inline string inputText(const string& message)
{
    cout << message;

    string value;
    getline(cin, value);

    return value;
}

// Проверка текста
inline bool validText(const string& value)
{
    return value.find_first_not_of(" \t") != string::npos
        && value.find(';') == string::npos
        && value.find('\n') == string::npos
        && value.find('\r') == string::npos;
}

// Ввод целого числа
inline int inputInt(const string& message,
    int minValue, int maxValue)
{
    while (true)
    {
        string value = inputText(message);

        try
        {
            size_t pos = 0;
            int number = stoi(value, &pos);

            if (pos == value.size()
                && number >= minValue
                && number <= maxValue)
            {
                return number;
            }
        }
        catch (...)
        {
        }

        cout << "Некорректное значение. Повторите ввод.\n";
    }
}

// Проверка существования студента
inline bool studentExists(const string& id)
{
    Rows students = loadCSV("students.csv");

    for (const auto& student : students)
    {
        if (student.size() >= 5 && student[0] == id)
            return true;
    }

    return false;
}
