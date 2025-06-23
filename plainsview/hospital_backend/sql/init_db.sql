-- PlainsView Hospital Management System - Initial Database Schema
-- Target Database: PostgreSQL

-- Enable pgcrypto extension for gen_random_uuid() if using UUIDs for IDs,
-- or for cryptographic functions if needed directly in SQL.
-- For now, we'll use SERIAL for auto-incrementing integer IDs.
-- CREATE EXTENSION IF NOT EXISTS "pgcrypto";

BEGIN;

-- Users Table
-- Stores login information for all system users (patients, doctors, staff, admins)
CREATE TABLE Users (
    UserID SERIAL PRIMARY KEY,
    Username VARCHAR(100) UNIQUE NOT NULL,
    PasswordHash VARCHAR(255) NOT NULL, -- Store hashed passwords only
    Role VARCHAR(50) NOT NULL CHECK (Role IN ('patient', 'doctor', 'staff', 'admin')), -- e.g., 'patient', 'doctor', 'admin'
    Email VARCHAR(255) UNIQUE, -- Optional, but good for recovery/notifications
    CreatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP
);

-- Patients Table
CREATE TABLE Patients (
    PatientID SERIAL PRIMARY KEY,
    UserID INT UNIQUE, -- Link to Users table for login capabilities
    FirstName VARCHAR(100) NOT NULL,
    LastName VARCHAR(100) NOT NULL,
    DateOfBirth DATE NOT NULL,
    Gender VARCHAR(20), -- e.g., Male, Female, Other, Prefer not to say
    ContactPhone VARCHAR(20),
    ContactEmail VARCHAR(255), -- Can be different from login email
    Address TEXT,
    MedicalHistorySummary TEXT, -- Brief summary, detailed records might be in a separate system or file store in a real EHR
    RegistrationDate TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (UserID) REFERENCES Users(UserID) ON DELETE SET NULL -- Or ON DELETE CASCADE if patient user must be deleted
);

-- Doctors Table
CREATE TABLE Doctors (
    DoctorID SERIAL PRIMARY KEY,
    UserID INT UNIQUE, -- Link to Users table for login capabilities
    FirstName VARCHAR(100) NOT NULL,
    LastName VARCHAR(100) NOT NULL,
    Specialization VARCHAR(150) NOT NULL,
    ContactPhone VARCHAR(20),
    ContactEmail VARCHAR(255), -- Can be different from login email
    LicenseNumber VARCHAR(100) UNIQUE, -- Optional, but good for verification
    CreatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (UserID) REFERENCES Users(UserID) ON DELETE SET NULL -- Or ON DELETE CASCADE
);

-- HospitalStaff Table (for non-doctor staff like nurses, receptionists, admins)
-- Admins might primarily use their Users entry with 'admin' role.
-- This table is for staff who might not be doctors but need system access with specific roles.
CREATE TABLE HospitalStaff (
    StaffID SERIAL PRIMARY KEY,
    UserID INT UNIQUE NOT NULL, -- All staff must have a user account
    FirstName VARCHAR(100) NOT NULL,
    LastName VARCHAR(100) NOT NULL,
    Role VARCHAR(100) NOT NULL, -- e.g., 'Nurse', 'Receptionist', 'Lab Technician'
    ContactPhone VARCHAR(20),
    ContactEmail VARCHAR(255),
    EmploymentStartDate DATE,
    CreatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (UserID) REFERENCES Users(UserID) ON DELETE CASCADE -- If user is deleted, staff profile is too
);

-- Appointments Table
CREATE TABLE Appointments (
    AppointmentID SERIAL PRIMARY KEY,
    PatientID INT NOT NULL,
    DoctorID INT NOT NULL,
    AppointmentDateTime TIMESTAMP WITH TIME ZONE NOT NULL,
    ScheduledAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP, -- When the appointment was booked
    Status VARCHAR(50) NOT NULL DEFAULT 'Scheduled' CHECK (Status IN ('Scheduled', 'Completed', 'Cancelled', 'NoShow')),
    ReasonForVisit TEXT,
    Notes TEXT, -- Doctor's notes post-appointment, or admin notes
    CreatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (PatientID) REFERENCES Patients(PatientID) ON DELETE CASCADE,
    FOREIGN KEY (DoctorID) REFERENCES Doctors(DoctorID) ON DELETE RESTRICT -- Don't allow deleting a doctor with appointments easily
);

