#ifndef APPOINTMENT_H
#define APPOINTMENT_H

// typedef struct {
//     int id;
//     int patientId;
//     int doctorId;
//     char date[20];
//     char time[10];
// } Appointment;

void addAppointment();
void viewAppointments();
void deleteAppointment(int id);
void appointmentMenu();

#endif
