#ifndef PATIENT_H
#define PATIENT_H

#include "Person.h"
#include <string>
#include <vector>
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

    // New: CRUD + file handling
    static void addPatient(vector<Patient>& patients);
    static void displayAllPatients(const vector<Patient>& patients);
    static Patient* searchPatient(vector<Patient>& patients, int id);
    static void updatePatient(vector<Patient>& patients, int id);
    static void deletePatient(vector<Patient>& patients, int id);

    static void saveToFile(const vector<Patient>& patients);
    static vector<Patient> loadFromFile();
};

#endif