#ifndef MEDICINE_H
#define MEDICINE_H

#include <string>
#include <vector>
using namespace std;

class Medicine {
private:
    int medicineID;
    string name;
    int quantity;
    double price;

public:
    Medicine();
    Medicine(int medicineID, string name, int quantity, double price);

    int getMedicineID() const;
    string getName() const;
    int getQuantity() const;
    double getPrice() const;

    void input();
    void display() const;

    static vector<Medicine> loadMedicines();
    static void saveMedicines(const vector<Medicine>& medicines);

    static void addMedicine();
    static void displayMedicine();
    static void updateStock();
};

void medicineMenu();

#endif