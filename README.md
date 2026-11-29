# Library Management System (C++ Group Project)

## 1. Group Members & Contributions

| Role | Name | Student ID | Primary Responsibilities |
| :--- | :--- | :--- | :--- |
| **Person 1** | Arman | `3036567212` | Book Management (`Book.h/cpp`, `BookManager.h/cpp`core logic integrated into `Library.cpp`)), Video Demo |
| **Person 2** | Leo Fu | `3036588395` | Member Management (`Member.h/cpp`), Testing (`TEST_CASES_Borrow_Reservation.md`) |
| **Person 3** | Jason Chow | `3036586232` | Borrowing & Returning System (`BorrowReturn.h/cpp`), (`Reservation.cpp/h`) Date/Time handling (`<ctime>`) |
| **Person 4** | Jayden | `3036739035` | File I/O (`FileManager.h/cpp`), Smart Pointers (`std::unique_ptr`), Self-Learning Material (`LEARNING_MATERIALS.md`), AI usage log(`Gp_50_AI_Usage_Declaration & Log.pdf`), txt file (`Books/Members/Reservation.txt`) |
| **Person 5** | Yanny | `3036739011` | Main Menu (`main.cpp`), System Integration (`Library.h/cpp`), Build Script (`Makefile`), `README.md` |

---

## 2. Project Overview

This project is a console-based **Library Management System** written in C++11/C++17. The system allows librarians and members to manage book inventories, handle member registration, borrow and return books, calculate due dates, and process book reservation queues with persistent file storage.

### Key Features
- **Book Management:** Add, remove, search, and list books in the library catalog.
- **Member Management:** Register new members, view member profiles, and check active borrowing records.
- **Borrowing & Returning:** Handle book checkout and return with due-date tracking using `<ctime>`.
- **Reservation System:** Queue management for books currently checked out, allowing members to place reservations and automatically update status upon book return.
- **Data Persistence:** Automatic load and save capabilities for books, members, and reservations via formatted text files (`Books.txt`, `Members.txt`, `Reservations.txt`).
- **User-Friendly CLI Menu:** Interactive console menu with robust input validation to prevent crashes.

---

## 3. Implementation of Technical Requirements

### A. Data Structures
- **`std::vector`:** Used throughout the system (e.g., `BookManager`, `ReservationManager`) to store dynamically sized collections of books, members, and reservation records without hardcoding fixed array sizes.

### B. Dynamic Memory & Smart Pointers (Advanced Topic)
- **`std::unique_ptr`:** Utilized in `FileManager` and `BookManager` to implement safe dynamic memory management, avoiding manual memory allocation/deallocation (`new` and `delete`) and preventing memory leaks.

### C. Date and Time Management (`<ctime>`)
- Integrated in `BorrowReturn` and `Reservation` modules to track loan durations, generate due dates, and manage pickup deadlines for reserved items.

### D. File I/O & Data Persistence
- Handled by `FileManager`. Data is structured in `.txt` files (`Books.txt`, `Members.txt`, `Reservations.txt`) and parsed during system startup, then serialized back to disk upon application exit.

### E. Multi-File Architecture & Compilation
- Object-oriented breakdown separating headers (`.h`) for interface declarations and source files (`.cpp`) for implementation logic. Managed using a modular `Makefile`.

---

## 4. Third-Party Libraries
- **Standard C++ Library only** (`<iostream>`, `<vector>`, `<string>`, `<memory>`, `<ctime>`, `<fstream>`). No external third-party packages are required.

---

## 5. Compilation & Running Instructions (CS Academy Linux Server)

### Prerequisites
Ensure `g++` (supporting C++11/C++17) and `make` are installed on the environment.

### Step 1: Clean and Build
To compile the entire system, execute:
```bash
make clean
make
```

### Step 2: Run the Program
Execute the compiled binary:
```bash
./library_system
```

---

## 6. Demonstration Video

- **Video Demo Link:** `[Insert YouTube / Google Drive Video Link Here]`
