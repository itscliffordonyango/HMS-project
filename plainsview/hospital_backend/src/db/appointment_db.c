#include "appointment_db.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Helper function to populate Appointment struct from a database row
static void populate_appointment_from_row(PGresult* res, int row, Appointment* appointment) {
    appointment->appointmentID = db_get_int_value(res, row, PQfnumber(res, "appointmentid"));
    appointment->patientID = db_get_int_value(res, row, PQfnumber(res, "patientid"));
    appointment->doctorID = db_get_int_value(res, row, PQfnumber(res, "doctorid"));
    db_get_string_value(res, row, PQfnumber(res, "appointmentdatetime"), appointment->appointmentDateTime, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "scheduledat"), appointment->scheduledAt, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "status"), appointment->status, MAX_STATUS_LEN);
    db_get_string_value(res, row, PQfnumber(res, "reasonforvisit"), appointment->reasonForVisit, MAX_TEXT_LEN);
    db_get_string_value(res, row, PQfnumber(res, "notes"), appointment->notes, MAX_TEXT_LEN);
    db_get_string_value(res, row, PQfnumber(res, "createdat"), appointment->createdAt, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "updatedat"), appointment->updatedAt, MAX_DATETIME_STR_LEN);
}

int appointment_db_create(DBConnection* conn, const Appointment* appointment) {
    const char* sql = "INSERT INTO Appointments (PatientID, DoctorID, AppointmentDateTime, Status, ReasonForVisit, Notes) "
                      "VALUES ($1, $2, $3, $4, $5, $6) RETURNING AppointmentID;";

    char patientID_str[12];
    char doctorID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", appointment->patientID);
    snprintf(doctorID_str, sizeof(doctorID_str), "%d", appointment->doctorID);

    const char* paramValues[6];
    paramValues[0] = patientID_str;
    paramValues[1] = doctorID_str;
    paramValues[2] = appointment->appointmentDateTime; // Assuming "YYYY-MM-DD HH:MM:SS+ZZ" or similar PostgreSQL understands
    paramValues[3] = appointment->status;
    paramValues[4] = appointment->reasonForVisit;
    paramValues[5] = appointment->notes;

    PGresult* res = db_execute_params(conn, sql, 6, paramValues, NULL, NULL, 0);
    int newAppointmentID = -1;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        newAppointmentID = db_get_int_value(res, 0, 0);
    } else {
        fprintf(stderr, "Appointment creation failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return newAppointmentID;
}

bool appointment_db_get_by_id(DBConnection* conn, int appointmentID, Appointment* appointment) {
    const char* sql = "SELECT * FROM Appointments WHERE AppointmentID = $1;";
    char appointmentID_str[12];
    snprintf(appointmentID_str, sizeof(appointmentID_str), "%d", appointmentID);
    const char* paramValues[] = {appointmentID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_appointment_from_row(res, 0, appointment);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get appointment by ID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}

bool appointment_db_update(DBConnection* conn, const Appointment* appointment) {
    const char* sql = "UPDATE Appointments SET PatientID = $1, DoctorID = $2, AppointmentDateTime = $3, "
                      "Status = $4, ReasonForVisit = $5, Notes = $6, UpdatedAt = CURRENT_TIMESTAMP "
                      "WHERE AppointmentID = $7;";

    char patientID_str[12];
    char doctorID_str[12];
    char appointmentID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", appointment->patientID);
    snprintf(doctorID_str, sizeof(doctorID_str), "%d", appointment->doctorID);
    snprintf(appointmentID_str, sizeof(appointmentID_str), "%d", appointment->appointmentID);

    const char* paramValues[7];
    paramValues[0] = patientID_str;
    paramValues[1] = doctorID_str;
    paramValues[2] = appointment->appointmentDateTime;
    paramValues[3] = appointment->status;
    paramValues[4] = appointment->reasonForVisit;
    paramValues[5] = appointment->notes;
    paramValues[6] = appointmentID_str;

    PGresult* res = db_execute_params(conn, sql, 7, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Appointment update failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}

bool appointment_db_delete(DBConnection* conn, int appointmentID) {
    const char* sql = "DELETE FROM Appointments WHERE AppointmentID = $1;";
    char appointmentID_str[12];
    snprintf(appointmentID_str, sizeof(appointmentID_str), "%d", appointmentID);
    const char* paramValues[] = {appointmentID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Appointment deletion failed or appointment not found: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}

int appointment_db_get_for_patient(DBConnection* conn, int patientID, Appointment appointments[], int max_appointments) {
    const char* sql = "SELECT * FROM Appointments WHERE PatientID = $1 ORDER BY AppointmentDateTime DESC;";
    char patientID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", patientID);
    const char* paramValues[] = {patientID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    int count = 0;

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        int num_rows = PQntuples(res);
        for (int i = 0; i < num_rows && i < max_appointments; i++) {
            populate_appointment_from_row(res, i, &appointments[i]);
            count++;
        }
    } else {
        fprintf(stderr, "Failed to get appointments for patient: %s\n", PQerrorMessage(conn));
        PQclear(res);
        return -1; // Error
    }
    PQclear(res);
    return count;
}

int appointment_db_get_for_doctor(DBConnection* conn, int doctorID, Appointment appointments[], int max_appointments) {
    const char* sql = "SELECT * FROM Appointments WHERE DoctorID = $1 ORDER BY AppointmentDateTime DESC;";
    char doctorID_str[12];
    snprintf(doctorID_str, sizeof(doctorID_str), "%d", doctorID);
    const char* paramValues[] = {doctorID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    int count = 0;

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        int num_rows = PQntuples(res);
        for (int i = 0; i < num_rows && i < max_appointments; i++) {
            populate_appointment_from_row(res, i, &appointments[i]);
            count++;
        }
    } else {
        fprintf(stderr, "Failed to get appointments for doctor: %s\n", PQerrorMessage(conn));
        PQclear(res);
        return -1; // Error
    }
    PQclear(res);
    return count;
}
