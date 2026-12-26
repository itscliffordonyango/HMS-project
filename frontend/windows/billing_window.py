# windows/billing_window.py
import tkinter as tk
from tkinter import messagebox, simpledialog
from pathlib import Path

BILL_FILE = str(Path(__file__).resolve().parents[2] / "backend" / "data" / "bills.txt")

class BillingWindow:
    def __init__(self, root):
        self.root = root
        self.frame = tk.Frame(root)
        self.frame.pack(pady=30)

        tk.Label(self.frame, text="Billing Management", font=("Helvetica", 18, "bold")).pack(pady=10)

        tk.Button(self.frame, text="View Bills", width=25, command=self.view_bills).pack(pady=5)
        tk.Button(self.frame, text="Add Bill", width=25, command=self.add_bill).pack(pady=5)
        tk.Button(self.frame, text="Delete Bill", width=25, command=self.delete_bill).pack(pady=5)
        tk.Button(self.frame, text="Back to Dashboard", width=25, command=self.back_to_dashboard).pack(pady=20)

        self.text_area = tk.Text(self.frame, width=70, height=15)
        self.text_area.pack()

    def view_bills(self):
        self.text_area.delete("1.0", tk.END)
        try:
            with open(BILL_FILE, "r") as file:
                lines = file.readlines()
                if not lines:
                    self.text_area.insert(tk.END, "No billing records found.\n")
                else:
                    for line in lines:
                        bill_id, patient, amount, date = line.strip().split(",")
                        self.text_area.insert(tk.END, f"Bill ID: {bill_id}\nPatient: {patient}\nAmount: {amount}\nDate: {date}\n\n")
        except FileNotFoundError:
            self.text_area.insert(tk.END, "bills.txt not found.\n")

    def add_bill(self):
        bill_id = simpledialog.askstring("Input", "Bill ID:")
        patient = simpledialog.askstring("Input", "Patient Name:")
        amount = simpledialog.askstring("Input", "Amount:")
        date = simpledialog.askstring("Input", "Date (YYYY-MM-DD):")

        if bill_id and patient and amount and date:
            with open(BILL_FILE, "a") as file:
                file.write(f"{bill_id},{patient},{amount},{date}\n")
            messagebox.showinfo("Success", "Bill added successfully.")
            self.view_bills()
        else:
            messagebox.showerror("Error", "All fields are required.")

    def delete_bill(self):
        bill_id = simpledialog.askstring("Delete", "Enter Bill ID to delete:")
        if not bill_id:
            return

        found = False
        try:
            with open(BILL_FILE, "r") as file:
                lines = file.readlines()
            with open(BILL_FILE, "w") as file:
                for line in lines:
                    if not line.startswith(f"{bill_id},"):
                        file.write(line)
                    else:
                        found = True
            if found:
                messagebox.showinfo("Deleted", "Bill deleted.")
                self.view_bills()
            else:
                messagebox.showerror("Not Found", "Bill ID not found.")
        except FileNotFoundError:
            messagebox.showerror("Error", "bills.txt file not found.")

    def back_to_dashboard(self):
        self.frame.destroy()
        from windows.dashboard import DashboardWindow
        DashboardWindow(self.root)
