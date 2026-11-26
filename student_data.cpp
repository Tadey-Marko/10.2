#include "student_data.h"
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

string specialtyName(Specialty s) {
    switch (s) {
    case Specialty::ComputerScience: return "Computer Science";
    case Specialty::Informatics: return "Informatics";
    case Specialty::MathEconomics: return "Math & Economics";
    case Specialty::PhysicsInformatics: return "Physics & Info";
    case Specialty::LaborEducation: return "Labor Education";
    }
    return "Unknown";
}

int thirdGrade(const Student& s) {
    if (s.specialty == Specialty::ComputerScience) return s.third.programming;
    if (s.specialty == Specialty::Informatics) return s.third.numericalMethods;
    return s.third.pedagogy;
}

Student makeStudent(const string& name, int course, Specialty spec,
    int physics, int math, int third) {
    Student s{};
    s.surname = name;
    s.course = course;
    s.specialty = spec;
    s.physics = physics;
    s.mathematics = math;
    if (spec == Specialty::ComputerScience) s.third.programming = third;
    else if (spec == Specialty::Informatics) s.third.numericalMethods = third;
    else s.third.pedagogy = third;
    return s;
}

int gradeSum(const Student& s) {
    return s.physics + s.mathematics + thirdGrade(s);
}

int average100(const Student& s) {
    return (gradeSum(s) * 100 + 1) / 3; // Середній бал * 100
}

bool isGoodStudent(const Student& s) {
    return s.physics >= 4 && s.mathematics >= 4 && thirdGrade(s) >= 4;
}

int countPhysicsFives(const Student* a, int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (a[i].physics == 5) count++;
    return count;
}

void printStudents(const Student* a, int n, const int* index) {
    cout << "\nSTUDENTS (Level B)\n";
    cout << left << setw(5) << "No" << setw(17) << "Surname" << setw(7) << "Course"
        << setw(21) << "Specialty" << setw(7) << "Phys" << setw(7) << "Math"
        << setw(7) << "Prog" << setw(7) << "Num" << setw(7) << "Ped" << "\n";
    for (int i = 0; i < n; i++) {
        const Student& s = a[index ? index[i] : i];
        cout << setw(5) << i + 1 << setw(17) << s.surname << setw(7) << s.course
            << setw(21) << specialtyName(s.specialty) << setw(7) << s.physics
            << setw(7) << s.mathematics;
        int t = thirdGrade(s);
        string prog = s.specialty == Specialty::ComputerScience ? to_string(t) : "";
        string num = s.specialty == Specialty::Informatics ? to_string(t) : "";
        string ped = s.specialty != Specialty::ComputerScience &&
            s.specialty != Specialty::Informatics ? to_string(t) : "";
        cout << setw(7) << prog << setw(7) << num << setw(7) << ped << '\n';
    }
}

int readInteger(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            if (cin.eof()) return -1;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else if (value >= low && value <= high) return value;
        cout << "Enter an integer from " << low << " to " << high << ".\n";
    }
}

Student inputStudent() {
    string surname;
    cout << "Surname (without spaces): ";
    cin >> surname;
    int course = readInteger("Course (1..6): ", 1, 6);
    cout << "Specialty: 1-CS 2-Informatics 3-MathEconomics\n"
        << "           4-PhysicsInfo 5-LaborEducation\n";
    int spec = readInteger("Choice: ", 1, 5);
    int physics = readInteger("Physics (2..5): ", 2, 5);
    int math = readInteger("Mathematics (2..5): ", 2, 5);
    int third = readInteger("Third grade (2..5): ", 2, 5);
    return makeStudent(surname, course, static_cast<Specialty>(spec),
        physics, math, third);
}
