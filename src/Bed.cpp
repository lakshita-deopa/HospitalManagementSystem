#include "../include/Bed.h"
#include <iostream>
using namespace std;

Bed::Bed() : bedID(0), occupied(false), patientID(-1) {}

Bed::Bed(int bedID) : bedID(bedID), occupied(false), patientID(-1) {}

int Bed::getBedID() const { return bedID; }
bool Bed::isOccupied() const { return occupied; }
int Bed::getPatientID() const { return patientID; }

void Bed::assignBed(int pid) {
    occupied = true;
    patientID = pid;
}

void Bed::releaseBed() {
    occupied = false;
    patientID = -1;
}

void Bed::displayBeds(const vector<Bed>& beds) {
    int total = beds.size();
    int occupiedCount = 0;
    for (const auto& b : beds) if (b.isOccupied()) occupiedCount++;

    cout << "\n========== BED MANAGEMENT ==========\n";
    cout << "Total Beds     : " << total << "\n";
    cout << "Occupied Beds  : " << occupiedCount << "\n";
    cout << "Available Beds : " << (total - occupiedCount) << "\n\n";

    for (const auto& b : beds) {
        cout << "Bed ID: " << b.getBedID()
             << ", Status: " << (b.isOccupied() ? "Occupied" : "Available");
        if (b.isOccupied()) cout << ", Patient ID: " << b.getPatientID();
        cout << "\n";
    }
}

Bed* Bed::findAvailableBed(vector<Bed>& beds) {
    for (auto& b : beds) {
        if (!b.isOccupied()) return &b;
    }
    return nullptr;
}

Bed* Bed::findBedByPatient(vector<Bed>& beds, int patientID) {
    for (auto& b : beds) {
        if (b.isOccupied() && b.getPatientID() == patientID) return &b;
    }
    return nullptr;
<<<<<<< HEAD
}
// Add to Bed.cpp
void bedMenu(vector<Bed>& beds) {
    int choice;
    do {
        cout << "\n===== BED MANAGEMENT =====\n"
             << "1. View Beds\n"
             << "2. Assign Bed\n"
             << "3. Release Bed\n"
             << "4. Back\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: Bed::displayBeds(beds); break;
            case 2: {
                Bed* b = Bed::findAvailableBed(beds);
                if (!b) { cout << "No beds available.\n"; break; }
                int pid;
                cout << "Enter Patient ID: "; cin >> pid;
                b->assignBed(pid);
                cout << "Bed " << b->getBedID() << " assigned.\n";
                break;
            }
            case 3: {
                int pid;
                cout << "Enter Patient ID to discharge: "; cin >> pid;
                Bed* b = Bed::findBedByPatient(beds, pid);
                if (!b) { cout << "No bed found for that patient.\n"; break; }
                b->releaseBed();
                cout << "Bed released.\n";
                break;
            }
        }
    } while (choice != 4);
=======
>>>>>>> e6e81197a53d54411a629d7ca13ee36b647aefa6
}