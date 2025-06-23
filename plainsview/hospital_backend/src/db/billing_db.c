#include "billing_db.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For atof, atoi

// Helper function to populate Bill struct from a database row
static void populate_bill_from_row(PGresult* res, int row, Bill* bill) {
    bill->billID = db_get_int_value(res, row, PQfnumber(res, "billid"));
    bill->patientID = db_get_int_value(res, row, PQfnumber(res, "patientid"));

    int col_appointmentid = PQfnumber(res, "appointmentid");
    if (col_appointmentid != -1 && !PQgetisnull(res, row, col_appointmentid)) {
        bill->appointmentID = db_get_int_value(res, row, col_appointmentid);
    } else {
        bill->appointmentID = 0; // Or -1, indicating no specific appointment linked
    }

    bill->totalAmount = db_get_double_value(res, row, PQfnumber(res, "totalamount"));
    bill->amountPaid = db_get_double_value(res, row, PQfnumber(res, "amountpaid"));
    db_get_string_value(res, row, PQfnumber(res, "paymentstatus"), bill->paymentStatus, MAX_STATUS_LEN);
    db_get_string_value(res, row, PQfnumber(res, "billdate"), bill->billDate, MAX_DATE_STR_LEN);

    int col_duedate = PQfnumber(res, "duedate");
    if (col_duedate != -1 && !PQgetisnull(res, row, col_duedate)) {
        db_get_string_value(res, row, col_duedate, bill->dueDate, MAX_DATE_STR_LEN);
    } else {
        bill->dueDate[0] = '\0'; // Empty string for NULL due date
    }

    db_get_string_value(res, row, PQfnumber(res, "notes"), bill->notes, MAX_TEXT_LEN);
    db_get_string_value(res, row, PQfnumber(res, "createdat"), bill->createdAt, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "updatedat"), bill->updatedAt, MAX_DATETIME_STR_LEN);
}

// Helper function to populate BillItem struct from a database row
static void populate_bill_item_from_row(PGresult* res, int row, BillItem* item) {
    item->billItemID = db_get_int_value(res, row, PQfnumber(res, "billitemid"));
    item->billID = db_get_int_value(res, row, PQfnumber(res, "billid"));
    db_get_string_value(res, row, PQfnumber(res, "itemdescription"), item->itemDescription, MAX_NAME_LEN);
    item->quantity = db_get_int_value(res, row, PQfnumber(res, "quantity"));
    item->unitPrice = db_get_double_value(res, row, PQfnumber(res, "unitprice"));
    item->totalPrice = db_get_double_value(res, row, PQfnumber(res, "totalprice"));
    db_get_string_value(res, row, PQfnumber(res, "createdat"), item->createdAt, MAX_DATETIME_STR_LEN);
}


int bill_db_create(DBConnection* conn, const Bill* bill) {
    const char* sql;
    int nParams;
    // PatientID, AppointmentID (optional), TotalAmount, AmountPaid, PaymentStatus, BillDate, DueDate (optional), Notes
    const char* paramValues[8];

    char patientID_str[12];
    char appointmentID_str[12]; // Only if bill->appointmentID > 0
    char totalAmount_str[32];
    char amountPaid_str[32];

    snprintf(patientID_str, sizeof(patientID_str), "%d", bill->patientID);
    snprintf(totalAmount_str, sizeof(totalAmount_str), "%.2f", bill->totalAmount);
    snprintf(amountPaid_str, sizeof(amountPaid_str), "%.2f", bill->amountPaid);

    int current_param = 0;
    paramValues[current_param++] = patientID_str;

    if (bill->appointmentID > 0) { // Assuming appointmentID is positive if set
        sql = "INSERT INTO Bills (PatientID, AppointmentID, TotalAmount, AmountPaid, PaymentStatus, BillDate, DueDate, Notes) "
              "VALUES ($1, $2, $3, $4, $5, $6, $7, $8) RETURNING BillID;";
        snprintf(appointmentID_str, sizeof(appointmentID_str), "%d", bill->appointmentID);
        paramValues[current_param++] = appointmentID_str;
    } else {
        sql = "INSERT INTO Bills (PatientID, TotalAmount, AmountPaid, PaymentStatus, BillDate, DueDate, Notes) "
              "VALUES ($1, $2, $3, $4, $5, $6, $7) RETURNING BillID;";
        // Note: paramValues[0] is already patientID_str
    }

    paramValues[current_param++] = totalAmount_str;
    paramValues[current_param++] = amountPaid_str;
    paramValues[current_param++] = bill->paymentStatus;
    paramValues[current_param++] = bill->billDate;

    if (strlen(bill->dueDate) > 0) {
        paramValues[current_param++] = bill->dueDate;
    } else { // DueDate is optional
        if (bill->appointmentID > 0) { // Adjust SQL if DueDate is NULL
             sql = "INSERT INTO Bills (PatientID, AppointmentID, TotalAmount, AmountPaid, PaymentStatus, BillDate, Notes) "
                   "VALUES ($1, $2, $3, $4, $5, $6, $7) RETURNING BillID;";
        } else {
             sql = "INSERT INTO Bills (PatientID, TotalAmount, AmountPaid, PaymentStatus, BillDate, Notes) "
                   "VALUES ($1, $2, $3, $4, $5, $6) RETURNING BillID;";
        }
        // current_param does not increment for dueDate
    }
    paramValues[current_param++] = bill->notes;
    nParams = current_param;


    PGresult* res = db_execute_params(conn, sql, nParams, paramValues, NULL, NULL, 0);
    int newBillID = -1;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        newBillID = db_get_int_value(res, 0, 0);
    } else {
        fprintf(stderr, "Bill creation failed: %s\nSQL: %s\n", PQerrorMessage(conn), sql);
    }

    PQclear(res);
    return newBillID;
}


