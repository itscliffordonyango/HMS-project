#include "patient_db.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Helper function to populate Patient struct from a database row
static void populate_patient_from_row(PGresult* res, int row, Patient* patient) {
    patient->patientID = db_get_int_value(res, row, PQfnumber(res, "patientid"));
    // UserID can be NULL in the DB, PQfnumber will return -1 if column not found, handle carefully
    int col_userid = PQfnumber(res, "userid");
    if (col_userid != -1 && !PQgetisnull(res, row, col_userid)) {
        patient->userID = db_get_int_value(res, row, col_userid);
    } else {
        patient->userID = 0; // Or some other indicator for NULL, like -1, if PatientID can't be 0
    }
    db_get_string_value(res, row, PQfnumber(res, "firstname"), patient->firstName, MAX_NAME_LEN);
    db_get_string_value(res, row, PQfnumber(res, "lastname"), patient->lastName, MAX_NAME_LEN);
    db_get_string_value(res, row, PQfnumber(res, "dateofbirth"), patient->dateOfBirth, MAX_DATE_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "gender"), patient->gender, MAX_GENDER_LEN);
    db_get_string_value(res, row, PQfnumber(res, "contactphone"), patient->contactPhone, MAX_PHONE_LEN);
    db_get_string_value(res, row, PQfnumber(res, "contactemail"), patient->contactEmail, MAX_EMAIL_LEN);
    db_get_string_value(res, row, PQfnumber(res, "address"), patient->address, MAX_ADDRESS_LEN);
    db_get_string_value(res, row, PQfnumber(res, "medicalhistorysummary"), patient->medicalHistorySummary, MAX_MEDICAL_HISTORY_LEN);
    db_get_string_value(res, row, PQfnumber(res, "registrationdate"), patient->registrationDate, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "updatedat"), patient->updatedAt, MAX_DATETIME_STR_LEN);
}

int patient_db_create(DBConnection* conn, const Patient* patient) {
    const char* sql;
    int nParams;
    const char* paramValues[9];
    int paramLengths[9] = {0}; // Can be NULL if all params are null-terminated strings
    int paramFormats[9] = {0}; // 0 for text, 1 for binary

    // Handle optional UserID
    char userID_str[12];
    if (patient->userID > 0) { // Assuming UserID is positive if set
        sql = "INSERT INTO Patients (UserID, FirstName, LastName, DateOfBirth, Gender, ContactPhone, ContactEmail, Address, MedicalHistorySummary) "
              "VALUES ($1, $2, $3, $4, $5, $6, $7, $8, $9) RETURNING PatientID;";
        snprintf(userID_str, sizeof(userID_str), "%d", patient->userID);
        paramValues[0] = userID_str;
        paramValues[1] = patient->firstName;
        paramValues[2] = patient->lastName;
        paramValues[3] = patient->dateOfBirth;
        paramValues[4] = patient->gender;
        paramValues[5] = patient->contactPhone;
        paramValues[6] = patient->contactEmail;
        paramValues[7] = patient->address;
        paramValues[8] = patient->medicalHistorySummary;
        nParams = 9;
    } else {
        sql = "INSERT INTO Patients (FirstName, LastName, DateOfBirth, Gender, ContactPhone, ContactEmail, Address, MedicalHistorySummary) "
              "VALUES ($1, $2, $3, $4, $5, $6, $7, $8) RETURNING PatientID;";
        paramValues[0] = patient->firstName;
        paramValues[1] = patient->lastName;
        paramValues[2] = patient->dateOfBirth;
        paramValues[3] = patient->gender;
        paramValues[4] = patient->contactPhone;
        paramValues[5] = patient->contactEmail;
        paramValues[6] = patient->address;
        paramValues[7] = patient->medicalHistorySummary;
        nParams = 8;
    }

    PGresult* res = db_execute_params(conn, sql, nParams, paramValues, paramLengths, paramFormats, 0);
    int newPatientID = -1;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        newPatientID = db_get_int_value(res, 0, 0);
    } else {
        fprintf(stderr, "Patient creation failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return newPatientID;
}

bool patient_db_get_by_id(DBConnection* conn, int patientID, Patient* patient) {
    const char* sql = "SELECT * FROM Patients WHERE PatientID = $1;";
    char patientID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", patientID);
    const char* paramValues[] = {patientID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_patient_from_row(res, 0, patient);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get patient by ID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}

bool patient_db_get_by_userid(DBConnection* conn, int userID, Patient* patient) {
    const char* sql = "SELECT * FROM Patients WHERE UserID = $1;";
    char userID_str[12];
    snprintf(userID_str, sizeof(userID_str), "%d", userID);
    const char* paramValues[] = {userID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_patient_from_row(res, 0, patient);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get patient by UserID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}

bool patient_db_update(DBConnection* conn, const Patient* patient) {
    const char* sql;
    int nParams;
    const char* paramValues[10]; // Max params: UserID, FName, LName, DOB, Gender, Phone, Email, Address, MedHistory, PatientID for WHERE

    char userID_str[12];
    char patientID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", patient->patientID);

    if (patient->userID > 0) {
        sql = "UPDATE Patients SET UserID = $1, FirstName = $2, LastName = $3, DateOfBirth = $4, Gender = $5, "
              "ContactPhone = $6, ContactEmail = $7, Address = $8, MedicalHistorySummary = $9, UpdatedAt = CURRENT_TIMESTAMP "
              "WHERE PatientID = $10;";
        snprintf(userID_str, sizeof(userID_str), "%d", patient->userID);
        paramValues[0] = userID_str;
        paramValues[1] = patient->firstName;
        paramValues[2] = patient->lastName;
        paramValues[3] = patient->dateOfBirth;
        paramValues[4] = patient->gender;
        paramValues[5] = patient->contactPhone;
        paramValues[6] = patient->contactEmail;
        paramValues[7] = patient->address;
        paramValues[8] = patient->medicalHistorySummary;
        paramValues[9] = patientID_str;
        nParams = 10;
    } else { // UserID is not being set or is being cleared (set to NULL)
        sql = "UPDATE Patients SET UserID = NULL, FirstName = $1, LastName = $2, DateOfBirth = $3, Gender = $4, "
              "ContactPhone = $5, ContactEmail = $6, Address = $7, MedicalHistorySummary = $8, UpdatedAt = CURRENT_TIMESTAMP "
              "WHERE PatientID = $9;";
        paramValues[0] = patient->firstName;
        paramValues[1] = patient->lastName;
        paramValues[2] = patient->dateOfBirth;
        paramValues[3] = patient->gender;
        paramValues[4] = patient->contactPhone;
        paramValues[5] = patient->contactEmail;
        paramValues[6] = patient->address;
        paramValues[7] = patient->medicalHistorySummary;
        paramValues[8] = patientID_str;
        nParams = 9;
    }

    PGresult* res = db_execute_params(conn, sql, nParams, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Patient update failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}

bool patient_db_delete(DBConnection* conn, int patientID) {
    const char* sql = "DELETE FROM Patients WHERE PatientID = $1;";
    char patientID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", patientID);
    const char* paramValues[] = {patientID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Patient deletion failed or patient not found: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}
