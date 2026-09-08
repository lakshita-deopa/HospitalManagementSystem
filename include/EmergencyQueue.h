#ifndef EMERGENCYQUEUE_H
#define EMERGENCYQUEUE_H

#include <queue>
#include <vector>
using namespace std;
<<<<<<< HEAD
void emergencyMenu(EmergencyQueue& eq);
=======

>>>>>>> e6e81197a53d54411a629d7ca13ee36b647aefa6
struct EmergencyCase {
    int patientID;
    int priority; // 3 = Critical, 2 = Emergency, 1 = Normal

    // For priority_queue: higher priority value = treated first
    bool operator<(const EmergencyCase& other) const {
        return priority < other.priority;
    }
};

class EmergencyQueue {
private:
    priority_queue<EmergencyCase> queue;

public:
    void addToQueue(int patientID, int priority);
    void treatNextPatient();
    void displayQueue() const;
    bool isEmpty() const;
};

#endif