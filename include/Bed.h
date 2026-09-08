#ifndef BED_H
#define BED_H

#include <vector>
using namespace std;

<<<<<<< HEAD
void bedMenu(vector<Bed>& beds);
=======
>>>>>>> e6e81197a53d54411a629d7ca13ee36b647aefa6
class Bed {
private:
    int bedID;
    bool occupied;
    int patientID; // -1 when unassigned

public:
    Bed();
    Bed(int bedID);

    int getBedID() const;
    bool isOccupied() const;
    int getPatientID() const;

    void assignBed(int patientID);
    void releaseBed();

    static void displayBeds(const vector<Bed>& beds);
    static Bed* findAvailableBed(vector<Bed>& beds);
    static Bed* findBedByPatient(vector<Bed>& beds, int patientID);
};

#endif