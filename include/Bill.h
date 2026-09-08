#ifndef BILL_H
#define BILL_H

#include <string>
#include <vector>
#include "Patient.h"
using namespace std;

class Bill {
private:
    int billID;
    int patientID;
    double consultationFee;
    double roomCharges;
    double medicineCharges;
    double testCharges;

public:
    Bill();
    Bill(int billID, int patientID, double consultationFee, double roomCharges,
         double medicineCharges, double testCharges);

    int getBillID() const;
    int getPatientID() const;
    double getConsultationFee() const;
    double getRoomCharges() const;
    double getMedicineCharges() const;
    double getTestCharges() const;
    // Sum of all four charge fields.
    double getTotal() const;

    void display() const;

    // ---- File persistence helpers ----
    // Reads every bill out of data/bills.txt into a vector.
    static vector<Bill> loadBills();
    // Overwrites data/bills.txt with the given list of bills.
    static void saveBills(const vector<Bill>& bills);

    // ---- Core operations ----
    // Prompts for each charge, sums them, and saves a new bill for the
    // given patient. Only patient.getId() is stored — no duplicated
    // patient fields are kept inside Bill.
    static void generateBill(const Patient& patient);

    // Looks up and prints the bill with the given billID, including its total.
    static void displayBill(int billID);
};

#endif