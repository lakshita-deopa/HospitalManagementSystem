#include <iostream>
#include <vector>
#include "../include/Patient.h"
#include "../include/Doctor.h"
#include "../include/Appointment.h"
#include "../include/EmergencyQueue.h"
#include "../include/Bed.h"
#include "../include/Medicine.h"
#include "../include/Bill.h"
using namespace std;

void patientMenu(vector<Patient>& patients);

void patientMenu(vector<Patient>& patients) {
    int choice;
    do {
        cout << "\n===== PATIENT MANAGEMENT =====\n"
             << "1. Add Patient\n"
             << "2. View Patients\n"
             << "3. Search Patient\n"
             << "4. Update Patient\n"
             << "5. Delete Patient\n"
             << "6. Back\n"
             << "Choice: ";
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
}

int main() {
    vector<Patient> patients = Patient::loadFromFile();

    vector<Bed> beds;
    for (int i = 1; i <= 50; i++) beds.push_back(Bed(i));

    EmergencyQueue eq;

    int choice;
    do {
        cout << "\n"
             << "========================================\n"
             << "       HOSPITAL MANAGEMENT SYSTEM        \n"
             << "========================================\n"
             << "1. Patient Management\n"
             << "2. Doctor Management\n"
             << "3. Appointment Management\n"
             << "4. Emergency Management\n"
             << "5. Bed Management\n"
             << "6. Medicine Inventory\n"
             << "7. Billing\n"
             << "8. Exit\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: patientMenu(patients); break;
            case 2: doctorMenu(); break;
            case 3: appointmentMenu(patients); break;
            case 4: emergencyMenu(eq); break;
            case 5: bedMenu(beds); break;
            case 6: medicineMenu(); break;
            case 7: billingMenu(patients); break;
            case 8: cout << "Exiting. All data saved.\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 8);

    return 0;
}