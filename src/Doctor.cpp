#include "Doctor.h"
#include <iostream>
using namespace std;

Doctor::Doctor() : Person(), specialization(""), department("") {}

Doctor::Doctor(int id, string name, int age, string specialization, string department)
    : Person(id, name, age), specialization(specialization), department(department) {}

string Doctor::getSpecialization() const { return specialization; }
string Doctor::getDepartment() const { return department; }

void Doctor::input() {
    cout << "Enter Doctor ID: "; cin >> id;
    cin.ignore();
    cout << "Enter Name: "; getline(cin, name);
    cout << "Enter Age: "; cin >> age;
    cin.ignore();
    cout << "Enter Specialization: "; getline(cin, specialization);
    cout << "Enter Department: "; getline(cin, department);
}

void Doctor::display() {
    cout << "Doctor ID: " << id
         << ", Name: " << name
         << ", Age: " << age
         << ", Specialization: " << specialization
         << ", Department: " << department << endl;
}