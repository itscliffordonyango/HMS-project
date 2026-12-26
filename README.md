# PlainsView Hospital Management System

PlainsView HMS is a local desktop hospital-management demonstration project. It combines a Tkinter graphical interface with a small C command-line backend and text-file storage.

The repository contains two C-related areas:

- `backend/`: the desktop application's active C backend. It reads and writes records in `backend/data/`.
- `plainsview/hospital_backend/`: an experimental PostgreSQL backend prototype. Its API server is currently a placeholder and it is not used by the Tkinter application.

## Features

- User login screen
- Doctor management
- Patient management
- Appointment management
- Billing management
- CSV-style text-file persistence
- C command-line operations for the desktop backend

The login credentials are currently hard-coded:

- Username: `admin`
- Password: `admin`

## Requirements

### Desktop application

- Python 3.9 or newer
- A C compiler, such as GCC
- Tkinter
- GNU Make (optional, but recommended)

No Python packages need to be installed. Tkinter is normally included with Python or provided separately by the operating system.

### Linux

Debian/Ubuntu:

```bash
sudo apt update
sudo apt install gcc make python3 python3-tk
```

Fedora:

```bash
sudo dnf install gcc make python3 python3-tkinter
```

Arch Linux:

```bash
sudo pacman -S gcc make python tk
```

### macOS

Install the Xcode command-line tools:

```bash
xcode-select --install
```

Use a Python distribution that includes Tkinter, such as the official Python installation, or install Python and Tk through Homebrew:

```bash
brew install python-tk
```

### Windows

Install:

1. Python 3 from <https://www.python.org/>. Enable the Tkinter option in the installer.
2. GCC and Make through MSYS2 or MinGW-w64.
3. Run project commands in the MSYS2/MinGW shell.

## Installation

Clone the repository and enter the project directory:

```bash
git clone <repository-url>
cd HMS-project
```

Verify Python and the compiler:

```bash
python3 --version
gcc --version
make --version
```

Build the desktop backend:

```bash
cd backend
make
```

This creates `backend/main`.

To rebuild from a clean state:

```bash
make clean
make
```

## Running the Desktop Application

From the repository root:

```bash
python3 frontend/main.py
```

The login window opens. Enter:

```text
Username: admin
Password: admin
```

After login, the dashboard provides access to:

- Doctors
- Patients
- Appointments
- Billing

The application should be started from the repository root or from any directory where `frontend/main.py` is addressable. The data and backend paths are resolved from source-file locations, so the application does not depend on the terminal's current directory.

## Using the Features

### Doctors

Open **Doctors** on the dashboard:

1. **View Doctors** lists records from `backend/data/doctors.txt`.
2. **Add Doctor** requests an integer ID, name, and specialization.
3. **Delete Doctor** removes the record with the supplied ID.

### Patients

Open **Patients** on the dashboard:

1. **View Patients** displays records from `backend/data/patients.txt`.
2. **Add Patient** requests an ID, name, age, gender, and diagnosis.
3. **Delete Patient** removes the matching ID.

### Appointments

Open **Appointments** and enter:

- Appointment ID
- Patient name
- Doctor name
- Date in `YYYY-MM-DD` format

Records are stored in `backend/data/appointments.txt`.

### Billing

Open **Billing** and enter:

- Bill ID
- Patient name
- Amount
- Date in `YYYY-MM-DD` format

Records are stored in `backend/data/bills.txt`.

## Direct C Backend Commands

The C backend can be called directly from `backend/`:

```bash
cd backend

./main list_doctors
./main add_doctor 1001 "Jane Smith" "Cardiology"
./main delete_doctor 1001

./main add_patient 2001 "John Doe" 35 Male "General examination"
```

Command argument format:

```text
./main list_doctors
./main add_doctor <id> <name> <specialization>
./main delete_doctor <id>
./main add_patient <id> <name> <age> <gender> <diagnosis>
```

Arguments containing spaces must be quoted.

## Data Files

The desktop application uses CSV-like text files:

