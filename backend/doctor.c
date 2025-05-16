// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include "doctor.h"
// #include "utils.h"
// #include "models.h"

// // Function to add a new doctor
// void addDoctor() {
//     Doctor d;
//     FILE *fp = fopen("data/doctors.txt", "a");  // Open the file in append mode

//     if (fp == NULL) {
//         printf("Error opening file.\n");
//         return;
//     }

//     // Collect doctor data
//     printf("Enter doctor ID: ");
//     scanf("%d", &d.id);
//     clearInputBuffer();

//     printf("Enter name: ");
//     fgets(d.name, sizeof(d.name), stdin);
//     d.name[strcspn(d.name, "\n")] = 0;  // Remove newline character

//     printf("Enter specialization: ");
//     fgets(d.specialization, sizeof(d.specialization), stdin);
//     d.specialization[strcspn(d.specialization, "\n")] = 0;

//     // Get the current date for joining date
//     getCurrentDate(d.joiningDate);

//     // Write the doctor data to file
//     fprintf(fp, "%d,%s,%s,%s\n", d.id, d.name, d.specialization, d.joiningDate);
    
//     fclose(fp);
//     printf("Doctor added successfully.\n");

//     pauseScreen();  // Pause the screen for review
// }

// // Function to view all doctors
// void viewDoctors() {
//     Doctor d;
//     FILE *fp = fopen("data/doctors.txt", "r");  // Open the file in read mode

//     if (fp == NULL) {
//         printf("Error opening file.\n");
//         return;
//     }

//     printf("\n--- Doctor List ---\n");

//     // Read and display all doctors from the file
//     while (fscanf(fp, "%d,%99[^,],%99[^,],%19s\n", 
//             &d.id, d.name, d.specialization, d.joiningDate) == 4) {
//         printf("ID: %d\nName: %s\nSpecialization: %s\nJoining Date: %s\n\n",
//             d.id, d.name, d.specialization, d.joiningDate);
//     }

//     fclose(fp);
//     pauseScreen();  // Allow user to read before returning to the menu
// }

// // Function to delete a doctor by ID
// void deleteDoctor(int id) {
//     Doctor d;
//     FILE *fp = fopen("data/doctors.txt", "r");  // Open the file in read mode
//     FILE *temp = fopen("data/temp.txt", "w");  // Temporary file to store data

//     if (fp == NULL || temp == NULL) {
//         printf("Error opening file.\n");
//         return;
//     }

//     int found = 0;
//     // Read from the doctors file and write to the temporary file except the doctor to be deleted
//     while (fscanf(fp, "%d,%99[^,],%99[^,],%19s\n", 
//             &d.id, d.name, d.specialization, d.joiningDate) == 4) {
        
//         if (d.id == id) {
//             found = 1;  // Skip the doctor to delete
//             continue;
//         }
        
//         // Write the rest of the doctors to the temporary file
//         fprintf(temp, "%d,%s,%s,%s\n", d.id, d.name, d.specialization, d.joiningDate);
//     }

//     fclose(fp);
//     fclose(temp);

//     if (found) {
//         // Replace the original file with the temporary file
//         remove("data/doctors.txt");
//         rename("data/temp.txt", "data/doctors.txt");
//         printf("Doctor deleted successfully.\n");
//     } else {
//         printf("Doctor with ID %d not found.\n", id);
//         remove("data/temp.txt");  // Cleanup temporary file if doctor was not found
//     }

//     pauseScreen();  // Let the user pause before returning to the menu
// }

// // Doctor menu to manage doctor-related actions
// void doctorMenu() {
//     int choice;
//     do {
//         printf("\n--- Doctor Management ---\n");
//         printf("1. Add Doctor\n");
//         printf("2. View Doctors\n");
//         printf("3. Delete Doctor\n");
//         printf("0. Back to Main Menu\n");
//         printf("Enter your choice: ");
//         scanf("%d", &choice);
//         clearInputBuffer();  // Clear the buffer after taking input

//         switch(choice) {
//             case 1: addDoctor(); break;
//             case 2: viewDoctors(); break;
//             case 3: {
//                 int id;
//                 printf("Enter doctor ID to delete: ");
//                 scanf("%d", &id);
//                 clearInputBuffer();  // Clear the buffer before next action
//                 deleteDoctor(id);
//                 break;
//             }
//             case 0: printf("Returning to main menu...\n"); break;
//             default: printf("Invalid choice. Try again.\n");
//         }
//     } while (choice != 0);
    
//     pauseScreen();  // Allow user to pause before returning to main menu
// }

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "doctor.h"
#include "utils.h"
#include "models.h"

// Function to add a new doctor
void add_doctor(const char *id, const char *name, const char *spec) {
    Doctor d;
    FILE *fp = fopen("data/doctors.txt", "a");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Parse the arguments into Doctor structure
    d.id = atoi(id);
    strncpy(d.name, name, sizeof(d.name));
    strncpy(d.specialization, spec, sizeof(d.specialization));

    // Get the current date for joining date
    getCurrentDate(d.joiningDate);

    // Write the doctor data to file
    fprintf(fp, "%d,%s,%s,%s\n", d.id, d.name, d.specialization, d.joiningDate);

    fclose(fp);
    printf("Doctor added successfully.\n");
}

// Function to view all doctors
void list_doctors() {
    Doctor d;
    FILE *fp = fopen("data/doctors.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n--- Doctor List ---\n");

    while (fscanf(fp, "%d,%99[^,],%99[^,],%19s\n", 
            &d.id, d.name, d.specialization, d.joiningDate) == 4) {
        printf("ID: %d\nName: %s\nSpecialization: %s\nJoining Date: %s\n\n",
            d.id, d.name, d.specialization, d.joiningDate);
    }

    fclose(fp);
}

// Function to delete a doctor by ID
void delete_doctor(const char *id) {
    Doctor d;
    FILE *fp = fopen("data/doctors.txt", "r");
    FILE *temp = fopen("data/temp.txt", "w");

    if (fp == NULL || temp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    int found = 0;
    while (fscanf(fp, "%d,%99[^,],%99[^,],%19s\n", 
            &d.id, d.name, d.specialization, d.joiningDate) == 4) {
        
        if (d.id == atoi(id)) {
            found = 1;
            continue;
        }

        fprintf(temp, "%d,%s,%s,%s\n", d.id, d.name, d.specialization, d.joiningDate);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("data/doctors.txt");
        rename("data/temp.txt", "data/doctors.txt");
        printf("Doctor deleted successfully.\n");
    } else {
        printf("Doctor with ID %s not found.\n", id);
        remove("data/temp.txt");
    }
}
