#include "Appointment.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;
 
static const string APPOINTMENT_FILE = "data/appointments.txt";
 
Appointment::Appointment()
    : appointmentID(0), patientID(0), doctorID(0), date(""), time("") {}
 
Appointment::Appointment(int appointmentID, int patientID, int doctorID, string date, string time)
    : appointmentID(appointmentID), patientID(patientID), doctorID(doctorID),
      date(date), time(time) {}
 
int Appointment::getAppointmentID() const { return appointmentID; }
int Appointment::getPatientID() const { return patientID; }
int Appointment::getDoctorID() const { return doctorID; }
string Appointment::getDate() const { return date; }
string Appointment::getTime() const { return time; }
 
void Appointment::display() const {
    cout << "Appointment ID: " << appointmentID
         << ", Patient ID: " << patientID
         << ", Doctor ID: " << doctorID
         << ", Date: " << date
         << ", Time: " << time << endl;
}
 
// ---------------------------------------------------------------------
// File persistence
//
// Each appointment is stored as one line, pipe-delimited:
//   appointmentID|patientID|doctorID|date|time
// ---------------------------------------------------------------------
 
vector<Appointment> Appointment::loadAppointments() {
    vector<Appointment> appointments;
    ifstream file(APPOINTMENT_FILE);
    if (!file.is_open()) {
        // No file yet on first run — nothing to load.
        return appointments;
    }
 
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
 
        stringstream ss(line);
        string idStr, patientIdStr, doctorIdStr, date, time;
 
        getline(ss, idStr, '|');
        getline(ss, patientIdStr, '|');
        getline(ss, doctorIdStr, '|');
        getline(ss, date, '|');
        getline(ss, time, '|');
 
        if (idStr.empty()) continue;
 
        int appointmentID = stoi(idStr);
        int patientID = patientIdStr.empty() ? 0 : stoi(patientIdStr);
        int doctorID = doctorIdStr.empty() ? 0 : stoi(doctorIdStr);
 
        appointments.push_back(Appointment(appointmentID, patientID, doctorID, date, time));
    }
 
    file.close();
    return appointments;
}
 
void Appointment::saveAppointments(const vector<Appointment>& appointments) {
    ofstream file(APPOINTMENT_FILE, ios::trunc);
    if (!file.is_open()) {
        cout << "Error: could not open " << APPOINTMENT_FILE << " for writing.\n";
        return;
    }
 
    for (const Appointment& a : appointments) {
        file << a.appointmentID << "|"
             << a.patientID << "|"
             << a.doctorID << "|"
             << a.date << "|"
             << a.time << "\n";
    }
 
    file.close();
}
 
// ---------------------------------------------------------------------
// Core operations
// ---------------------------------------------------------------------
 
void Appointment::bookAppointment(const Patient& patient, const Doctor& doctor) {
    vector<Appointment> appointments = loadAppointments();
 
    // Auto-generate the next appointment ID (highest existing + 1).
    int nextID = 1;
    for (const Appointment& a : appointments) {
        if (a.appointmentID >= nextID) {
            nextID = a.appointmentID + 1;
        }
    }
 
    string date, time;
    cout << "Booking appointment for Patient ID " << patient.getId()
         << " with Doctor ID " << doctor.getId() << "\n";
    cout << "Enter Date (DD-MM-YYYY): ";
    cin.ignore();
    getline(cin, date);
    cout << "Enter Time (HH:MM): ";
    getline(cin, time);
 
    Appointment newAppointment(nextID, patient.getId(), doctor.getId(), date, time);
    appointments.push_back(newAppointment);
    saveAppointments(appointments);
 
    cout << "Appointment booked successfully with ID " << nextID << ".\n";
}
 
void Appointment::viewAppointments() {
    vector<Appointment> appointments = loadAppointments();
 
    if (appointments.empty()) {
        cout << "No appointments found.\n";
        return;
    }
 
    cout << "----- All Appointments -----\n";
    for (const Appointment& a : appointments) {
        a.display();
    }
}
 
void Appointment::cancelAppointment(int appointmentID) {
    vector<Appointment> appointments = loadAppointments();
 
    for (size_t i = 0; i < appointments.size(); i++) {
        if (appointments[i].appointmentID == appointmentID) {
            appointments.erase(appointments.begin() + i);
            saveAppointments(appointments);
            cout << "Appointment " << appointmentID << " cancelled successfully.\n";
            return;
        }
    }
 
    cout << "Appointment with ID " << appointmentID << " not found.\n";
}
void appointmentMenu(vector<Patient>& patients) {
    int choice;
    do {
        cout << "\n===== APPOINTMENT MANAGEMENT =====\n"
             << "1. Book Appointment\n"
             << "2. View Appointments\n"
             << "3. Cancel Appointment\n"
             << "4. Back\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int pid, did;
                cout << "Enter Patient ID: "; cin >> pid;
                Patient* p = Patient::searchPatient(patients, pid);
                if (!p) { cout << "Patient not found.\n"; break; }

                cout << "Enter Doctor ID: "; cin >> did;
                vector<Doctor> doctors = Doctor::loadDoctors();
                Doctor* foundDoc = nullptr;
                for (Doctor& d : doctors) {
                    if (d.getId() == did) { foundDoc = &d; break; }
                }
                if (!foundDoc) { cout << "Doctor not found.\n"; break; }

                Appointment::bookAppointment(*p, *foundDoc);
                break;
            }
            case 2: Appointment::viewAppointments(); break;
            case 3: {
                int id;
                cout << "Enter Appointment ID: "; cin >> id;
                Appointment::cancelAppointment(id);
                break;
            }
        }
    } while (choice != 4);
}