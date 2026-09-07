#ifndef DOCTOR_H
#define DOCTOR_H

#include "Person.h"
#include <string>
using namespace std;

class Doctor : public Person {
private:
    string specialization;
    string department;

public:
    Doctor();
    Doctor(int id, string name, int age, string specialization, string department);

    string getSpecialization() const;
    string getDepartment() const;

    void input();
    void display() override;
};

#endif