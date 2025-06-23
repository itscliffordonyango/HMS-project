#ifndef DOCTOR_DB_H
#define DOCTOR_DB_H

#include "database.h"
#include "../models/models.h"
#include <stdbool.h>

/**
 * @brief Creates a new doctor in the database.
 * Assumes UserID (if applicable) is already created and validated.
 * @param conn Database connection.
 * @param doctor Pointer to the Doctor struct. DoctorID is ignored (auto-gen).
 * @return The DoctorID of the newly created doctor, or -1 on failure.
 */
int doctor_db_create(DBConnection* conn, const Doctor* doctor);

/**
 * @brief Retrieves a doctor by their DoctorID.
 * @param conn Database connection.
 * @param doctorID The ID of the doctor.
 * @param doctor Pointer to a Doctor struct to be populated.
 * @return True if found, false otherwise.
 */
bool doctor_db_get_by_id(DBConnection* conn, int doctorID, Doctor* doctor);

/**
 * @brief Retrieves a doctor by their UserID (if linked).
 * @param conn Database connection.
 * @param userID The UserID linked to the doctor.
 * @param doctor Pointer to a Doctor struct to be populated.
 * @return True if found, false otherwise.
 */
bool doctor_db_get_by_userid(DBConnection* conn, int userID, Doctor* doctor);

/**
 * @brief Updates an existing doctor's information.
 * @param conn Database connection.
 * @param doctor Pointer to the Doctor struct with updated data. DoctorID must be set.
 * @return True if successful, false otherwise.
 */
bool doctor_db_update(DBConnection* conn, const Doctor* doctor);

/**
 * @brief Deletes a doctor by their DoctorID.
 * @param conn Database connection.
 * @param doctorID The ID of the doctor to delete.
 * @return True if successful, false otherwise.
 */
bool doctor_db_delete(DBConnection* conn, int doctorID);

// TODO: Add functions to search doctors by name, specialization, etc.

#endif // DOCTOR_DB_H
