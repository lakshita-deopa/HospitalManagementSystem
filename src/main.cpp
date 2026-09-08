#include <iostream>
#include <vector>
#include "../include/Patient.h"
using namespace std;

int main() {
    vector<Patient> patients = Patient::loadFromFile();

    int choice;
    do {
        cout << "\n1. Add Patient\n2. View Patients\n3. Search Patient\n"
             << "4. Update Patient\n5. Delete Patient\n6. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1: Patient::addPatient(patients); break;
            case 2: Patient::displayAllPatients(patients); break;
            case 3: {
                int id;
                cout << "Enter ID: "; cin >> id;
                Patient* p = Patient::searchPatient(patients, id);
                if (p) p->display(); else cout << "Not found.\n";
                break;
            }
            case 4: {
                int id;
                cout << "Enter ID: "; cin >> id;
                Patient::updatePatient(patients, id);
                break;
            }
            case 5: {
                int id;
                cout << "Enter ID: "; cin >> id;
                Patient::deletePatient(patients, id);
                break;
            }
        }
    } while (choice != 6);

    return 0;
}