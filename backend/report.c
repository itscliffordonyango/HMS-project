#include <stdio.h>
#include "report.h"
#include "models.h"
#include "utils.h"

// Function to generate a report
void generateReport() {
    printf("\nGenerating report...\n");

    // Placeholder for actual report generation logic (this could involve aggregating data)
    printf("Report generated successfully.\n");

    pauseScreen();  // Pause before returning to the menu
}

// Report menu to manage report-related actions
void reportMenu() {
    int choice;
    do {
        printf("\n--- Report Management ---\n");
        printf("1. Generate Report\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch(choice) {
            case 1: generateReport(); break;
            case 0: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    pauseScreen();  // Pause before returning to the main menu
}