| File | Format |
| --- | --- |
| `backend/data/doctors.txt` | `ID,Name,Specialization,JoiningDate` |
| `backend/data/patients.txt` | `ID,Name,Age,Gender,Diagnosis` |
| `backend/data/appointments.txt` | `ID,Patient,Doctor,YYYY-MM-DD` |
| `backend/data/bills.txt` | `ID,Patient,Amount,YYYY-MM-DD` |

Back up `backend/data/` before making bulk changes or replacing the repository files. Names and diagnosis text should not contain commas because the current parsers do not implement CSV escaping.

## PostgreSQL Prototype

The implementation in `plainsview/hospital_backend/` is separate from the Tkinter application.

### Ubuntu/Debian dependencies

```bash
sudo apt install postgresql libpq-dev pkg-config make gcc
```

Start PostgreSQL and create a development database and role:

```bash
sudo -u postgres psql
```

In the `psql` shell:

```sql
CREATE DATABASE plainsview_test_db;
CREATE ROLE test_user WITH LOGIN PASSWORD 'test_password';
GRANT ALL PRIVILEGES ON DATABASE plainsview_test_db TO test_user;
\q
```

Initialize the schema:

```bash
PGPASSWORD=test_password psql \
  -h localhost \
  -U test_user \
  -d plainsview_test_db \
  -f plainsview/hospital_backend/sql/init_db.sql
```

Build and run the prototype:

```bash
cd plainsview/hospital_backend
make
./plainsview_hospital
```

The prototype currently:

- Connects to PostgreSQL using the hard-coded connection in `src/main.c`.
- Tests registration and login operations.
- Prints placeholder API server messages.
- Does not start a network HTTP server.
- Is not connected to the Tkinter frontend.

## Project Structure

```text
.
├── backend/
│   ├── main.c                 # C command dispatcher
│   ├── doctor.c               # Doctor text-file operations
│   ├── patient.c              # Patient text-file operations
│   ├── appointment.c          # Appointment command operations
│   ├── billing.c              # Billing command operations
│   ├── utils.c                # Date and console helpers
│   ├── Makefile               # Desktop backend build
│   └── data/                  # Runtime text-file database
├── frontend/
│   ├── main.py                # Tkinter entry point
│   ├── backend_interface.py   # Runs the C backend
│   └── windows/               # Login, dashboard, and feature windows
└── plainsview/
    └── hospital_backend/
        ├── Makefile
        ├── sql/init_db.sql
        └── src/               # PostgreSQL prototype
```

## Troubleshooting

### `no display name and no $DISPLAY environment variable`

The Tkinter interface requires a graphical desktop or an X/Wayland session. It cannot run in a plain headless terminal. In an SSH session, use a graphical session or X forwarding.

### `No module named tkinter`

Install the operating-system Tkinter package:

- Debian/Ubuntu: `sudo apt install python3-tk`
- Fedora: `sudo dnf install python3-tkinter`
- Arch: `sudo pacman -S tk`

### `gcc: command not found` or `make: command not found`

Install GCC and Make using the Linux or macOS instructions above.

### `backend/main` is missing

Build it:

```bash
cd backend
make
```

### Doctor or patient changes do not appear

Make sure `backend/main` was rebuilt after C source changes and confirm that the relevant file exists in `backend/data/`. The backend resolves data files relative to `backend/`.

### PostgreSQL connection fails

Confirm that PostgreSQL is running and that the database, role, password, and `init_db.sql` schema match `plainsview/hospital_backend/src/main.c`. The default connection is:

```text
database: plainsview_test_db
role: test_user
password: test_password
host: localhost
```

## Development Notes

- The desktop frontend and text-file backend are the active application.
- The Tkinter login is for demonstration only and is not a secure authentication system.
- Passwords and database credentials are hard-coded and should be replaced before any real deployment.
- C source changes can be verified with:

  ```bash
  cd backend
  make clean
  make
  ./main list_doctors
  ```

- Python syntax can be checked without opening the GUI:

  ```bash
  python3 -m py_compile frontend/*.py frontend/windows/*.py
  ```
