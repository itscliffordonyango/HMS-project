#ifndef PATIENT_H
#define PATIENT_H

// Data structure definition 
// typedef struct {
//     int id;
//     char name[100];
//     int age;
//     char gender[10];
//     char disease[100];
//     char admissionDate[20];
// } Patient;
// the above is defined in the centrall file models.h

// Function declarations
void add_patient(const char *id, const char *name, const char *age, const char *gender, const char *diagnosis);
void viewPatients();
void deletePatient(int id);
void patientMenu();

#endif
