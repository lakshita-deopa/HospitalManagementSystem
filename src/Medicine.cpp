#include "Medicine.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

static const string MEDICINE_FILE = "data/medicines.txt";

Medicine::Medicine() : medicineID(0), name(""), quantity(0), price(0.0) {}

Medicine::Medicine(int medicineID, string name, int quantity, double price)
    : medicineID(medicineID), name(name), quantity(quantity), price(price) {}

int Medicine::getMedicineID() const { return medicineID; }
string Medicine::getName() const { return name; }
int Medicine::getQuantity() const { return quantity; }
double Medicine::getPrice() const { return price; }

void Medicine::input() {
    cout << "Enter Medicine ID: "; cin >> medicineID;
    cin.ignore();
    cout << "Enter Name: "; getline(cin, name);
    cout << "Enter Quantity: "; cin >> quantity;
    cout << "Enter Price: "; cin >> price;
    cin.ignore();
}

void Medicine::display() const {
    cout << "Medicine ID: " << medicineID
         << ", Name: " << name
         << ", Quantity: " << quantity
         << ", Price: " << price;
    if (quantity == 0) {
        cout << "  [OUT OF STOCK]";
    }
    cout << endl;
}

// ---------------------------------------------------------------------
// File persistence
//
// Each medicine is stored as one line, pipe-delimited so names with
// spaces are safe:
//   medicineID|name|quantity|price
// ---------------------------------------------------------------------

vector<Medicine> Medicine::loadMedicines() {
    vector<Medicine> medicines;
    ifstream file(MEDICINE_FILE);
    if (!file.is_open()) {
        // File may not exist yet on first run — that's fine, just no data.
        return medicines;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string idStr, name, quantityStr, priceStr;

        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, quantityStr, '|');
        getline(ss, priceStr, '|');

        if (idStr.empty()) continue;

        int medicineID = stoi(idStr);
        int quantity = quantityStr.empty() ? 0 : stoi(quantityStr);
        double price = priceStr.empty() ? 0.0 : stod(priceStr);

        medicines.push_back(Medicine(medicineID, name, quantity, price));
    }

    file.close();
    return medicines;
}

void Medicine::saveMedicines(const vector<Medicine>& medicines) {
    ofstream file(MEDICINE_FILE, ios::trunc);
    if (!file.is_open()) {
        cout << "Error: could not open " << MEDICINE_FILE << " for writing.\n";
        return;
    }

    for (const Medicine& m : medicines) {
        file << m.medicineID << "|"
             << m.name << "|"
             << m.quantity << "|"
             << m.price << "\n";
    }

    file.close();
}

// ---------------------------------------------------------------------
// Core operations
// ---------------------------------------------------------------------

void Medicine::addMedicine() {
    vector<Medicine> medicines = loadMedicines();

    Medicine m;
    m.input();

    // Prevent duplicate IDs.
    for (const Medicine& existing : medicines) {
        if (existing.medicineID == m.medicineID) {
            cout << "Error: a medicine with ID " << m.medicineID << " already exists.\n";
            return;
        }
    }

    medicines.push_back(m);
    saveMedicines(medicines);
    cout << "Medicine added successfully.\n";
}

void Medicine::displayMedicine() {
    vector<Medicine> medicines = loadMedicines();

    if (medicines.empty()) {
        cout << "No medicines found.\n";
        return;
    }

    cout << "----- Medicine Inventory -----\n";
    for (const Medicine& m : medicines) {
        m.display();
    }
}

void Medicine::updateStock() {
    vector<Medicine> medicines = loadMedicines();

    int id;
    cout << "Enter Medicine ID to update stock: ";
    cin >> id;

    for (Medicine& m : medicines) {
        if (m.medicineID == id) {
            int change;
            cout << "Current quantity: " << m.quantity << "\n";
            cout << "Enter quantity change (e.g. 10 to add, -5 to reduce): ";
            cin >> change;

            m.quantity += change;
            if (m.quantity < 0) {
                m.quantity = 0;
            }

            saveMedicines(medicines);

            cout << "Stock updated. New quantity: " << m.quantity << "\n";
            if (m.quantity == 0) {
                cout << "WARNING: " << m.name << " is now OUT OF STOCK.\n";
            }
            return;
        }
    }

    cout << "Medicine with ID " << id << " not found.\n";
}
void medicineMenu() {
    int choice;
    do {
        cout << "\n===== MEDICINE INVENTORY =====\n"
             << "1. Add Medicine\n"
             << "2. View Medicines\n"
             << "3. Update Stock\n"
             << "4. Back\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: Medicine::addMedicine(); break;
            case 2: Medicine::displayMedicine(); break;
            case 3: Medicine::updateStock(); break;
        }
    } while (choice != 4);
}