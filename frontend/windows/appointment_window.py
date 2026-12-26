# windows/appointment_window.py
import tkinter as tk
from tkinter import messagebox, simpledialog
from pathlib import Path

APPOINTMENT_FILE = str(Path(__file__).resolve().parents[2] / "backend" / "data" / "appointments.txt")

class AppointmentWindow:
    def __init__(self, root):
        self.root = root
        self.frame = tk.Frame(root)
        self.frame.pack(pady=30)

        tk.Label(self.frame, text="Appointment Management", font=("Helvetica", 18, "bold")).pack(pady=10)

        tk.Button(self.frame, text="View Appointments", width=25, command=self.view_appointments).pack(pady=5)
        tk.Button(self.frame, text="Add Appointment", width=25, command=self.add_appointment).pack(pady=5)
        tk.Button(self.frame, text="Delete Appointment", width=25, command=self.delete_appointment).pack(pady=5)
        tk.Button(self.frame, text="Back to Dashboard", width=25, command=self.back_to_dashboard).pack(pady=20)

        self.text_area = tk.Text(self.frame, width=70, height=15)
        self.text_area.pack()

    def view_appointments(self):
        self.text_area.delete("1.0", tk.END)
        try:
            with open(APPOINTMENT_FILE, "r") as file:
                lines = file.readlines()
                if not lines:
                    self.text_area.insert(tk.END, "No appointments found.\n")
                else:
                    for line in lines:
                        id, patient, doctor, date = line.strip().split(",")
                        self.text_area.insert(tk.END, f"ID: {id}\nPatient: {patient}\nDoctor: {doctor}\nDate: {date}\n\n")
        except FileNotFoundError:
            self.text_area.insert(tk.END, "appointments.txt not found.\n")

    def add_appointment(self):
        appt_id = simpledialog.askstring("Input", "Appointment ID:")
        patient = simpledialog.askstring("Input", "Patient Name:")
        doctor = simpledialog.askstring("Input", "Doctor Name:")
        date = simpledialog.askstring("Input", "Date (YYYY-MM-DD):")

        if appt_id and patient and doctor and date:
            with open(APPOINTMENT_FILE, "a") as file:
                file.write(f"{appt_id},{patient},{doctor},{date}\n")
            messagebox.showinfo("Success", "Appointment added.")
            self.view_appointments()
        else:
            messagebox.showerror("Error", "All fields are required.")

    def delete_appointment(self):
        appt_id = simpledialog.askstring("Delete", "Enter Appointment ID to delete:")
        if not appt_id:
            return

        found = False
        try:
            with open(APPOINTMENT_FILE, "r") as file:
                lines = file.readlines()
            with open(APPOINTMENT_FILE, "w") as file:
                for line in lines:
                    if not line.startswith(f"{appt_id},"):
                        file.write(line)
                    else:
                        found = True
            if found:
                messagebox.showinfo("Deleted", "Appointment deleted.")
                self.view_appointments()
            else:
                messagebox.showerror("Not Found", "Appointment ID not found.")
        except FileNotFoundError:
            messagebox.showerror("Error", "appointments.txt file not found.")

    def back_to_dashboard(self):
        self.frame.destroy()
        from windows.dashboard import DashboardWindow
        DashboardWindow(self.root)
