#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"
#include "utils.h"
#include "models.h"

// Function to add a new patient
void addPatient() {
    Patient p;
    FILE *fp = fopen("data/patients.txt", "a");  // Open the file in append mode

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Collect patient data
    printf("Enter patient ID: ");
    scanf("%d", &p.id);
    clearInputBuffer(); // Clear any extra characters in the buffer

    printf("Enter name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0;  // Remove the newline character if it exists

    printf("Enter age: ");
    scanf("%d", &p.age);
    clearInputBuffer();  // Clear the buffer

    printf("Enter gender: ");
    fgets(p.gender, sizeof(p.gender), stdin);
    p.gender[strcspn(p.gender, "\n")] = 0;  // Remove newline character

    printf("Enter disease: ");
    fgets(p.disease, sizeof(p.disease), stdin);
    p.disease[strcspn(p.disease, "\n")] = 0;  // Remove newline character

    // Get the current date for admission
    // strcpy(p.admissionDate, getCurrentDate()); this function is not defined in the provided code
    getCurrentDate(p.admissionDate);

    // Write the patient data to file
    fprintf(fp, "%d,%s,%d,%s,%s,%s\n", p.id, p.name, p.age, p.gender, p.disease, p.admissionDate);
    
    fclose(fp);
    printf("Patient added successfully.\n");

    pauseScreen();  // Pause to let user see the result
}

// Function to view all patients
void viewPatients() {
    Patient p;
    FILE *fp = fopen("data/patients.txt", "r");  // Open the file in read mode

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n--- Patient List ---\n");

    // Read and display all patients from the file
    while (fscanf(fp, "%d,%99[^,],%d,%9[^,],%99[^,],%19s\n", 
            &p.id, p.name, &p.age, p.gender, p.disease, p.admissionDate) == 6) {
        printf("ID: %d\nName: %s\nAge: %d\nGender: %s\nDisease: %s\nAdmission Date: %s\n\n",
            p.id, p.name, p.age, p.gender, p.disease, p.admissionDate);
    }

    fclose(fp);
    pauseScreen();  // Allow the user to read before returning to the menu
}

// Function to delete a patient by ID
void deletePatient(int id) {
    Patient p;
    FILE *fp = fopen("data/patients.txt", "r");  // Open the file in read mode
    FILE *temp = fopen("data/temp.txt", "w");  // Temporary file to store data
#include <stdio.h>
#include <string.h>
#include "patient.h"

/*void add_patient(const char *id, const char *name, const char *age, const char *gender, const char *diagnosis) {
    FILE *fp = fopen("data/patients.txt", "a");
    if (fp == NULL) {
        printf("Error opening patients file.\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%s,%s\n", id, name, age, gender, diagnosis);
    fclose(fp);

    printf("Patient added successfully.\n");
} */

void add_patient(const char *id, const char *name, const char *age, const char *gender, const char *diagnosis) {
    FILE *fp = fopen("data/patients.txt", "a");
    if (fp == NULL) {
        printf("Error opening patients file.\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%s,%s\n", id, name, age, gender, diagnosis);
    fclose(fp);

    printf("Patient added successfully.\n");
}


    if (fp == NULL || temp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    int found = 0;
    // Read from the patients file and write to the temporary file except the patient to be deleted
    while (fscanf(fp, "%d,%99[^,],%d,%9[^,],%99[^,],%19s\n", 
            &p.id, p.name, &p.age, p.gender, p.disease, p.admissionDate) == 6) {
        
        if (p.id == id) {
            found = 1;  // Skip the patient to delete
            continue;
        }
        
        // Write the rest of the patients to the temporary file
        fprintf(temp, "%d,%s,%d,%s,%s,%s\n", p.id, p.name, p.age, p.gender, p.disease, p.admissionDate);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        // Replace the original file with the temporary file
        remove("data/patients.txt");
        rename("data/temp.txt", "data/patients.txt");
        printf("Patient deleted successfully.\n");
    } else {
        printf("Patient with ID %d not found.\n", id);
        remove("data/temp.txt");  // Cleanup temporary file if patient was not found
    }

    pauseScreen();  // Let the user pause before returning to the menu
}

// Patient menu to manage patient-related actions
void patientMenu() {
    int choice;
    do {
        printf("\n--- Patient Management ---\n");
        printf("1. Add Patient\n");
        printf("2. View Patients\n");
        printf("3. Delete Patient\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();  // Clear the buffer after taking input

        switch(choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: {
                int id;
                printf("Enter patient ID to delete: ");
                scanf("%d", &id);
                clearInputBuffer();  // Clear the buffer before next action
                deletePatient(id);
                break;
            }
            case 0: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    
    pauseScreen();  // Allow user to pause before returning to main menu
}
