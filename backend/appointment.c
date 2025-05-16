#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "appointment.h"
#include "utils.h"
#include "models.h"

// Function to add a new appointment
void addAppointment() {
    Appointment a;
    FILE *fp = fopen("data/appointments.txt", "a");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Collect appointment data
    printf("Enter appointment ID: ");
    scanf("%d", &a.id);
    clearInputBuffer();

    printf("Enter patient ID: ");
    scanf("%d", &a.patientId);
    clearInputBuffer();

    printf("Enter doctor ID: ");
    scanf("%d", &a.doctorId);
    clearInputBuffer();

    printf("Enter appointment date (YYYY-MM-DD): ");
    fgets(a.date, sizeof(a.date), stdin);
    a.date[strcspn(a.date, "\n")] = 0;  // Remove newline character

    // Write appointment data to file
    fprintf(fp, "%d,%d,%d,%s\n", a.id, a.patientId, a.doctorId, a.date);
    
    fclose(fp);
    printf("Appointment added successfully.\n");

    pauseScreen();  // Pause for review
}

// Function to view all appointments
void viewAppointments() {
    Appointment a;
    FILE *fp = fopen("data/appointments.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n--- Appointment List ---\n");

    // Read and display all appointments from the file
    while (fscanf(fp, "%d,%d,%d,%19s\n", 
            &a.id, &a.patientId, &a.doctorId, a.date) == 4) {
        printf("ID: %d\nPatient ID: %d\nDoctor ID: %d\nDate: %s\n\n",
            a.id, a.patientId, a.doctorId, a.date);
    }

    fclose(fp);
    pauseScreen();  // Allow user to pause before returning to the menu
}

// Function to delete an appointment by ID
void deleteAppointment(int id) {
    Appointment a;
    FILE *fp = fopen("data/appointments.txt", "r");
    FILE *temp = fopen("data/temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    int found = 0;
    while (fscanf(fp, "%d,%d,%d,%19s\n", 
            &a.id, &a.patientId, &a.doctorId, a.date) == 4) {
        
        if (a.id == id) {
            found = 1;  // Skip this appointment
            continue;
        }
        
        // Write the remaining appointments to the temporary file
        fprintf(temp, "%d,%d,%d,%s\n", a.id, a.patientId, a.doctorId, a.date);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("data/appointments.txt");
        rename("data/temp.txt", "data/appointments.txt");
        printf("Appointment deleted successfully.\n");
    } else {
        printf("Appointment with ID %d not found.\n", id);
        remove("data/temp.txt");  // Cleanup temporary file if appointment was not found
    }

    pauseScreen();  // Pause the screen
}

// Appointment menu to manage appointments
void appointmentMenu() {
    int choice;
    do {
        printf("\n--- Appointment Management ---\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Delete Appointment\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch(choice) {
            case 1: addAppointment(); break;
            case 2: viewAppointments(); break;
            case 3: {
                int id;
                printf("Enter appointment ID to delete: ");
                scanf("%d", &id);
                clearInputBuffer();
                deleteAppointment(id);
                break;
            }
            case 0: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    pauseScreen();  // Allow user to pause before returning to main menu
}
