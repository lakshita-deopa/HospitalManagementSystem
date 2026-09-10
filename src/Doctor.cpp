#include "Doctor.h"
#include <iostream>
#include <fstream>
#include <sstream>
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
vector<Doctor> Doctor::loadDoctors() {
    vector<Doctor> doctors;
    ifstream file(DOCTOR_FILE);
    if (!file.is_open()) {
        // File may not exist yet on first run — that's fine, just no data.
        return doctors;
    }
 
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
 
        stringstream ss(line);
        string idStr, name, ageStr, specialization, department;
 
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, ageStr, '|');
        getline(ss, specialization, '|');
        getline(ss, department, '|');
 
        if (idStr.empty()) continue;
 
        int id = stoi(idStr);
        int age = ageStr.empty() ? 0 : stoi(ageStr);
 
        doctors.push_back(Doctor(id, name, age, specialization, department));
    }
 
    file.close();
    return doctors;
}
 
void Doctor::saveDoctors(const vector<Doctor>& doctors) {
    ofstream file(DOCTOR_FILE, ios::trunc);
    if (!file.is_open()) {
        cout << "Error: could not open " << DOCTOR_FILE << " for writing.\n";
        return;
    }
 
    for (const Doctor& d : doctors) {
        file << d.id << "|"
             << d.name << "|"
             << d.age << "|"
             << d.specialization << "|"
             << d.department << "\n";
    }
 
    file.close();
}
void doctorMenu() {
    int choice;
    do {
        cout << "\n===== DOCTOR MANAGEMENT =====\n"
             << "1. Add Doctor\n"
             << "2. View Doctors\n"
             << "3. Search Doctor\n"
             << "4. Update Doctor\n"
             << "5. Delete Doctor\n"
             << "6. Back\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: Doctor::addDoctor(); break;
            case 2: Doctor::displayAllDoctors(); break;
            case 3: {
                int id;
                cout << "Enter ID: "; cin >> id;
                Doctor::searchDoctor(id);
                break;
            }
            case 4: {
                int id;
                cout << "Enter ID: "; cin >> id;
                Doctor::updateDoctor(id);
                break;
            }
            case 5: {
                int id;
                cout << "Enter ID: "; cin >> id;
                Doctor::deleteDoctor(id);
                break;
            }
        }
    } while (choice != 6);
}
 
// ---------------------------------------------------------------------
// CRUD operations
// ---------------------------------------------------------------------
 
void Doctor::addDoctor() {
    vector<Doctor> doctors = loadDoctors();
 
    Doctor d;
    d.input();
 
    // Prevent duplicate IDs.
    for (const Doctor& existing : doctors) {
        if (existing.id == d.id) {
            cout << "Error: a doctor with ID " << d.id << " already exists.\n";
            return;
        }
    }
 
    doctors.push_back(d);
    saveDoctors(doctors);
    cout << "Doctor added successfully.\n";
}
 
void Doctor::displayAllDoctors() {
    vector<Doctor> doctors = loadDoctors();
 
    if (doctors.empty()) {
        cout << "No doctors found.\n";
        return;
    }
 
    cout << "----- All Doctors -----\n";
    for (Doctor& d : doctors) {
        d.display();
    }
}
 
void Doctor::searchDoctor(int id) {
    vector<Doctor> doctors = loadDoctors();
 
    for (Doctor& d : doctors) {
        if (d.id == id) {
            d.display();
            return;
        }
    }
 
    cout << "Doctor with ID " << id << " not found.\n";
}
 
void Doctor::updateDoctor(int id) {
    vector<Doctor> doctors = loadDoctors();
 
    for (Doctor& d : doctors) {
        if (d.id == id) {
            cout << "Updating doctor with ID " << id << ". Enter new details:\n";
 
            cout << "Enter Name: "; cin.ignore(); getline(cin, d.name);
            cout << "Enter Age: "; cin >> d.age;
            cin.ignore();
            cout << "Enter Specialization: "; getline(cin, d.specialization);
            cout << "Enter Department: "; getline(cin, d.department);
 
            saveDoctors(doctors);
            cout << "Doctor updated successfully.\n";
            return;
        }
    }
 
    cout << "Doctor with ID " << id << " not found.\n";
}
 
void Doctor::deleteDoctor(int id) {
    vector<Doctor> doctors = loadDoctors();
 
    for (size_t i = 0; i < doctors.size(); i++) {
        if (doctors[i].id == id) {
            doctors.erase(doctors.begin() + i);
            saveDoctors(doctors);
            cout << "Doctor deleted successfully.\n";
            return;
        }
    }
 
    cout << "Doctor with ID " << id << " not found.\n";
}