-- Bills Table
CREATE TABLE Bills (
    BillID SERIAL PRIMARY KEY,
    PatientID INT NOT NULL,
    AppointmentID INT UNIQUE, -- A bill is typically for one main appointment, though services can be itemized
    TotalAmount DECIMAL(10, 2) NOT NULL,
    AmountPaid DECIMAL(10, 2) DEFAULT 0.00,
    PaymentStatus VARCHAR(50) NOT NULL DEFAULT 'Unpaid' CHECK (PaymentStatus IN ('Unpaid', 'Paid', 'PartiallyPaid', 'Waived')),
    BillDate DATE NOT NULL DEFAULT CURRENT_DATE,
    DueDate DATE,
    Notes TEXT, -- Any notes related to the bill
    CreatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (PatientID) REFERENCES Patients(PatientID) ON DELETE CASCADE,
    FOREIGN KEY (AppointmentID) REFERENCES Appointments(AppointmentID) ON DELETE SET NULL -- If appointment deleted, keep bill but unlink
);

-- BillItems Table (Optional, for itemized billing)
-- If we need to break down bills into individual services or items.
CREATE TABLE BillItems (
    BillItemID SERIAL PRIMARY KEY,
    BillID INT NOT NULL,
    ItemDescription VARCHAR(255) NOT NULL,
    Quantity INT DEFAULT 1,
    UnitPrice DECIMAL(10, 2) NOT NULL,
    TotalPrice DECIMAL(10, 2) NOT NULL, -- Calculated as Quantity * UnitPrice
    CreatedAt TIMESTAMP WITH TIME ZONE DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (BillID) REFERENCES Bills(BillID) ON DELETE CASCADE
);

-- Function to update 'UpdatedAt' columns automatically
CREATE OR REPLACE FUNCTION trigger_set_timestamp()
RETURNS TRIGGER AS $$
BEGIN
  NEW.UpdatedAt = NOW();
  RETURN NEW;
END;
$$ LANGUAGE plpgsql;

-- Apply the trigger to tables with UpdatedAt column
CREATE TRIGGER set_timestamp_users
BEFORE UPDATE ON Users
FOR EACH ROW
EXECUTE FUNCTION trigger_set_timestamp();

CREATE TRIGGER set_timestamp_patients
BEFORE UPDATE ON Patients
FOR EACH ROW
EXECUTE FUNCTION trigger_set_timestamp();

CREATE TRIGGER set_timestamp_doctors
BEFORE UPDATE ON Doctors
FOR EACH ROW
EXECUTE FUNCTION trigger_set_timestamp();

CREATE TRIGGER set_timestamp_hospitalstaff
BEFORE UPDATE ON HospitalStaff
FOR EACH ROW
EXECUTE FUNCTION trigger_set_timestamp();

CREATE TRIGGER set_timestamp_appointments
BEFORE UPDATE ON Appointments
FOR EACH ROW
EXECUTE FUNCTION trigger_set_timestamp();

CREATE TRIGGER set_timestamp_bills
BEFORE UPDATE ON Bills
FOR EACH ROW
EXECUTE FUNCTION trigger_set_timestamp();

COMMIT;

-- Example Usage (for testing, not part of schema init usually):
/*
-- Create an admin user
INSERT INTO Users (Username, PasswordHash, Role, Email) VALUES ('admin', 'hashed_admin_password', 'admin', 'admin@hospital.local');

-- Create a doctor user and link to Doctors table
INSERT INTO Users (Username, PasswordHash, Role, Email) VALUES ('doc_smith', 'hashed_doc_password', 'doctor', 'dr.smith@hospital.local');
INSERT INTO Doctors (UserID, FirstName, LastName, Specialization, ContactEmail, LicenseNumber)
VALUES ((SELECT UserID FROM Users WHERE Username = 'doc_smith'), 'John', 'Smith', 'Cardiology', 'dr.smith@hospital.local', 'DOC12345');

-- Create a patient user and link to Patients table
INSERT INTO Users (Username, PasswordHash, Role, Email) VALUES ('patient_doe', 'hashed_patient_password', 'patient', 'jane.doe@email.com');
INSERT INTO Patients (UserID, FirstName, LastName, DateOfBirth, Gender, ContactEmail)
VALUES ((SELECT UserID FROM Users WHERE Username = 'patient_doe'), 'Jane', 'Doe', '1990-05-15', 'Female', 'jane.doe@email.com');
*/
