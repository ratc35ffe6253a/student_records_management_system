# Student Records Management System

A robust, lightweight Command Line Interface (CLI) application built in C that manages student academic records using custom file-based persistent storage. This project demonstrates core low-level programming concepts, structured data architecture, and efficient data serialization.

---

## 🚀 Key Features

* **Persistent Storage:** Custom file-handling mechanisms to save, read, update, and delete (CRUD) data directly onto a local storage file.
* **Modular Architecture:** Clean separation of concerns with isolated business logic (`student_functions.c`) and control flow (`main.c`).
* **Input Validation:** Prevents data corruption by validating student IDs, grade ranges, and formatting anomalies before writing to disk.
* **Search & Filter:** Optimized parsing algorithms to quickly retrieve records by ID or name metrics.

---

## 🛠️ Tech Stack & Concepts Demonstrated

* **Language:** C (C99 Standard)
* **Storage:** Local Flat-File System (`.dat` / `.txt`)
* **Concepts:** Custom structures (`struct`), pointer manipulation, dynamic memory allocation, file I/O operations (`fopen`, `fwrite`, `fread`), and header guard implementation.

---

## 📂 Project Architecture

The directory follows a flat structure optimized for quick compilation and seamless linking:

```text
📁 student-records-system/
 │── main.c                  # Application entry point & interactive menu CLI
 │── student_functions.c     # Implementation of core CRUD and file I/O helper functions
 │── student_functions.h     # Function prototypes, struct definitions, and macro constants
 │── students.dat            # Binary database for persistent data storage
 │── .gitignore              # Filters out build artifacts (.exe, .out, .o)
 └── README.md               # Project documentation
```

---

## ⚙️ Installation & Running the Application

### Prerequisites
* A C compiler installed locally (GCC, Clang, or MinGW).

### Step-by-Step Guide

1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd student-records-system
   ```

2. **Compile the source files:**
   ```bash
   gcc main.c student_functions.c -o student_system
   ```

3. **Run the executable:**
   * **Windows:**
     ```bash
     student_system.exe
     ```
   * **macOS / Linux:**
     ```bash
     ./student_system
     ```

---

## 💡 Key Architectural Decisions & Key Takeaways

### Why Flat Directory Structure?
To ensure clean compiler linking without complex Makefile logic for a Module 3 project scope, keeping helper functions alongside `main.c` streamlined development and deployment efficiency.

### Binary Storage vs. Plain Text
Utilized binary format (`.dat`) for persistent storage to guarantee exact memory mapping of the structures. This speeds up read/write performance and acts as a foundation for understanding data serialization.

---

## 👨‍💻 Author
Developed by **[Your Name]**  
* **LinkedIn:** [Your LinkedIn URL]  
* **Portfolio:** [Your Portfolio Website URL]  
* **Email:** [Your Email Address]  

