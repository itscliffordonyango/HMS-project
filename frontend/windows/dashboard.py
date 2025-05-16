# windows/dashboard.py
import tkinter as tk

class DashboardWindow:
    def __init__(self, root):
        self.root = root
        self.frame = tk.Frame(root)
        self.frame.pack(pady=50)

        tk.Label(self.frame, text="Welcome to PlainsView Dashboard", font=("Helvetica", 16, "bold")).pack(pady=20)

        tk.Button(self.frame, text="Doctors", width=20, command=self.open_doctors).pack(pady=5)
        tk.Button(self.frame, text="Patients", width=20, command=self.open_patients).pack(pady=5)
        tk.Button(self.frame, text="Appointments", width=20, command=self.open_appointments).pack(pady=5)
        tk.Button(self.frame, text="Billing", width=20, command=self.open_billing).pack(pady=5)
        tk.Button(self.frame, text="Logout", width=20, command=self.logout).pack(pady=20)

    def open_doctors(self):
        self.frame.destroy()
        from windows.doctor_window import DoctorWindow
        DoctorWindow(self.root)

    def open_patients(self):
        self.frame.destroy()
        from windows.patient_window import PatientWindow
        PatientWindow(self.root)

    def open_appointments(self):
        self.frame.destroy()
        from windows.appointment_window import AppointmentWindow
        AppointmentWindow(self.root)

    def open_billing(self):
        self.frame.destroy()
        from windows.billing_window import BillingWindow
        BillingWindow(self.root)

    def logout(self):
        self.frame.destroy()
        from windows.login_window import LoginWindow
        LoginWindow(self.root)
