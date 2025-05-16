# main.py
import tkinter as tk
from windows.login_window import LoginWindow

if __name__ == "__main__":
    root = tk.Tk()
    root.title("PlainsView HMS")
    root.geometry("400x400")
    
    app = LoginWindow(root)
    
    root.mainloop()
