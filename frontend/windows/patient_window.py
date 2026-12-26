import tkinter as tk
from tkinter import messagebox, simpledialog
import os
from pathlib import Path
from backend_interface import call_backend

PATIENT_FILE = str(Path(__file__).resolve().parents[2] / "backend" / "data" / "patients.txt")

class PatientWindow:
    def __init__(self, root):
        self.root = root
        self.frame = tk.Frame(root)
        self.frame.pack(pady=30)

        tk.Label(self.frame, text="Patient Management", font=("Helvetica", 18, "bold")).pack(pady=10)

        tk.Button(self.frame, text="View Patients", width=25, command=self.view_patients).pack(pady=5)
        tk.Button(self.frame, text="Add Patient", width=25, command=self.add_patient).pack(pady=5)
        tk.Button(self.frame, text="Delete Patient", width=25, command=self.delete_patient).pack(pady=5)
        tk.Button(self.frame, text="Back to Dashboard", width=25, command=self.back_to_dashboard).pack(pady=20)

        self.text_area = tk.Text(self.frame, width=80, height=15)
        self.text_area.pack()

    def view_patients(self):
        self.text_area.delete("1.0", tk.END)
        try:
            with open(PATIENT_FILE, "r") as file:
                patients = file.readlines()
                if not patients:
                    self.text_area.insert(tk.END, "No patient records found.\n")
                else:
                    for pat in patients:
                        fields = pat.strip().split(",")
                        if len(fields) == 5:
                            self.text_area.insert(
                                tk.END,
                                f"ID: {fields[0]}\nName: {fields[1]}\nAge: {fields[2]}\nGender: {fields[3]}\nDiagnosis: {fields[4]}\n\n"
                            )
                        else:
                            self.text_area.insert(tk.END, "Corrupted data line.\n")
        except FileNotFoundError:
            self.text_area.insert(tk.END, "patients.txt file not found.\n")

    def add_patient(self):
        pid = simpledialog.askstring("Input", "Enter Patient ID:")
        if not pid or not pid.isdigit():
            messagebox.showerror("Error", "Patient ID must be a number.")
            return

        name = simpledialog.askstring("Input", "Enter Name:")
        age = simpledialog.askstring("Input", "Enter Age:")
        if not age or not age.isdigit():
            messagebox.showerror("Error", "Age must be a number.")
            return

        gender = simpledialog.askstring("Input", "Enter Gender (Male/Female):")
        diagnosis = simpledialog.askstring("Input", "Enter Diagnosis:")

        if not all([pid, name, age, gender, diagnosis]):
            messagebox.showerror("Error", "All fields are required.")
            return

        # Check for duplicate ID
        if os.path.exists(PATIENT_FILE):
            with open(PATIENT_FILE, "r") as file:
                for line in file:
                    if line.startswith(f"{pid},"):
                        messagebox.showerror("Duplicate", "Patient ID already exists.")
                        return

        result = call_backend("add_patient", pid, name, age, gender, diagnosis)
        messagebox.showinfo("Backend Response", result)
        self.view_patients()

    def delete_patient(self):
        del_id = simpledialog.askstring("Delete Patient", "Enter Patient ID to delete:")
        if not del_id:
            return

        found = False
        try:
            with open(PATIENT_FILE, "r") as file:
                lines = file.readlines()
            with open(PATIENT_FILE, "w") as file:
                for line in lines:
                    if not line.startswith(f"{del_id},"):
                        file.write(line)
                    else:
                        found = True
            if found:
                messagebox.showinfo("Deleted", f"Patient with ID {del_id} deleted.")
                self.view_patients()
            else:
                messagebox.showerror("Not Found", "Patient ID not found.")
        except FileNotFoundError:
            messagebox.showerror("Error", "patients.txt file not found.")

    def back_to_dashboard(self):
        self.frame.destroy()
        from windows.dashboard import DashboardWindow
        DashboardWindow(self.root)
