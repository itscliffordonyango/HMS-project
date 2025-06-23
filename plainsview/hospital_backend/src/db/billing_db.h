#ifndef BILLING_DB_H
#define BILLING_DB_H

#include "database.h"
#include "../models/models.h"
#include <stdbool.h>

/**
 * @brief Creates a new bill in the database.
 * @param conn Database connection.
 * @param bill Pointer to the Bill struct. BillID is ignored.
 * @return The BillID of the new bill, or -1 on failure.
 */
int bill_db_create(DBConnection* conn, const Bill* bill);

/**
 * @brief Retrieves a bill by its BillID.
 * @param conn Database connection.
 * @param billID The ID of the bill.
 * @param bill Pointer to a Bill struct to be populated.
 * @return True if found, false otherwise.
 */
bool bill_db_get_by_id(DBConnection* conn, int billID, Bill* bill);

/**
 * @brief Updates an existing bill's information (e.g., amount_paid, payment_status).
 * @param conn Database connection.
 * @param bill Pointer to the Bill struct with updated data. BillID must be set.
 * @return True if successful, false otherwise.
 */
bool bill_db_update(DBConnection* conn, const Bill* bill);

/**
 * @brief Deletes a bill by its BillID. (Use with caution)
 * @param conn Database connection.
 * @param billID The ID of the bill to delete.
 * @return True if successful, false otherwise.
 */
bool bill_db_delete(DBConnection* conn, int billID);

/**
 * @brief Retrieves all bills for a given PatientID.
 * @param conn Database connection.
 * @param patientID The ID of the patient.
 * @param bills Array of Bill structs to be populated.
 * @param max_bills Max number of bills the array can hold.
 * @return Number of bills retrieved, or -1 on error.
 */
int bill_db_get_for_patient(DBConnection* conn, int patientID, Bill bills[], int max_bills);

/**
 * @brief Retrieves a bill by its AppointmentID (if linked).
 * @param conn Database connection.
 * @param appointmentID The AppointmentID linked to the bill.
 * @param bill Pointer to a Bill struct to be populated.
 * @return True if found, false otherwise.
 */
bool bill_db_get_by_appointment_id(DBConnection* conn, int appointmentID, Bill* bill);


// Functions for BillItems (if implementing detailed itemization)
/**
 * @brief Adds an item to a bill.
 * @param conn Database connection.
 * @param item Pointer to the BillItem struct. BillItemID is ignored.
 * @return The BillItemID of the new item, or -1 on failure.
 */
int bill_item_db_add(DBConnection* conn, const BillItem* item);

/**
 * @brief Retrieves all items for a given BillID.
 * @param conn Database connection.
 * @param billID The ID of the bill.
 * @param items Array of BillItem structs to be populated.
 * @param max_items Max number of items the array can hold.
 * @return Number of items retrieved, or -1 on error.
 */
int bill_item_db_get_for_bill(DBConnection* conn, int billID, BillItem items[], int max_items);

#endif // BILLING_DB_H
