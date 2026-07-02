# Student Management System (C++)

## Project Description

A console-based **Student Management System** built in C++ using
Object-Oriented Programming and file handling. The application allows a
user to add, view, search, update, and delete student records through a
simple menu-driven interface. All data is stored permanently in a text
file (`students.txt`), so records remain available even after the
program is closed and reopened.

This project was built as an internship-level exercise to demonstrate
solid fundamentals in C++: classes, file streams, modular program
design, and input validation.

## Features

- **Add Student** — Create a new student record with full input
  validation. Duplicate Student IDs are rejected, and the record is
  saved to disk immediately.
- **Display All Students** — View every student in a clean, aligned
  table, along with a total student count.
- **Search Student** — Look up a student by **Student ID** (exact
  match) or **Name** (case-insensitive partial match), showing full
  details for each result.
- **Update Student** — Modify any field of an existing student except
  the Student ID.
- **Delete Student** — Remove a student by ID, with a confirmation
  prompt before deletion.
- **Persistent File Storage** — All create/read/update/delete
  operations are backed by `students.txt`, so data survives program
  restarts.
- **Input Validation** — Guards against duplicate IDs, empty fields,
  invalid ages/semesters, malformed emails and phone numbers, and
  invalid menu selections.

## Technologies Used

- **Language:** C++ (C++17)
- **Paradigm:** Object-Oriented Programming (classes, encapsulation)
- **I/O:** `<fstream>` for file handling, `<iostream>` for console I/O
- **Standard Library:** `<vector>`, `<string>`, `<regex>`, `<sstream>`,
  `<algorithm>`
- **Build Tools:** g++ / any C++17-compliant compiler

## Folder Structure

```
StudentManagementSystem/
├── main.cpp          # Program entry point, menu loop, input validation
├── Student.h         # Student class declaration
├── Student.cpp        # Student class implementation
├── FileManager.h      # FileManager class declaration (CRUD via file I/O)
├── FileManager.cpp    # FileManager class implementation
├── students.txt       # Data file (pipe-delimited records, auto-created)
└── README.md          # Project documentation
```

## How to Compile

From inside the `StudentManagementSystem/` directory, compile all
source files together using g++ (or any C++17-compatible compiler):

```bash
g++ -std=c++17 -Wall -Wextra -o sms main.cpp Student.cpp FileManager.cpp
```

This produces an executable named `sms` (on Windows, `sms.exe`).

## How to Run

```bash
./sms
```

On Windows (from Command Prompt or PowerShell):

```bash
sms.exe
```

The program will display a menu and prompt you for input. Data is
automatically read from and written to `students.txt` in the same
directory as the executable.

## Sample Output

```
Welcome to the Student Management System!

====================================
     STUDENT MANAGEMENT SYSTEM
====================================
1. Add Student
2. Display Students
3. Search Student
4. Update Student
5. Delete Student
6. Exit
====================================
Enter your choice (1-6): 2

--- All Students ---
--------------------------------------------------------------------------------------------------------------
ID    Name                Age  Gender  Course         Department     Sem  Phone         Email
--------------------------------------------------------------------------------------------------------------
101   John Doe            20   M       BSc CS         Computer Science 3   9876543210    john@example.com
102   Jane Smith          22   F       BSc IT         Information Tech 5   9123456789    jane@example.com
--------------------------------------------------------------------------------------------------------------
Total Students: 2
```

## Learning Outcomes

- Applying core OOP principles (encapsulation, constructors, modular
  class design) in a real project.
- Using C++ file streams (`ifstream`/`ofstream`) to build a simple
  persistent storage layer without a database.
- Structuring a multi-file C++ project with headers and separate
  compilation units.
- Writing defensive, validated console input-handling code.
- Practicing clean, well-commented, professional code formatting.

## Future Improvements

- Migrate storage from a flat text file to a lightweight embedded
  database (e.g., SQLite) for better scalability and query support.
- Add sorting and filtering options (by course, department, semester).
- Export student records to CSV or PDF reports.
- Add a password-protected admin login before allowing modifications.
- Build a GUI (Qt) or web front-end on top of the same core classes.
- Add unit tests (e.g., with Catch2 or Google Test) for the Student
  and FileManager classes.


