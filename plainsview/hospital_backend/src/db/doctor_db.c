#include "doctor_db.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Helper function to populate Doctor struct from a database row
static void populate_doctor_from_row(PGresult* res, int row, Doctor* doctor) {
    doctor->doctorID = db_get_int_value(res, row, PQfnumber(res, "doctorid"));
    int col_userid = PQfnumber(res, "userid");
    if (col_userid != -1 && !PQgetisnull(res, row, col_userid)) {
        doctor->userID = db_get_int_value(res, row, col_userid);
    } else {
        doctor->userID = 0; // Or -1 if DoctorID can't be 0
    }
    db_get_string_value(res, row, PQfnumber(res, "firstname"), doctor->firstName, MAX_NAME_LEN);
    db_get_string_value(res, row, PQfnumber(res, "lastname"), doctor->lastName, MAX_NAME_LEN);
    db_get_string_value(res, row, PQfnumber(res, "specialization"), doctor->specialization, MAX_SPECIALIZATION_LEN);
    db_get_string_value(res, row, PQfnumber(res, "contactphone"), doctor->contactPhone, MAX_PHONE_LEN);
    db_get_string_value(res, row, PQfnumber(res, "contactemail"), doctor->contactEmail, MAX_EMAIL_LEN);
    db_get_string_value(res, row, PQfnumber(res, "licensenumber"), doctor->licenseNumber, MAX_LICENSE_LEN);
    db_get_string_value(res, row, PQfnumber(res, "createdat"), doctor->createdAt, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "updatedat"), doctor->updatedAt, MAX_DATETIME_STR_LEN);
}

int doctor_db_create(DBConnection* conn, const Doctor* doctor) {
    const char* sql;
    int nParams;
    const char* paramValues[7]; // UserID, FName, LName, Spec, Phone, Email, License

    char userID_str[12];
    if (doctor->userID > 0) {
        sql = "INSERT INTO Doctors (UserID, FirstName, LastName, Specialization, ContactPhone, ContactEmail, LicenseNumber) "
              "VALUES ($1, $2, $3, $4, $5, $6, $7) RETURNING DoctorID;";
        snprintf(userID_str, sizeof(userID_str), "%d", doctor->userID);
        paramValues[0] = userID_str;
        paramValues[1] = doctor->firstName;
        paramValues[2] = doctor->lastName;
        paramValues[3] = doctor->specialization;
        paramValues[4] = doctor->contactPhone;
        paramValues[5] = doctor->contactEmail;
        paramValues[6] = doctor->licenseNumber;
        nParams = 7;
    } else {
        sql = "INSERT INTO Doctors (FirstName, LastName, Specialization, ContactPhone, ContactEmail, LicenseNumber) "
              "VALUES ($1, $2, $3, $4, $5, $6) RETURNING DoctorID;";
        paramValues[0] = doctor->firstName;
        paramValues[1] = doctor->lastName;
        paramValues[2] = doctor->specialization;
        paramValues[3] = doctor->contactPhone;
        paramValues[4] = doctor->contactEmail;
        paramValues[5] = doctor->licenseNumber;
        nParams = 6;
    }

    PGresult* res = db_execute_params(conn, sql, nParams, paramValues, NULL, NULL, 0);
    int newDoctorID = -1;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        newDoctorID = db_get_int_value(res, 0, 0);
    } else {
        fprintf(stderr, "Doctor creation failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return newDoctorID;
}

bool doctor_db_get_by_id(DBConnection* conn, int doctorID, Doctor* doctor) {
    const char* sql = "SELECT * FROM Doctors WHERE DoctorID = $1;";
    char doctorID_str[12];
    snprintf(doctorID_str, sizeof(doctorID_str), "%d", doctorID);
    const char* paramValues[] = {doctorID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_doctor_from_row(res, 0, doctor);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get doctor by ID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}

bool doctor_db_get_by_userid(DBConnection* conn, int userID, Doctor* doctor) {
    const char* sql = "SELECT * FROM Doctors WHERE UserID = $1;";
    char userID_str[12];
    snprintf(userID_str, sizeof(userID_str), "%d", userID);
    const char* paramValues[] = {userID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_doctor_from_row(res, 0, doctor);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get doctor by UserID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}

bool doctor_db_update(DBConnection* conn, const Doctor* doctor) {
    const char* sql;
    int nParams;
    // Max params: UserID, FName, LName, Spec, Phone, Email, License, DoctorID for WHERE
    const char* paramValues[8];

    char userID_str[12];
    char doctorID_str[12];
    snprintf(doctorID_str, sizeof(doctorID_str), "%d", doctor->doctorID);

    if (doctor->userID > 0) {
        sql = "UPDATE Doctors SET UserID = $1, FirstName = $2, LastName = $3, Specialization = $4, "
              "ContactPhone = $5, ContactEmail = $6, LicenseNumber = $7, UpdatedAt = CURRENT_TIMESTAMP "
              "WHERE DoctorID = $8;";
        snprintf(userID_str, sizeof(userID_str), "%d", doctor->userID);
        paramValues[0] = userID_str;
        paramValues[1] = doctor->firstName;
        paramValues[2] = doctor->lastName;
        paramValues[3] = doctor->specialization;
        paramValues[4] = doctor->contactPhone;
        paramValues[5] = doctor->contactEmail;
        paramValues[6] = doctor->licenseNumber;
        paramValues[7] = doctorID_str;
        nParams = 8;
    } else {
        sql = "UPDATE Doctors SET UserID = NULL, FirstName = $1, LastName = $2, Specialization = $3, "
              "ContactPhone = $4, ContactEmail = $5, LicenseNumber = $6, UpdatedAt = CURRENT_TIMESTAMP "
              "WHERE DoctorID = $7;";
        paramValues[0] = doctor->firstName;
        paramValues[1] = doctor->lastName;
        paramValues[2] = doctor->specialization;
        paramValues[3] = doctor->contactPhone;
        paramValues[4] = doctor->contactEmail;
        paramValues[5] = doctor->licenseNumber;
        paramValues[6] = doctorID_str;
        nParams = 7;
    }

    PGresult* res = db_execute_params(conn, sql, nParams, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Doctor update failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}

bool doctor_db_delete(DBConnection* conn, int doctorID) {
    const char* sql = "DELETE FROM Doctors WHERE DoctorID = $1;";
    char doctorID_str[12];
    snprintf(doctorID_str, sizeof(doctorID_str), "%d", doctorID);
    const char* paramValues[] = {doctorID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Doctor deletion failed or doctor not found: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}
