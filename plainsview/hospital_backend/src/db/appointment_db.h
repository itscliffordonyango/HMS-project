#ifndef APPOINTMENT_DB_H
#define APPOINTMENT_DB_H

#include "database.h"
#include "../models/models.h"
#include <stdbool.h>

/**
 * @brief Creates a new appointment in the database.
 * @param conn Database connection.
 * @param appointment Pointer to the Appointment struct. AppointmentID is ignored.
 * @return The AppointmentID of the new appointment, or -1 on failure.
 */
int appointment_db_create(DBConnection* conn, const Appointment* appointment);

/**
 * @brief Retrieves an appointment by its AppointmentID.
 * @param conn Database connection.
 * @param appointmentID The ID of the appointment.
 * @param appointment Pointer to an Appointment struct to be populated.
 * @return True if found, false otherwise.
 */
bool appointment_db_get_by_id(DBConnection* conn, int appointmentID, Appointment* appointment);

/**
 * @brief Updates an existing appointment's information.
 * (e.g., status, notes, time - though time changes might need careful handling).
 * @param conn Database connection.
 * @param appointment Pointer to the Appointment struct with updated data. AppointmentID must be set.
 * @return True if successful, false otherwise.
 */
bool appointment_db_update(DBConnection* conn, const Appointment* appointment);

/**
 * @brief Deletes an appointment by its AppointmentID.
 * @param conn Database connection.
 * @param appointmentID The ID of the appointment to delete.
 * @return True if successful, false otherwise.
 */
bool appointment_db_delete(DBConnection* conn, int appointmentID);

/**
 * @brief Retrieves all appointments for a given PatientID.
 * @param conn Database connection.
 * @param patientID The ID of the patient.
 * @param appointments Array of Appointment structs to be populated.
 * @param max_appointments Max number of appointments the array can hold.
 * @return Number of appointments retrieved, or -1 on error.
 */
int appointment_db_get_for_patient(DBConnection* conn, int patientID, Appointment appointments[], int max_appointments);

/**
 * @brief Retrieves all appointments for a given DoctorID.
 * @param conn Database connection.
 * @param doctorID The ID of the doctor.
 * @param appointments Array of Appointment structs to be populated.
 * @param max_appointments Max number of appointments the array can hold.
 * @return Number of appointments retrieved, or -1 on error.
 */
int appointment_db_get_for_doctor(DBConnection* conn, int doctorID, Appointment appointments[], int max_appointments);

// TODO: Add functions for date range queries, status queries, etc.

#endif // APPOINTMENT_DB_H
