#ifndef PATIENT_DB_H
#define PATIENT_DB_H

#include "database.h"
#include "../models/models.h"
#include <stdbool.h>

/**
 * @brief Creates a new patient in the database.
 * Assumes UserID (if applicable) is already created and validated.
 * @param conn Database connection.
 * @param patient Pointer to the Patient struct. PatientID is ignored (auto-gen).
 * @return The PatientID of the newly created patient, or -1 on failure.
 */
int patient_db_create(DBConnection* conn, const Patient* patient);

/**
 * @brief Retrieves a patient by their PatientID.
 * @param conn Database connection.
 * @param patientID The ID of the patient.
 * @param patient Pointer to a Patient struct to be populated.
 * @return True if found, false otherwise.
 */
bool patient_db_get_by_id(DBConnection* conn, int patientID, Patient* patient);

/**
 * @brief Retrieves a patient by their UserID (if linked).
 * @param conn Database connection.
 * @param userID The UserID linked to the patient.
 * @param patient Pointer to a Patient struct to be populated.
 * @return True if found, false otherwise.
 */
bool patient_db_get_by_userid(DBConnection* conn, int userID, Patient* patient);

/**
 * @brief Updates an existing patient's information.
 * @param conn Database connection.
 * @param patient Pointer to the Patient struct with updated data. PatientID must be set.
 * @return True if successful, false otherwise.
 */
bool patient_db_update(DBConnection* conn, const Patient* patient);

/**
 * @brief Deletes a patient by their PatientID.
 * @param conn Database connection.
 * @param patientID The ID of the patient to delete.
 * @return True if successful, false otherwise.
 */
bool patient_db_delete(DBConnection* conn, int patientID);

// TODO: Add functions to search patients by name, etc.
// bool patient_db_search_by_name(DBConnection* conn, const char* name_query, Patient patients[], int* count, int max_patients);

#endif // PATIENT_DB_H
