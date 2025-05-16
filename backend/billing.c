#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "billing.h"
#include "utils.h"
#include "models.h"

// Function to add a new billing record
void addBilling() {
    Billing b;
    FILE *fp = fopen("data/billing.txt", "a");  // Open the file in append mode

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Collect billing data
    printf("Enter billing ID: ");
    scanf("%d", &b.id);
    clearInputBuffer();

    printf("Enter patient ID: ");
    scanf("%d", &b.patientId);
    clearInputBuffer();

    printf("Enter amount: ");
    scanf("%f", &b.amount);
    clearInputBuffer();

    // Get the current date for the billing record
    getCurrentDate(b.date);

    // Write the billing data to the file
    fprintf(fp, "%d,%d,%.2f,%s\n", b.id, b.patientId, b.amount, b.date);

    fclose(fp);
    printf("Billing record added successfully.\n");

    pauseScreen();  // Pause the screen for review
}

// Function to view all billing records
void viewBilling() {
    Billing b;
    FILE *fp = fopen("data/billing.txt", "r");  // Open the file in read mode

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n--- Billing Records ---\n");

    // Read and display all billing records from the file
    while (fscanf(fp, "%d,%d,%f,%19s\n", 
            &b.id, &b.patientId, &b.amount, b.date) == 4) {
        printf("Billing ID: %d\nPatient ID: %d\nAmount: %.2f\nDate: %s\n\n",
            b.id, b.patientId, b.amount, b.date);
    }

    fclose(fp);
    pauseScreen();  // Allow user to pause before returning to the menu
}

// Function to delete a billing record by ID
void deleteBilling(int id) {
    Billing b;
    FILE *fp = fopen("data/billing.txt", "r");
    FILE *temp = fopen("data/temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    int found = 0;
    while (fscanf(fp, "%d,%d,%f,%19s\n", 
            &b.id, &b.patientId, &b.amount, b.date) == 4) {

        if (b.id == id) {
            found = 1;  // Skip this billing record
            continue;
        }

        // Write the remaining billing records to the temporary file
        fprintf(temp, "%d,%d,%.2f,%s\n", b.id, b.patientId, b.amount, b.date);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("data/billing.txt");
        rename("data/temp.txt", "data/billing.txt");
        printf("Billing record deleted successfully.\n");
    } else {
        printf("Billing record with ID %d not found.\n", id);
        remove("data/temp.txt");  // Cleanup temporary file if record was not found
    }

    pauseScreen();  // Pause before returning to the menu
}

// Billing menu to manage billing-related actions
void billingMenu() {
    int choice;
    do {
        printf("\n--- Billing Management ---\n");
        printf("1. Add Billing\n");
        printf("2. View Billing\n");
        printf("3. Delete Billing\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch(choice) {
            case 1: addBilling(); break;
            case 2: viewBilling(); break;
            case 3: {
                int id;
                printf("Enter billing ID to delete: ");
                scanf("%d", &id);
                clearInputBuffer();
                deleteBilling(id);
                break;
            }
            case 0: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    pauseScreen();  // Pause before returning to main menu
}
