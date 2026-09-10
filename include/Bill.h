#ifndef BILL_H
#define BILL_H

#include "Patient.h"
#include <string>
#include <vector>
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
    double getTotal() const;

    void display() const;

    static vector<Bill> loadBills();
    static void saveBills(const vector<Bill>& bills);

    static void generateBill(const Patient& patient);
    static void displayBill(int billID);
};

void billingMenu(vector<Patient>& patients);

#endif