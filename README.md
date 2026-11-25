# Color Vision & Ophthalmic Screening System (SDP-1)

An automated clinical vision assessment and screening system developed in **C++** for **Software Development Project 1 (SDP-1)**. The system is designed to screen and diagnose various types of **Color Vision Deficiencies (CVD)** and evaluate career suitability in color-critical industries (e.g., Aviation, Railway, Maritime, Electrical Engineering).

---

## 📌 Project Overview

Color Vision Deficiency (CVD) affects millions of individuals worldwide. This project aims to provide an accessible, computerized screening and reporting tool for patients and eye care professionals/examiners.

### Types of CVD Covered:
1. **Protanopia**: Red color blindness / deficiency (L-cone defect).
2. **Deuteranopia**: Green color blindness / deficiency (M-cone defect).
3. **Tritanopia**: Blue-yellow color blindness / deficiency (S-cone defect).

---

## 🚀 Current Progress (Phase 1: Portal & Architecture Setup)

The foundation of the system has been established with the core console portal:

- [x] **CLI Menu & Architecture**: Interactive console interface with welcome banner and structured navigation.
- [x] **Input Validation**: Robust error handling to guard against non-numeric and out-of-bounds user inputs.
- [x] **About & Educational Module**: Informative section detailing CVD types and career implications.
- [x] **Module Blueprints**: Structural skeleton initialized for:
  - Patient Registration
  - Patient Login & Vision Testing
  - Doctor / Clinical Examiner Dashboard
- [x] **Automation & Build Script**: One-click compilation and execution script (`run.bat`) using C++17 standards.
- [x] **Version Control Configuration**: `.gitignore` setup to prevent committing binaries and system artifacts.

---

## 📂 Project Structure

```text
sdp_1/
│
├── main.cpp          # Main program entry point, menu navigation, and module controllers
├── run.bat           # Automated compilation and execution script for Windows
├── .gitignore        # Git ignore rules for build artifacts and temporary files
└── README.md         # Project documentation and guide
```

---

## 🛠️ Prerequisites & Setup

- **Language**: C++ (C++17 or higher)
- **Compiler**: GCC / MinGW (`g++`)
- **Operating System**: Windows 10/11

---

## 💻 How to Run

### Method 1: One-Click Execution (Recommended)
Double-click `run.bat` or run it from the command line:
```cmd
run.bat
```

### Method 2: Manual Compilation via Terminal
Open PowerShell or Command Prompt in the project root directory:

1. **Compile the code:**
   ```bash
   g++ -std=c++17 main.cpp -o sdp1.exe
   ```

2. **Run the executable:**
   ```bash
   .\sdp1.exe
   ```

---

## 🗺️ Roadmap & Upcoming Features

- [ ] **Patient Management**: Registration, secure authentication, and profile management.
- [ ] **Interactive Vision Testing Engine**: Digital plate assessments, score computation, and test timers.
- [ ] **Clinical Doctor Portal**: Patient record inspection, manual score verification, and notes.
- [ ] **Career Eligibility Advisor**: Automated assessment for aviation, railway, and specialized jobs based on diagnostic results.
- [ ] **Data Persistence**: File-based or local database storage for patient history and test logs.
