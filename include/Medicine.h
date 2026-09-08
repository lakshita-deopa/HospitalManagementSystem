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

    // ---- File persistence helpers ----
    // Reads every medicine record out of data/medicines.txt into a vector.
    static vector<Medicine> loadMedicines();
    // Overwrites data/medicines.txt with the given list of medicines.
    static void saveMedicines(const vector<Medicine>& medicines);

    // ---- Core operations ----
    static void addMedicine();
    // Displays every medicine currently on file, flagging any at 0 quantity.
    static void displayMedicine();
    // Prompts for a medicineID and a quantity change (+/-), applies it,
    // and prints an "OUT OF STOCK" warning if quantity hits 0.
    static void updateStock();
};

#endif