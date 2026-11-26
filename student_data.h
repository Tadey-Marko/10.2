#pragma once
#include <string>

// Назви спеціальностей подано переліком.
enum class Specialty { ComputerScience = 1, Informatics, MathEconomics, PhysicsInformatics, LaborEducation };

// Третя оцінка зберігається в об'єднанні залежно від спеціальності.
union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    std::string surname;
    int course;
    Specialty specialty;
    int physics;
    int mathematics;
    ThirdGrade third;
};

std::string specialtyName(Specialty specialty);
int thirdGrade(const Student& student);
Student makeStudent(const std::string& surname, int course, Specialty specialty,
    int physics, int mathematics, int third);
bool isGoodStudent(const Student& student);
int countPhysicsFives(const Student* a, int n);
int gradeSum(const Student& student);
int average100(const Student& student);
void printStudents(const Student* a, int n, const int* index = nullptr);
int readInteger(const std::string& prompt, int minimum, int maximum);
Student inputStudent();
