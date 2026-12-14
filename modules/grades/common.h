#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include <cstdlib>

using namespace std;
using Row = vector<string>;
using Rows = vector<Row>;

inline string ask(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

inline int number(const string& prompt, int lo, int hi) {
    while (true) {
        string s = ask(prompt);
        try {
            size_t p; int n = stoi(s, &p);
            if (p == s.size() && n >= lo && n <= hi) return n;
        } catch (...) {}

        cout << "Повторите ввод.\n";
    }
}

inline bool valid(const string& s) {
    return s.find_first_not_of(" \t") != string::npos
        && s.find_first_of(";\r\n") == string::npos;
}

inline Rows load(const string& path) {
    ifstream f(path);
    if (!f) throw runtime_error("Не открыт файл: " + path);
    Rows rows; string line;
    bool first = true;
    while (getline(f, line)) {
        if (first && line.rfind("\xEF\xBB\xBF", 0) == 0)
            line.erase(0, 3);
        first = false;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        stringstream ss(line); Row r; string cell;
        while (getline(ss, cell, ';')) r.push_back(cell);
        rows.push_back(r);
    }

    if (f.bad()) throw runtime_error("Ошибка чтения: " + path);
    return rows;
}


inline void save(const string& path, const Rows& rows) {
    ofstream f(path);
    if (!f) throw runtime_error("Не открыт файл: " + path);
    for (const auto& r : rows) {
        for (size_t i = 0; i < r.size(); ++i) {
            if (i) f << ';';
            f << r[i];
        }
        f << '\n';
    }
    
    f.close();
    if (!f) throw runtime_error("Ошибка записи: " + path);
}

inline bool exists(const Rows& students, const string& id) {
    for (const auto& s : students)
        if (s.size() == 5 && s[0] == id) return true;
    return false;
}
