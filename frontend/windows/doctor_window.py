import tkinter as tk
from tkinter import messagebox, simpledialog
import os
import datetime
from backend_interface import call_backend  # Import backend interface

class DoctorWindow:
    def __init__(self, root):
        self.root = root
        self.frame = tk.Frame(root)
        self.frame.pack(pady=30)

        tk.Label(self.frame, text="Doctor Management", font=("Helvetica", 18, "bold")).pack(pady=10)

        tk.Button(self.frame, text="View Doctors", width=25, command=self.view_doctors).pack(pady=5)
        tk.Button(self.frame, text="Add Doctor", width=25, command=self.add_doctor).pack(pady=5)
        tk.Button(self.frame, text="Delete Doctor", width=25, command=self.delete_doctor).pack(pady=5)
        tk.Button(self.frame, text="Back to Dashboard", width=25, command=self.back_to_dashboard).pack(pady=20)

        self.text_area = tk.Text(self.frame, width=70, height=15)
        self.text_area.pack()

    def view_doctors(self):
        self.text_area.delete("1.0", tk.END)
        response = call_backend("list_doctors")
        if response:
            self.text_area.insert(tk.END, response)
        else:
            self.text_area.insert(tk.END, "Error fetching doctor data.")

    def add_doctor(self):
        id = simpledialog.askstring("Input", "Enter Doctor ID:")
        if not id or not id.isdigit():
            messagebox.showerror("Error", "Doctor ID must be a number.")
            return

        name = simpledialog.askstring("Input", "Enter Name:")
        spec = simpledialog.askstring("Input", "Enter Specialization:")

        if id and name and spec:
            # Call the backend to add doctor
            response = call_backend("add_doctor", id, name, spec)
            if "Error" in response:
                messagebox.showerror("Error", response)
            else:
                messagebox.showinfo("Success", "Doctor added successfully.")
                self.view_doctors()
        else:
            messagebox.showerror("Error", "All fields are required.")

    def delete_doctor(self):
        del_id = simpledialog.askstring("Delete Doctor", "Enter Doctor ID to delete:")
        if not del_id:
            return

        # Call the backend to delete doctor
        response = call_backend("delete_doctor", del_id)
        if "Error" in response:
            messagebox.showerror("Error", response)
        else:
            messagebox.showinfo("Deleted", f"Doctor with ID {del_id} deleted.")
            self.view_doctors()

    def back_to_dashboard(self):
        self.frame.destroy()
        from windows.dashboard import DashboardWindow
        DashboardWindow(self.root)
