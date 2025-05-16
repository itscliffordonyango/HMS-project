// let's include the necessary headers and c files
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"
#include "doctor.h"
#include "appointment.h"
#include "billing.h"
#include "report.h"
#include "auth.h"
#include "models.h"
#include "utils.h"

// Function declarations
void add_doctor(const char *id, const char *name, const char *spec);
void delete_doctor(const char *id);
void list_doctors();

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: No command provided.\n");
        return 1;
    }

    const char *command = argv[1];

    if (strcmp(command, "add_doctor") == 0 && argc == 5) {
        add_doctor(argv[2], argv[3], argv[4]);
    } 
     else if (strcmp(command, "delete_doctor") == 0 && argc == 3) {
        delete_doctor(argv[2]);
    }
     else if (strcmp(command, "list_doctors") == 0) {
        list_doctors();
    }
     else if (strcmp(command, "add_patient") == 0 && argc == 7) {
      add_patient(argv[2], argv[3], argv[4], argv[5], argv[6]);
    }
     else {
        printf("Error: Invalid command or arguments.\n");
    }

    return 0;
}
