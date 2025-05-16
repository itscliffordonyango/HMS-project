import tkinter as tk
from tkinter import messagebox
from windows.dashboard import DashboardWindow  # Assuming this exists

class LoginWindow:
    def __init__(self, root):
        self.root = root
        self.frame = tk.Frame(root)
        self.frame.pack(pady=50)

        tk.Label(self.frame, text="PlainsView HMS Login", font=("Helvetica", 18, "bold")).pack(pady=20)

        tk.Label(self.frame, text="Username").pack()
        self.username_entry = tk.Entry(self.frame)
        self.username_entry.pack()

        tk.Label(self.frame, text="Password").pack()
        self.password_entry = tk.Entry(self.frame, show="*")
        self.password_entry.pack()

        tk.Button(self.frame, text="Login", command=self.login).pack(pady=10)

    def login(self):
        user = self.username_entry.get()
        pwd = self.password_entry.get()

        if user == "admin" and pwd == "admin":
            messagebox.showinfo("Login", "Login successful!")

            self.frame.destroy()  # Remove login UI
            DashboardWindow(self.root)  # Launch dashboard

        else:
            messagebox.showerror("Login Failed", "Invalid credentials.")
