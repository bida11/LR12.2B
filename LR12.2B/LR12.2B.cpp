// Умова (ЛР-12.2, рівень В, варіант 1):
// Сформувати бінарний файл структур з об'єднанням, що містять: прізвище студента,
// курс, спеціальність (перелік), оцінки з фізики, математики та третю оцінку через
// об'єднання (програмування — для КН, чисельні методи — для Інформатики, педагогіка — для інших).
// Вивести файл у вигляді таблиці з 9 клітинками.
// 1. Вивести прізвища студентів, які вчаться на "відмінно".
// 2. Обчислити процент студентів, у яких середній бал більший за 4,5.

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <limits>
#include <sstream>
#include <cctype>
#include <cstdlib>
using namespace std;

// Enum order follows the Ukrainian specialty names.
enum Specialty { INF, CS, ME, TE, PI };

union Grade
{
    int programming;
    int numerical;
    int pedagogy;
};

struct Student
{
    char surname[40];
    int course;
    Specialty specialty;
    int physics, math;
    Grade third;
};

const char* specialtyName(Specialty s);
int readInt(const char* prompt, int min, int max);
void readKey(Student& s);
void setThird(Student& s, int grade);
int thirdGrade(const Student& s);
bool createFile(const string& name);
void printHeader();
void printRow(const Student& s, int i);
void printFile(const string& name);
bool isExcellent(const Student& s);
void printExcellent(const string& name);
double percentAbove45(const string& name);

#ifndef UNIT_TEST
int main()
{
    string name;
    cout << "File name: ";
    cin >> name;

    if (!createFile(name))
    {
        cout << "File error\n";
        return 1;
    }

    printFile(name);
    printExcellent(name);

    double percent = percentAbove45(name);
    if (percent < 0) return 1;

    cout << fixed << setprecision(2)
        << "Average > 4.5: " << percent << "%\n";

    return 0;
}
#endif

const char* specialtyName(Specialty s)
{
    switch (s)
    {
    case INF: return "Informatics";
    case CS: return "Computer Science";
    case ME: return "Math & Economics";
    case TE: return "Technology Ed.";
    case PI: return "Physics & Inf.";
    }
    return "Unknown";
}

int readInt(const char* prompt, int min, int max)
{
    int x;
    string token;
    while (true)
    {
        cout << prompt;
        if (!(cin >> token)) exit(1);
        istringstream input(token);
        char extra;
        if (input >> x && !(input >> extra) && x >= min && x <= max)
            return x;
        cout << "Invalid input. Try again.\n";
    }
}

void readKey(Student& s)
{
    string name;
    do
    {
        cout << "Surname (Latin letters): ";
        if (!(cin >> name)) exit(1);
    } while (name.size() >= sizeof(s.surname) ||
        name.find_first_not_of(
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-'")
        != string::npos);
    strcpy_s(s.surname, sizeof(s.surname), name.c_str());

    s.course = readInt("Course (1-6): ", 1, 6);
    cout << "0-INF, 1-CS, 2-ME, 3-TE, 4-PI\n";
    s.specialty = (Specialty)readInt("Specialty: ", 0, 4);
}

void setThird(Student& s, int grade)
{
    if (s.specialty == CS) s.third.programming = grade;
    else if (s.specialty == INF) s.third.numerical = grade;
    else s.third.pedagogy = grade;
}

int thirdGrade(const Student& s)
{
    if (s.specialty == CS) return s.third.programming;
    if (s.specialty == INF) return s.third.numerical;
    return s.third.pedagogy;
}

bool createFile(const string& name)
{
    ofstream f(name, ios::binary);
    if (!f) return false;

    int n = readInt("Student count: ", 1, 1000);
    for (int i = 0; i < n; i++)
    {
        cout << "Student " << i + 1 << endl;
        Student s = {};
        readKey(s);
        s.physics = readInt("Physics (2-5): ", 2, 5);
        s.math = readInt("Math (2-5): ", 2, 5);

        if (s.specialty == CS)
            setThird(s, readInt("Programming (2-5): ", 2, 5));
        else if (s.specialty == INF)
            setThird(s, readInt("Numerical methods (2-5): ", 2, 5));
        else
            setThird(s, readInt("Pedagogy (2-5): ", 2, 5));

        f.write((char*)&s, sizeof(s));
        if (!f) return false;
    }

    f.close();
    return !f.fail();
}

void printHeader()
{
    cout << "\nSTUDENTS\n" << left
        << setw(4) << "No" << setw(16) << "Surname"
        << setw(7) << "Course" << setw(20) << "Specialty"
        << setw(6) << "Phys" << setw(6) << "Math"
        << setw(6) << "Prog" << setw(6) << "Num"
        << setw(6) << "Ped" << endl;
}

void printRow(const Student& s, int i)
{
    cout << left << setw(4) << i << setw(16) << s.surname
        << setw(7) << s.course
        << setw(20) << specialtyName(s.specialty)
        << setw(6) << s.physics << setw(6) << s.math;

    if (s.specialty == CS)
        cout << setw(6) << s.third.programming << setw(6) << "-"
        << setw(6) << "-";
    else if (s.specialty == INF)
        cout << setw(6) << "-" << setw(6) << s.third.numerical
        << setw(6) << "-";
    else
        cout << setw(6) << "-" << setw(6) << "-"
        << setw(6) << s.third.pedagogy;

    cout << endl;
}

void printFile(const string& name)
{
    ifstream f(name, ios::binary);
    if (!f) { cout << "File error\n"; return; }

    printHeader();
    Student s;
    int i = 1;
    while (f.read((char*)&s, sizeof(s)))
        printRow(s, i++);
}

bool isExcellent(const Student& s)
{
    return s.physics == 5 && s.math == 5 && thirdGrade(s) == 5;
}

void printExcellent(const string& name)
{
    ifstream f(name, ios::binary);
    if (!f) { cout << "File error\n"; return; }

    Student s;
    cout << "Excellent students: ";
    bool found = false;
    while (f.read((char*)&s, sizeof(s)))
        if (isExcellent(s))
        {
            cout << s.surname << " ";
            found = true;
        }
    if (!found) cout << "none";
    cout << endl;
}

// Sequentially reads records, without copying the file into an array.
double percentAbove45(const string& name)
{
    ifstream f(name, ios::binary);
    if (!f) return -1;

    Student s;
    int total = 0, count = 0;
    while (f.read((char*)&s, sizeof(s)))
    {
        total++;
        double avg = (s.physics + s.math + thirdGrade(s)) / 3.0;
        if (avg > 4.5) count++;
    }

    if (f.bad()) return -1;
    return total == 0 ? 0 : 100.0 * count / total;
}