bool bill_db_get_by_id(DBConnection* conn, int billID, Bill* bill) {
    const char* sql = "SELECT * FROM Bills WHERE BillID = $1;";
    char billID_str[12];
    snprintf(billID_str, sizeof(billID_str), "%d", billID);
    const char* paramValues[] = {billID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_bill_from_row(res, 0, bill);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get bill by ID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}

bool bill_db_update(DBConnection* conn, const Bill* bill) {
    // For simplicity, allowing update of most fields. A real system might restrict this.
    const char* sql_template_with_duedate = "UPDATE Bills SET PatientID = $1, AppointmentID = $2, TotalAmount = $3, AmountPaid = $4, "
                                 "PaymentStatus = $5, BillDate = $6, DueDate = $7, Notes = $8, UpdatedAt = CURRENT_TIMESTAMP "
                                 "WHERE BillID = $9;";
    const char* sql_template_null_duedate = "UPDATE Bills SET PatientID = $1, AppointmentID = $2, TotalAmount = $3, AmountPaid = $4, "
                                 "PaymentStatus = $5, BillDate = $6, DueDate = NULL, Notes = $7, UpdatedAt = CURRENT_TIMESTAMP "
                                 "WHERE BillID = $8;";
    const char* sql_template_no_appt_with_duedate = "UPDATE Bills SET PatientID = $1, AppointmentID = NULL, TotalAmount = $2, AmountPaid = $3, "
                                 "PaymentStatus = $4, BillDate = $5, DueDate = $6, Notes = $7, UpdatedAt = CURRENT_TIMESTAMP "
                                 "WHERE BillID = $8;";
    const char* sql_template_no_appt_null_duedate = "UPDATE Bills SET PatientID = $1, AppointmentID = NULL, TotalAmount = $2, AmountPaid = $3, "
                                 "PaymentStatus = $4, BillDate = $5, DueDate = NULL, Notes = $6, UpdatedAt = CURRENT_TIMESTAMP "
                                 "WHERE BillID = $7;";
    const char* sql_to_use;

    char patientID_str[12];
    char appointmentID_str[12];
    char totalAmount_str[32];
    char amountPaid_str[32];
    char billID_str[12];

    snprintf(patientID_str, sizeof(patientID_str), "%d", bill->patientID);
    snprintf(totalAmount_str, sizeof(totalAmount_str), "%.2f", bill->totalAmount);
    snprintf(amountPaid_str, sizeof(amountPaid_str), "%.2f", bill->amountPaid);
    snprintf(billID_str, sizeof(billID_str), "%d", bill->billID);

    const char* paramValues[9];
    int nParams = 0;

    paramValues[nParams++] = patientID_str;

    if (bill->appointmentID > 0) {
        snprintf(appointmentID_str, sizeof(appointmentID_str), "%d", bill->appointmentID);
        paramValues[nParams++] = appointmentID_str;
        paramValues[nParams++] = totalAmount_str;
        paramValues[nParams++] = amountPaid_str;
        paramValues[nParams++] = bill->paymentStatus;
        paramValues[nParams++] = bill->billDate;
        if (strlen(bill->dueDate) > 0) {
            paramValues[nParams++] = bill->dueDate;
            sql_to_use = sql_template_with_duedate;
        } else {
            sql_to_use = sql_template_null_duedate;
        }
        paramValues[nParams++] = bill->notes;
        paramValues[nParams++] = billID_str;
    } else { // No appointment ID
        paramValues[nParams++] = totalAmount_str;
        paramValues[nParams++] = amountPaid_str;
        paramValues[nParams++] = bill->paymentStatus;
        paramValues[nParams++] = bill->billDate;
        if (strlen(bill->dueDate) > 0) {
            paramValues[nParams++] = bill->dueDate;
            sql_to_use = sql_template_no_appt_with_duedate;
        } else {
            sql_to_use = sql_template_no_appt_null_duedate;
        }
        paramValues[nParams++] = bill->notes;
        paramValues[nParams++] = billID_str;
    }

    PGresult* res = db_execute_params(conn, sql_to_use, nParams, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Bill update failed: %s\nSQL: %s\n", PQerrorMessage(conn), sql_to_use);
    }

    PQclear(res);
    return success;
}

bool bill_db_delete(DBConnection* conn, int billID) {
    // Consider implications: should deleting a bill also delete its items? (Handled by ON DELETE CASCADE in schema)
    const char* sql = "DELETE FROM Bills WHERE BillID = $1;";
    char billID_str[12];
    snprintf(billID_str, sizeof(billID_str), "%d", billID);
    const char* paramValues[] = {billID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true;
    } else {
        fprintf(stderr, "Bill deletion failed or bill not found: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}

int bill_db_get_for_patient(DBConnection* conn, int patientID, Bill bills[], int max_bills) {
    const char* sql = "SELECT * FROM Bills WHERE PatientID = $1 ORDER BY BillDate DESC;";
    char patientID_str[12];
    snprintf(patientID_str, sizeof(patientID_str), "%d", patientID);
    const char* paramValues[] = {patientID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    int count = 0;

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        int num_rows = PQntuples(res);
        for (int i = 0; i < num_rows && i < max_bills; i++) {
            populate_bill_from_row(res, i, &bills[i]);
            count++;
        }
    } else {
        fprintf(stderr, "Failed to get bills for patient: %s\n", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    PQclear(res);
    return count;
}

bool bill_db_get_by_appointment_id(DBConnection* conn, int appointmentID, Bill* bill) {
    const char* sql = "SELECT * FROM Bills WHERE AppointmentID = $1;";
    char appointmentID_str[12];
    snprintf(appointmentID_str, sizeof(appointmentID_str), "%d", appointmentID);
    const char* paramValues[] = {appointmentID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_bill_from_row(res, 0, bill);
        found = true;
    } else if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 0) {
        // Not an error, just not found
    } else {
        fprintf(stderr, "Failed to get bill by AppointmentID: %s\n", PQerrorMessage(conn));
    }
    PQclear(res);
    return found;
}


// BillItems implementations
int bill_item_db_add(DBConnection* conn, const BillItem* item) {
    const char* sql = "INSERT INTO BillItems (BillID, ItemDescription, Quantity, UnitPrice, TotalPrice) "
                      "VALUES ($1, $2, $3, $4, $5) RETURNING BillItemID;";

    char billID_str[12];
    char quantity_str[12];
    char unitPrice_str[32];
    char totalPrice_str[32];

    snprintf(billID_str, sizeof(billID_str), "%d", item->billID);
    snprintf(quantity_str, sizeof(quantity_str), "%d", item->quantity);
    snprintf(unitPrice_str, sizeof(unitPrice_str), "%.2f", item->unitPrice);
    snprintf(totalPrice_str, sizeof(totalPrice_str), "%.2f", item->totalPrice);

    const char* paramValues[5];
    paramValues[0] = billID_str;
    paramValues[1] = item->itemDescription;
    paramValues[2] = quantity_str;
    paramValues[3] = unitPrice_str;
    paramValues[4] = totalPrice_str;

    PGresult* res = db_execute_params(conn, sql, 5, paramValues, NULL, NULL, 0);
    int newBillItemID = -1;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        newBillItemID = db_get_int_value(res, 0, 0);
    } else {
        fprintf(stderr, "Bill item creation failed: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return newBillItemID;
}

int bill_item_db_get_for_bill(DBConnection* conn, int billID, BillItem items[], int max_items) {
    const char* sql = "SELECT * FROM BillItems WHERE BillID = $1 ORDER BY BillItemID ASC;";
    char billID_str[12];
    snprintf(billID_str, sizeof(billID_str), "%d", billID);
    const char* paramValues[] = {billID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    int count = 0;

    if (PQresultStatus(res) == PGRES_TUPLES_OK) {
        int num_rows = PQntuples(res);
        for (int i = 0; i < num_rows && i < max_items; i++) {
            populate_bill_item_from_row(res, i, &items[i]);
            count++;
        }
    } else {
        fprintf(stderr, "Failed to get bill items for bill: %s\n", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    PQclear(res);
    return count;
}
