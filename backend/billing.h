#ifndef BILLING_H
#define BILLING_H

// typedef struct {
//     int id;
//     int patientId;
//     float amount;
//     char status[20];   // e.g., "Paid", "Unpaid", "Pending"
//     char date[20];     // Billing date
// } Bill;

void addBill();
void viewBills();
void deleteBill(int id);
void billingMenu();

#endif
