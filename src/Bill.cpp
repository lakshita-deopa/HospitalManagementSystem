#include "Bill.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

static const string BILL_FILE = "data/bills.txt";

Bill::Bill()
    : billID(0), patientID(0), consultationFee(0.0), roomCharges(0.0),
      medicineCharges(0.0), testCharges(0.0) {}

Bill::Bill(int billID, int patientID, double consultationFee, double roomCharges,
           double medicineCharges, double testCharges)
    : billID(billID), patientID(patientID), consultationFee(consultationFee),
      roomCharges(roomCharges), medicineCharges(medicineCharges), testCharges(testCharges) {}

int Bill::getBillID() const { return billID; }
int Bill::getPatientID() const { return patientID; }
double Bill::getConsultationFee() const { return consultationFee; }
double Bill::getRoomCharges() const { return roomCharges; }
double Bill::getMedicineCharges() const { return medicineCharges; }
double Bill::getTestCharges() const { return testCharges; }

double Bill::getTotal() const {
    return consultationFee + roomCharges + medicineCharges + testCharges;
}

void Bill::display() const {
    cout << "Bill ID: " << billID
         << ", Patient ID: " << patientID
         << ", Consultation Fee: " << consultationFee
         << ", Room Charges: " << roomCharges
         << ", Medicine Charges: " << medicineCharges
         << ", Test Charges: " << testCharges
         << ", Total: " << getTotal() << endl;
}

// ---------------------------------------------------------------------
// File persistence
//
// Each bill is stored as one line, pipe-delimited:
//   billID|patientID|consultationFee|roomCharges|medicineCharges|testCharges
// ---------------------------------------------------------------------

vector<Bill> Bill::loadBills() {
    vector<Bill> bills;
    ifstream file(BILL_FILE);
    if (!file.is_open()) {
        // No file yet on first run — nothing to load.
        return bills;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string billIdStr, patientIdStr, consultStr, roomStr, medStr, testStr;

        getline(ss, billIdStr, '|');
        getline(ss, patientIdStr, '|');
        getline(ss, consultStr, '|');
        getline(ss, roomStr, '|');
        getline(ss, medStr, '|');
        getline(ss, testStr, '|');

        if (billIdStr.empty()) continue;

        int billID = stoi(billIdStr);
        int patientID = patientIdStr.empty() ? 0 : stoi(patientIdStr);
        double consultationFee = consultStr.empty() ? 0.0 : stod(consultStr);
        double roomCharges = roomStr.empty() ? 0.0 : stod(roomStr);
        double medicineCharges = medStr.empty() ? 0.0 : stod(medStr);
        double testCharges = testStr.empty() ? 0.0 : stod(testStr);

        bills.push_back(Bill(billID, patientID, consultationFee, roomCharges,
                              medicineCharges, testCharges));
    }

    file.close();
    return bills;
}

void Bill::saveBills(const vector<Bill>& bills) {
    ofstream file(BILL_FILE, ios::trunc);
    if (!file.is_open()) {
        cout << "Error: could not open " << BILL_FILE << " for writing.\n";
        return;
    }

    for (const Bill& b : bills) {
        file << b.billID << "|"
             << b.patientID << "|"
             << b.consultationFee << "|"
             << b.roomCharges << "|"
             << b.medicineCharges << "|"
             << b.testCharges << "\n";
    }

    file.close();
}

// ---------------------------------------------------------------------
// Core operations
// ---------------------------------------------------------------------

void Bill::generateBill(const Patient& patient) {
    vector<Bill> bills = loadBills();

    // Auto-generate the next bill ID (highest existing + 1).
    int nextID = 1;
    for (const Bill& b : bills) {
        if (b.billID >= nextID) {
            nextID = b.billID + 1;
        }
    }

    double consultationFee, roomCharges, medicineCharges, testCharges;

    cout << "Generating bill for Patient ID " << patient.getId() << "\n";
    cout << "Enter Consultation Fee: "; cin >> consultationFee;
    cout << "Enter Room Charges: "; cin >> roomCharges;
    cout << "Enter Medicine Charges: "; cin >> medicineCharges;
    cout << "Enter Test Charges: "; cin >> testCharges;

    Bill newBill(nextID, patient.getId(), consultationFee, roomCharges,
                 medicineCharges, testCharges);

    bills.push_back(newBill);
    saveBills(bills);

    cout << "Bill generated successfully with ID " << nextID << ".\n";
    cout << "Total Amount: " << newBill.getTotal() << "\n";
}

void Bill::displayBill(int billID) {
    vector<Bill> bills = loadBills();

    for (const Bill& b : bills) {
        if (b.billID == billID) {
            b.display();
            return;
        }
    }

    cout << "Bill with ID " << billID << " not found.\n";
}
void billingMenu(vector<Patient>& patients) {
    int choice;
    do {
        cout << "\n===== BILLING =====\n"
             << "1. Generate Bill\n"
             << "2. View Bill\n"
             << "3. Back\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int pid;
                cout << "Enter Patient ID: "; cin >> pid;
                Patient* p = Patient::searchPatient(patients, pid);
                if (!p) { cout << "Patient not found.\n"; break; }
                Bill::generateBill(*p);
                break;
            }
            case 2: {
                int id;
                cout << "Enter Bill ID: "; cin >> id;
                Bill::displayBill(id);
                break;
            }
        }
    } while (choice != 3);
}