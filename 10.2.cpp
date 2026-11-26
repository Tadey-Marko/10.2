// ЛР 10.2, варіант 3, рівень B.
// Упорядкувати студентів за назвою спеціальності, середнім балом і прізвищем.
// Реалізувати фізичне та індексне впорядкування і бінарний пошук.
#include <iostream>
#include <string>
#include <cmath>
#include <utility>
#include "student_data.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct SearchKey {
    Specialty specialty;
    int average;
    string surname;
};

// Порядок за алфавітом українських назв спеціальностей.
int specialtyOrder(Specialty s) {
    switch (s) {
    case Specialty::Informatics: return 1;      // Інформатика
    case Specialty::ComputerScience: return 2; // Комп'ютерні науки
    case Specialty::MathEconomics: return 3;   // Математика та економіка
    case Specialty::LaborEducation: return 4;  // Трудове навчання
    case Specialty::PhysicsInformatics: return 5; // Фізика та інформатика
    }
    return 6;
}

SearchKey keyOf(const Student& s) {
    return { s.specialty, average100(s), s.surname };
}

int compareKeys(const SearchKey& a, const SearchKey& b) {
    if (specialtyOrder(a.specialty) != specialtyOrder(b.specialty))
        return specialtyOrder(a.specialty) < specialtyOrder(b.specialty) ? -1 : 1;
    if (a.average != b.average)
        return a.average < b.average ? -1 : 1;
    if (a.surname != b.surname)
        return a.surname < b.surname ? -1 : 1;
    return 0;
}

void sortPhysical(Student* a, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (compareKeys(keyOf(a[j]), keyOf(a[j + 1])) > 0)
                swap(a[j], a[j + 1]);
}

void sortIndexes(const Student* a, int n, int* index) {
    for (int i = 0; i < n; i++) index[i] = i;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (compareKeys(keyOf(a[index[j]]), keyOf(a[index[j + 1]])) > 0)
                swap(index[j], index[j + 1]);
}

int binarySearch(const Student* a, const int* index, int n, const SearchKey& key) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        int result = compareKeys(keyOf(a[index[mid]]), key);
        if (result == 0) return index[mid];
        if (result < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

#ifndef UNIT_TEST
int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    int n = readInteger("Number of students (1..100): ", 1, 100);
    if (n < 1) return 0;
    Student* students = new Student[n];
    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        students[i] = inputStudent();
    }
    int* order = new int[n];
    int choice;
    do {
        cout << "\n1-Show 2-Physical sort 3-Index sort 4-Binary search 0-Exit\n";
        choice = readInteger("Choice: ", 0, 4);
        if (choice == 1) printStudents(students, n);
        if (choice == 2) {
            sortPhysical(students, n);
            printStudents(students, n);
        }
        if (choice == 3 || choice == 4) {
            sortIndexes(students, n, order);
            if (choice == 3) printStudents(students, n, order);
        }
        if (choice == 4) {
            string surname;
            cout << "Surname: ";
            cin >> surname;
            cout << "Specialty: 1-CS 2-Informatics 3-MathEconomics\n"
                << "           4-PhysicsInfo 5-LaborEducation\n";
            int spec = readInteger("Choice: ", 1, 5);
            double avg;
            cout << "Average grade (e.g. 4.67): ";
            if (!(cin >> avg) || !isfinite(avg) || avg < 2 || avg > 5) {
                cout << "Invalid average.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            SearchKey key{ static_cast<Specialty>(spec), int(lround(avg * 100)), surname };
            int pos = binarySearch(students, order, n, key);
            if (pos < 0) cout << "Student not found.\n";
            else cout << "Found: " << students[pos].surname << ", "
                << specialtyName(students[pos].specialty)
                << ", average=" << average100(students[pos]) / 100.0 << "\n";
        }
    } while (choice > 0);
    delete[] order;
    delete[] students;
    return 0;
}
#endif
