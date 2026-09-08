#ifndef APPOINTMENT_H
#define APPOINTMENT_H
 
#include <string>
#include <vector>
#include "Patient.h"
#include "Doctor.h"
using namespace std;
 
class Appointment {
private:
    int appointmentID;
    int patientID;
    int doctorID;
    string date;
    string time;
 
public:
    Appointment();
    Appointment(int appointmentID, int patientID, int doctorID, string date, string time);
 
    int getAppointmentID() const;
    int getPatientID() const;
    int getDoctorID() const;
    string getDate() const;
    string getTime() const;
 
    void display() const;
 
    // ---- File persistence helpers ----
    // Reads every appointment out of data/appointments.txt into a vector.
    static vector<Appointment> loadAppointments();
    // Overwrites data/appointments.txt with the given list of appointments.
    static void saveAppointments(const vector<Appointment>& appointments);
 
    // ---- Core operations ----
    // Books a new appointment between an existing patient and doctor.
    // Only patient.getId() / doctor.getId() are stored — no duplicated
    // patient/doctor fields are kept inside Appointment itself.
    static void bookAppointment(const Patient& patient, const Doctor& doctor);
 
    // Lists every appointment currently on file.
    static void viewAppointments();
 
    // Removes the appointment with the given appointmentID.
    static void cancelAppointment(int appointmentID);
};
 
#endif