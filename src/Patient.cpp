#include "Patient.h"
#include <iostream>
using namespace std;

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