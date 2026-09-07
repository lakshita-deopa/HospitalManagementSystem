#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"
#include <string>
using namespace std;

class Patient : public Person {
private:
    string disease;
    string contact;
    string address;

public:
    Patient();
    Patient(int id, string name, int age, string disease, string contact, string address);

    string getDisease() const;
    string getContact() const;
    string getAddress() const;

    void setDisease(string d);

    void input();
    void display() override;
};

#endif