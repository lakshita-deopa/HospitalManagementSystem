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
}