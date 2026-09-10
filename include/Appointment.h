#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "Patient.h"
#include "Doctor.h"
#include <string>
#include <vector>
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

    static vector<Appointment> loadAppointments();
    static void saveAppointments(const vector<Appointment>& appointments);

    static void bookAppointment(const Patient& patient, const Doctor& doctor);
    static void viewAppointments();
    static void cancelAppointment(int appointmentID);
};

void appointmentMenu(vector<Patient>& patients);

#endif