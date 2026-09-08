#include "../include/Patient.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
using namespace std;

// --- Original methods (constructor, getters, input, display) ---
Patient::Patient() : Person(), disease(""), contact(""), address("") {}

Patient::Patient(int id, string name, int age, string disease, string contact, string address)
    : Person(id, name, age), disease(disease), contact(contact), address(address) {}

string Patient::getDisease() const { return disease; }
string Patient::getContact() const { return contact; }
string Patient::getAddress() const { return address; }

void Patient::setDisease(string d) { disease = d; }

void Patient::input() {
    cout << "Enter Patient ID: "; cin >> id;
    cin.ignore();
    cout << "Enter Name: "; getline(cin, name);
    cout << "Enter Age: "; cin >> age;
    cin.ignore();
    cout << "Enter Disease: "; getline(cin, disease);
    cout << "Enter Contact: "; getline(cin, contact);
    cout << "Enter Address: "; getline(cin, address);
}

void Patient::display() {
    cout << "Patient ID: " << id
         << ", Name: " << name
         << ", Age: " << age
         << ", Disease: " << disease
         << ", Contact: " << contact
         << ", Address: " << address << endl;
}

// --- CRUD + file handling ---

void Patient::addPatient(vector<Patient>& patients) {
    Patient p;
    p.input();
    patients.push_back(p);
    saveToFile(patients);
    cout << "Patient added successfully.\n";
}

void Patient::displayAllPatients(const vector<Patient>& patients) {
    if (patients.empty()) {
        cout << "No patients found.\n";
        return;
    }
    for (const auto& p : patients) {
        // display() isn't const, so we cast away constness for read-only printing
        const_cast<Patient&>(p).display();
    }
}

Patient* Patient::searchPatient(vector<Patient>& patients, int id) {
    for (auto& p : patients) {
        if (p.getId() == id) return &p;
    }
    return nullptr;
}

void Patient::updatePatient(vector<Patient>& patients, int id) {
    Patient* p = searchPatient(patients, id);
    if (p == nullptr) {
        cout << "Patient not found.\n";
        return;
    }
    cout << "Updating patient " << id << "...\n";
    p->input();  // re-enter all fields; keeps it simple for now
    saveToFile(patients);
    cout << "Patient updated.\n";
}

void Patient::deletePatient(vector<Patient>& patients, int id) {
    for (size_t i = 0; i < patients.size(); i++) {
        if (patients[i].getId() == id) {
            patients.erase(patients.begin() + i);
            saveToFile(patients);
            cout << "Patient deleted.\n";
            return;
        }
    }
    cout << "Patient not found.\n";
}

// ---- File handling ----
// Format: id,name,age,disease,contact,address (comma-separated, one per line)

void Patient::saveToFile(const vector<Patient>& patients) {
    ofstream file("data/patients.txt");
    for (const auto& p : patients) {
        file << p.id << "," << p.name << "," << p.age << ","
             << p.disease << "," << p.contact << "," << p.address << "\n";
    }
    file.close();
}

vector<Patient> Patient::loadFromFile() {
    vector<Patient> patients;
    ifstream file("data/patients.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, ageStr, disease, contact, address;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, ageStr, ',');
        getline(ss, disease, ',');
        getline(ss, contact, ',');
        getline(ss, address, ',');

        if (idStr.empty()) continue;

        Patient p(stoi(idStr), name, stoi(ageStr), disease, contact, address);
        patients.push_back(p);
    }
    file.close();
    return patients;
}