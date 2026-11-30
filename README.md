# Library Management System (C++ Group Project)

## 1. Group Members & Contributions

| Role | Name | Student ID | Primary Responsibilities |
| :--- | :--- | :--- | :--- |
| **Person 1** | Arman | `3036567212` | Book Management (`Book.h/cpp`, book-management logic integrated into `Library.cpp`), Video Demo |
| **Person 2** | Leo Fu | `3036588395` | Member Management (`Member.h/cpp`), Testing (`TEST_CASES_Borrow_Reservation.md`) |
| **Person 3** | Jason Chow | `3036586232` | Borrowing & Returning System (`BorrowReturn.h/cpp`), Reservation System (`Reservation.h/cpp`), Date/Time handling (`<ctime>`) |
| **Person 4** | Jayden | `3036739035` | File I/O (`FileManager.h/cpp`), Smart Pointers (`std::unique_ptr` loading/ownership), Self-Learning Material (`Learning Materials.md`), AI usage log (`Gp_50_AI_Usage_Declaration & Log.pdf`), Data files (`Books.txt`, `Members.txt`, `Reservations.txt`) |
| **Person 5** | Yanny | `3036739011` | Main Menu (`main.cpp`), System Integration & Smart-Pointer Ownership (`Library.h/cpp`), Build Script (`Makefile`), `README.md` |

---

## 2. Project Overview

This project is a console-based **Library Management System** written in C++11/C++17. The system allows librarians and members to manage book inventories, handle member registration, borrow and return books, calculate session due dates, and process book reservation queues with persistent file storage.

### Key Features
- **Book Management:** Add, remove, search (case-insensitive), and list books in the library catalog.
- **Member Management:** Register new members, update member names, view member profiles, and check active borrowed books.
- **Borrowing & Returning:** Handle book checkout and return with due-date tracking using `<ctime>` during the active session.
- **Reservation System:** Queue management for books currently checked out, allowing members to place, cancel, expire, and collect reservations with automatic status updates upon book return.
- **Data Persistence:** Automatic load and save capabilities via formatted text files (`Books.txt`, `Members.txt`, `Reservations.txt`). Book availability, members' borrowed-book IDs, and reservations persist across restarts, while **loan dates and borrow/return transaction history are session-only**.
- **User-Friendly CLI Menu:** Interactive console menu with input validation and clean EOF handling.

---

## 3. Implementation of Technical Requirements

### A. Data Structures
- **`std::vector`:** Used throughout the system (e.g., `Library`, `ReservationManager`, `Member`) to store dynamically sized collections of books, members, borrow records, and reservations without hardcoding fixed array sizes.

### B. Dynamic Memory & Smart Pointers (Advanced Topic)
- **`std::unique_ptr`:** Utilized in `Library` and `FileManager` (`std::vector<std::unique_ptr<Book>>` and `std::vector<std::unique_ptr<Member>>`) to provide safe dynamic memory ownership and stable object addresses for reservation/borrow pointers, preventing memory leaks. *(Note: The standalone `BookManager` prototype uses `std::vector<Book>` and is excluded from the application `Makefile`; its core book-management logic is integrated directly into `Library.cpp`.)*

### C. Date and Time Management (`<ctime>`)
- Integrated in `BorrowReturn` and `Reservation` modules to track session loan durations, generate 14-day due dates, and manage 3-day pickup deadlines for reserved items.

### D. File I/O & Data Persistence
- Handled by `FileManager`. Books, members (including borrowed-book IDs), and reservations are stored in `.txt` files (`Books.txt`, `Members.txt`, `Reservations.txt`), parsed on startup, and serialized back to disk upon saving/exiting. *(Loan due dates and borrowing transaction history are tracked per session and are not persisted across restarts.)*

### E. Multi-File Architecture & Compilation
- Object-oriented breakdown separating headers (`.h`) for interface declarations and source files (`.cpp`) for implementation logic. Managed using a modular `Makefile` and compatible with direct `g++` compilation.

---

## 4. Third-Party Libraries
- **Standard C++ Library only** (`<iostream>`, `<vector>`, `<string>`, `<memory>`, `<ctime>`, `<fstream>`, `<algorithm>`, `<sstream>`, `<cctype>`, `<iomanip>`). No external third-party packages are required.

---

## 5. Compilation & Running Instructions (CS Academy Linux Server)

### Prerequisites
Ensure `g++` (supporting C++11/C++17) and `make` are installed on the environment.

### Option 1: Build with `Makefile` (Recommended)
```bash
make clean
make
./library_system
```
### Option 2: Direct g++ Compilation
```bash
g++ -std=c++11 -Wall *.cpp -o library_system
./library_system
```
## 6. Demonstration Video

- **Video Demo Link:** `[Insert YouTube / Google Drive Video Link Here]`
