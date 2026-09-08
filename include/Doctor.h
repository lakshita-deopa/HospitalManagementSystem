#ifndef DOCTOR_H
#define DOCTOR_H

#include "Person.h"
#include <string>
#include <vector>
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
       static vector<Doctor> loadDoctors();
    // Overwrites data/doctors.txt with the given list of doctors.
    static void saveDoctors(const vector<Doctor>& doctors);
 
    // ---- CRUD operations (each reads/writes data/doctors.txt) ----
    static void addDoctor();
    static void displayAllDoctors();
    static void searchDoctor(int id);
    static void updateDoctor(int id);
    static void deleteDoctor(int id);
};

#endif