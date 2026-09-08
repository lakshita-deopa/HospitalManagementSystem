#include "../include/EmergencyQueue.h"
#include <iostream>
using namespace std;

<<<<<<< HEAD
// Add to EmergencyQueue.cpp
void emergencyMenu(EmergencyQueue& eq) {
    int choice;
    do {
        cout << "\n===== EMERGENCY QUEUE =====\n"
             << "1. Add Patient to Queue\n"
             << "2. Treat Next Patient\n"
             << "3. View Queue\n"
             << "4. Back\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int id, priority;
                cout << "Enter Patient ID: "; cin >> id;
                cout << "Enter Priority (3=Critical, 2=Emergency, 1=Normal): "; cin >> priority;
                eq.addToQueue(id, priority);
                break;
            }
            case 2: eq.treatNextPatient(); break;
            case 3: eq.displayQueue(); break;
        }
    } while (choice != 4);
}

=======
>>>>>>> e6e81197a53d54411a629d7ca13ee36b647aefa6
void EmergencyQueue::addToQueue(int patientID, int priority) {
    EmergencyCase c;
    c.patientID = patientID;
    c.priority = priority;
    queue.push(c);
    cout << "Patient " << patientID << " added to emergency queue with priority " << priority << ".\n";
}

void EmergencyQueue::treatNextPatient() {
    if (queue.empty()) {
        cout << "No patients in the emergency queue.\n";
        return;
    }
    EmergencyCase c = queue.top();
    queue.pop();

    string label = (c.priority == 3) ? "Critical" : (c.priority == 2) ? "Emergency" : "Normal";
    cout << "Treating Patient ID " << c.patientID << " (" << label << ")\n";
}

void EmergencyQueue::displayQueue() const {
    if (queue.empty()) {
        cout << "Emergency queue is empty.\n";
        return;
    }
    priority_queue<EmergencyCase> temp = queue; // copy so we don't destroy the real queue
    cout << "\n--- Emergency Queue (next to be treated first) ---\n";
    while (!temp.empty()) {
        EmergencyCase c = temp.top();
        temp.pop();
        string label = (c.priority == 3) ? "Critical" : (c.priority == 2) ? "Emergency" : "Normal";
        cout << "Patient ID: " << c.patientID << ", Priority: " << label << "\n";
    }
}

bool EmergencyQueue::isEmpty() const {
    return queue.empty();
}