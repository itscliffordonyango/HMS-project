#ifndef MODELS_H
#define MODELS_H

#include <time.h> // For time_t if we decide to use it for dates/timestamps

// Max string lengths (should match or be less than database schema to prevent truncation issues if not dynamically allocating)
#define MAX_USERNAME_LEN 101
#define MAX_PASSWORD_HASH_LEN 256
#define MAX_ROLE_LEN 51
#define MAX_EMAIL_LEN 256
#define MAX_NAME_LEN 101
#define MAX_GENDER_LEN 21
#define MAX_PHONE_LEN 21
#define MAX_ADDRESS_LEN 512 // Assuming TEXT can be large
#define MAX_MEDICAL_HISTORY_LEN 2048 // Assuming TEXT can be large
#define MAX_SPECIALIZATION_LEN 151
#define MAX_LICENSE_LEN 101
#define MAX_DATETIME_STR_LEN 30 // For ISO 8601 format e.g., "YYYY-MM-DD HH:MM:SS+ZZ"
#define MAX_DATE_STR_LEN 11     // For "YYYY-MM-DD"
#define MAX_STATUS_LEN 51
#define MAX_TEXT_LEN 2048 // Generic large text field

// Users Table Model
typedef struct {
    int userID;
    char username[MAX_USERNAME_LEN];
    char passwordHash[MAX_PASSWORD_HASH_LEN]; // For storing new passwords to be hashed or hashes from DB
    char role[MAX_ROLE_LEN];
    char email[MAX_EMAIL_LEN];
    char createdAt[MAX_DATETIME_STR_LEN];
    char updatedAt[MAX_DATETIME_STR_LEN];
} User;

// Patients Table Model
typedef struct {
    int patientID;
    int userID; // Link to Users table
    char firstName[MAX_NAME_LEN];
    char lastName[MAX_NAME_LEN];
    char dateOfBirth[MAX_DATE_STR_LEN]; // Store as "YYYY-MM-DD"
    char gender[MAX_GENDER_LEN];
    char contactPhone[MAX_PHONE_LEN];
    char contactEmail[MAX_EMAIL_LEN];
    char address[MAX_ADDRESS_LEN];
    char medicalHistorySummary[MAX_MEDICAL_HISTORY_LEN];
    char registrationDate[MAX_DATETIME_STR_LEN];
    char updatedAt[MAX_DATETIME_STR_LEN];
} Patient;

// Doctors Table Model
typedef struct {
    int doctorID;
    int userID; // Link to Users table
    char firstName[MAX_NAME_LEN];
    char lastName[MAX_NAME_LEN];
    char specialization[MAX_SPECIALIZATION_LEN];
    char contactPhone[MAX_PHONE_LEN];
    char contactEmail[MAX_EMAIL_LEN];
    char licenseNumber[MAX_LICENSE_LEN];
    char createdAt[MAX_DATETIME_STR_LEN];
    char updatedAt[MAX_DATETIME_STR_LEN];
} Doctor;

// HospitalStaff Table Model
typedef struct {
    int staffID;
    int userID; // Link to Users table, NOT NULL
    char firstName[MAX_NAME_LEN];
    char lastName[MAX_NAME_LEN];
    char role[MAX_ROLE_LEN]; // e.g., 'Nurse', 'Receptionist'
    char contactPhone[MAX_PHONE_LEN];
    char contactEmail[MAX_EMAIL_LEN];
    char employmentStartDate[MAX_DATE_STR_LEN];
    char createdAt[MAX_DATETIME_STR_LEN];
    char updatedAt[MAX_DATETIME_STR_LEN];
} HospitalStaff;

// Appointments Table Model
typedef struct {
    int appointmentID;
    int patientID;
    int doctorID;
    char appointmentDateTime[MAX_DATETIME_STR_LEN]; // "YYYY-MM-DD HH:MM:SS+ZZ"
    char scheduledAt[MAX_DATETIME_STR_LEN];
    char status[MAX_STATUS_LEN]; // 'Scheduled', 'Completed', 'Cancelled', 'NoShow'
    char reasonForVisit[MAX_TEXT_LEN];
    char notes[MAX_TEXT_LEN];
    char createdAt[MAX_DATETIME_STR_LEN];
    char updatedAt[MAX_DATETIME_STR_LEN];
} Appointment;

// Bills Table Model
typedef struct {
    int billID;
    int patientID;
    int appointmentID; // Can be NULL if bill is not directly from an appointment
    double totalAmount; // Using double for decimal types from SQL. Consider dedicated decimal type for financial ops.
    double amountPaid;
    char paymentStatus[MAX_STATUS_LEN]; // 'Unpaid', 'Paid', 'PartiallyPaid', 'Waived'
    char billDate[MAX_DATE_STR_LEN];
    char dueDate[MAX_DATE_STR_LEN]; // Can be NULL
    char notes[MAX_TEXT_LEN];
    char createdAt[MAX_DATETIME_STR_LEN];
    char updatedAt[MAX_DATETIME_STR_LEN];
} Bill;

// BillItems Table Model
typedef struct {
    int billItemID;
    int billID;
    char itemDescription[MAX_NAME_LEN]; // Max length of item name
    int quantity;
    double unitPrice;
    double totalPrice; // quantity * unitPrice
    char createdAt[MAX_DATETIME_STR_LEN];
} BillItem;


#endif // MODELS_H
