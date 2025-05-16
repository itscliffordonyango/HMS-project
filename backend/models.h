#ifndef MODELS_H
#define MODELS_H

typedef struct {
    int id;
    char name[100];
    int age;
    char gender[10];
    char disease[100];
    char admissionDate[20];
} Patient;

typedef struct {
    int id;
    char name[100];
    char specialization[50];
    char joiningDate[20];
} Doctor;

typedef struct {
    int id;
    int doctorId;
    int patientId;
    char date[20];
} Appointment;

typedef struct {
    int id;
    int patientId;
    float amount;
    char date[20];
} Billing;

#endif
