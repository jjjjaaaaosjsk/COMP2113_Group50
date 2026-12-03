# System Testing Report

**Project:** Library Management System (COMP2113 Group 50)  
**Prepared by:** Leo Fu (Person 2, testing)  
**Test rounds:** Round 1 on 2026-11-28 (first version of the code), Round 2 on 2026-12-01 (code after the fixes)  
**Code tested (Round 2):** Git commit d4b52c686c28454b2968d98148fe64d8dc72fcc2, built with the project `Makefile`

## Contents

1. Test strategy and system test design
2. Test cases (unit tests, then system tests)
3. How boundary conditions, invalid inputs and file persistence were verified
4. Defects found, how they were fixed, and known limitations
5. How to reproduce the tests

---

## Result summary

Results of Round 2, on the code after the fixes:

| Test level                                                                           |   Tests |  Passed | Failed |
| ------------------------------------------------------------------------------------ | ------: | ------: | -----: |
| Unit tests: `Member` class and member operations (`test/test_member_management.cpp`) |      41 |      41 |      0 |
| Unit tests: borrowing and reservations (`test/test_borrow_reservation.cpp`)          |      54 |      54 |      0 |
| System tests: complete program, scripted keyboard input (`run_system_tests.py`)      |     118 |     118 |      0 |
| **Total**                                                                            | **213** | **213** |  **0** |

The testing was done in two rounds:

| Round | Date       | Code                                      |       System tests | Result                                                              |
| ----- | ---------- | ----------------------------------------- | -----------------: | ------------------------------------------------------------------- |
| 1     | 2026-11-28 | First version of the repository           |                104 | 101 passed, **3 failed** (MM26, RS12, FP11). All unit tests passed. |
| 2     | 2026-12-01 | Repository after the fixes in section 4.2 | 118 (104 + 14 new) | 118 passed, 0 failed. All unit tests passed (54 + 41).              |

The 3 failures of Round 1 were real defects. They are kept in section 4.1 and in the test tables, together with how they were fixed. In Round 2 all tests were also run with memory-error checking turned on (section 4.2): no errors were found.

---

## 1. Test strategy and system test design

### 1.1 Objectives

- Check that every feature in the project description works for normal use: books, members, borrowing and returning, reservations, and saving and loading data.
- Check that the program rejects wrong input with a clear message and never crashes or loops forever.
- Check that data written to the `.txt` files can be read back correctly, and that damaged data files are handled safely.
- Find defects, get them fixed, and prove with a second round of tests that the fixes work and break nothing else.

### 1.2 Test levels

| Level             | What is tested                                                                                                          | How                                                                                                                                                    |
| ----------------- | ----------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Unit tests        | Single classes and functions: `Member`, the member operations of `Library`, `BorrowReturn_record`, `ReservationManager` | Small C++ test programs call the functions directly and check the return values, object state and printed messages                                     |
| System tests      | The finished program, exactly as a user sees it                                                                         | The compiled `library_system` is started, a fixed sequence of keyboard input is typed in, and the printed output and the saved data files are checked  |
| Persistence tests | Saving on exit and loading on start                                                                                     | A test runs the program twice in the same folder: the first run changes data and exits, the second run starts again and checks that the data came back |
| Regression tests  | That a fixed defect stays fixed and that the fix breaks nothing nearby                                                  | After each defect was fixed, tests for the fix and for the neighbouring features were added (section 4.2) and the whole suite was run again            |
| Memory checks     | Invalid memory use, such as a pointer to a deleted object                                                               | The program and the unit tests were rebuilt with AddressSanitizer and UndefinedBehaviorSanitizer, and all tests were run again                         |

### 1.3 System test design

- **Black-box.** A system test only types input and looks at what the program prints and writes. It does not depend on how the code is organised.
- **Scripted and repeatable.** Every test is a fixed input sequence with a defined expected result. A small driver (`run_system_tests.py`) runs all tests and compares the output to the expected text, so a full run takes a few seconds and gives the same result each time.
- **Clean start.** Every test gets its own temporary folder with a fresh copy of the sample data (20 books, 15 members, 6 reservations), so tests cannot affect each other. Tests that need other data (missing files, damaged files, expired reservations) write their own data files first.
- **Time-dependent behaviour.** Due dates (14 days) and pickup deadlines (3 days) are checked against the current clock. Test data for expiry is created relative to the current time, for example a deadline 1 second in the past and one 1 hour in the future, so the tests do not break as dates pass.
- **Expected results are written from the requirements**, not copied from the program output. A test passes only if all expected messages appear, no unexpected message appears, the program exits normally, and, where stated, the data files contain the expected lines.
- **Two rounds.** Round 1 found defects. After the team fixed them, Round 2 ran the same tests again and added tests for the fixes and for the features around them.
- **AI assistance.** An AI assistant (Claude) was used to help draft the test cases and the test driver, as permitted by the assignment. The group reviewed the expected results, and all results in this report come from actually running the program.

### 1.4 Test environment

| Item                    | Value                                                                                   |
| ----------------------- | --------------------------------------------------------------------------------------- |
| Operating system        | Ubuntu 24.04 Linux                                                                      |
| Compiler                | g++ 13.3.0                                                                              |
| Build command           | `make` (flags `-std=c++11 -pedantic-errors -Wall`)                                      |
| Build result            | no warnings, no errors                                                                  |
| Memory checks (Round 2) | program and unit tests also built with `-fsanitize=address,undefined`; all tests run    |
| Test data               | `Books.txt` (20 books), `Members.txt` (15 members), `Reservations.txt` (6 reservations) |
| Test driver             | Python 3.12 (`run_system_tests.py`)                                                     |

### 1.5 Test categories and coverage

| Category (ID prefix)                                      | Module / requirement covered                                             | Tests |
| --------------------------------------------------------- | ------------------------------------------------------------------------ | ----: |
| File loading (FL)                                         | File I/O: loading, damaged and missing files                             |    11 |
| Persistence (FP)                                          | File I/O: saving, restart, round trip, save errors                       |    13 |
| Member management (MM)                                    | Person 2: register, search, update, delete, duplicate IDs, deletion rule |    32 |
| Book management (BK)                                      | Person 1: add, remove, search, display books                             |    15 |
| Borrow and return (BR)                                    | Person 3: borrowing, returning, due dates                                |    11 |
| Reservations (RS)                                         | Person 3: queue, ready for pickup, collect, cancel, expiry               |    22 |
| Menu input validation (IV)                                | Person 5: menu handling, invalid input, end of input                     |    14 |
| Unit tests: member (MEM, ADD, UPD, DEL, DSP)              | `Member` class and member operations in `Library`                        |    41 |
| Unit tests: borrowing and reservations (TC-B, TC-R, TC-V) | Borrowing, returning, reservations, expiry                               |    54 |

---

## 2. Test cases

### 2.1 Unit tests: Member class and member operations

Source: `test/test_member_management.cpp`. It tests the `Member` class and the member operations of `Library` (register, duplicate IDs, update, remove, display), including the messages printed. The expected result of each test is the behaviour named in its description. Build and run from the repository folder:

```bash
g++ -std=c++11 -Wall -I. test/test_member_management.cpp Library.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp FileManager.cpp -o test_member_management
./test_member_management
```

| ID    | Test case                                  | Status |
| ----- | ------------------------------------------ | ------ |
| MEM01 | constructor stores member ID               | PASS   |
| MEM02 | constructor stores member name             | PASS   |
| MEM03 | new member has no borrowed books           | PASS   |
| MEM04 | new member has an empty borrowed-book list | PASS   |
| MEM05 | setName updates the member name            | PASS   |
| MEM06 | setName does not change the member ID      | PASS   |
| MEM07 | default constructor creates an empty ID    | PASS   |
| MEM08 | default constructor creates an empty name  | PASS   |
| ADD01 | register a valid member                    | PASS   |
| ADD02 | register a second member                   | PASS   |
| ADD03 | reject a duplicate member ID               | PASS   |
| ADD04 | reject an empty member ID                  | PASS   |
| ADD05 | reject a whitespace-only member ID         | PASS   |
| ADD06 | reject an empty member name                | PASS   |
| ADD07 | reject a whitespace-only member name       | PASS   |
| ADD08 | reject a pipe character in member ID       | PASS   |
| ADD09 | reject a pipe character in member name     | PASS   |
| ADD10 | allow a name containing ordinary spaces    | PASS   |
| UPD01 | update an existing member name             | PASS   |
| UPD02 | reject update for a nonexistent member     | PASS   |
| UPD03 | reject an empty replacement name           | PASS   |
| UPD04 | reject a whitespace-only replacement name  | PASS   |
| UPD05 | reject a pipe in the replacement name      | PASS   |
| UPD06 | allow updating a member to the same name   | PASS   |
| UPD07 | updated name appears in member details             | PASS   |
| UPD08 | member ID remains unchanged after name update      | PASS   |
| DEL01 | remove an existing member with no loans            | PASS   |
| DEL02 | cannot remove the same member twice                | PASS   |
| DEL03 | cannot remove a nonexistent member                 | PASS   |
| DEL04 | member can borrow a book                           | PASS   |
| DEL05 | cannot remove a member with an outstanding loan    | PASS   |
| DEL06 | member can return the borrowed book                | PASS   |
| DEL07 | remove member after all books have been returned   | PASS   |
| DSP01 | empty member list displays an appropriate message  | PASS   |
| DSP02 | display all members includes the registered ID     | PASS   |
| DSP03 | display all members includes the registered name   | PASS   |
| DSP04 | display all members shows the borrowed count       | PASS   |
| DSP05 | member details show the member ID                  | PASS   |
| DSP06 | member details show the member name                | PASS   |
| DSP07 | member details show the borrowed book              | PASS   |
| DSP08 | missing member details display a not-found message | PASS   |

Result: 41 of 41 passed.

### 2.2 Unit tests: borrowing and reservations

Source: `test/test_borrow_reservation.cpp`. The expected result of each test is the behaviour named in its description. They were run with `-std=c++17` (the command below) and with `-std=c++11` (the `Makefile` standard). Both runs gave 54 of 54 passed and no compiler warnings. TC-V34 and TC-V35 were added in Round 2 to test the expiry hand-over at unit level; both fail on the Round 1 code.

```bash
g++ -std=c++17 -I. test/test_borrow_reservation.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp -o test_runner
./test_runner
```


| ID | Test case | Status |
|---|---|---|
| TC-B01 | Borrow an available book succeeds | PASS |
| TC-B02 | Book becomes unavailable after borrowing | PASS |
| TC-B03 | Book ID is added to member's borrowed list | PASS |
| TC-B04 | Due date is 14 days after borrow date | PASS |
| TC-B05 | Borrow date is the current time | PASS |
| TC-B06 | Borrowing the same record twice fails | PASS |
| TC-B07 | Borrowing an already borrowed book by another member fails | PASS |
| TC-B08 | Failed borrow does not change second member's list | PASS |
| TC-B09 | Borrow with null member fails | PASS |
| TC-B10 | Borrow with null book fails | PASS |
| TC-B11 | Borrow of a book marked unavailable fails | PASS |
| TC-B12 | One member can borrow multiple different books | PASS |
| TC-R01 | Return a borrowed book succeeds | PASS |
| TC-R02 | Book becomes available after return | PASS |
| TC-R03 | Book ID is removed from member's list | PASS |
| TC-R04 | Return date is recorded | PASS |
| TC-R05 | Returning twice fails | PASS |
| TC-R06 | Book can be borrowed again by a new record after return | PASS |
| TC-R07 | Returning a book that was never borrowed fails | PASS |
| TC-V01 | Reserving an available book is rejected | PASS |
| TC-V02 | Reserving a borrowed book succeeds | PASS |
| TC-V03 | hasReservation returns true after reserving | PASS |
| TC-V04 | Reservation status is WAITING | PASS |
| TC-V05 | Duplicate reservation by same member is rejected | PASS |
| TC-V06 | Reserve with null member fails | PASS |
| TC-V07 | Reserve with null book fails | PASS |
| TC-V08 | Return triggers READY_FOR_PICKUP for first waiting member | PASS |
| TC-V09 | Book is held (unavailable) for the reserving member | PASS |
| TC-V10 | Pickup deadline is 3 days after being ready | PASS |
| TC-V11 | Collect by the reserving member succeeds | PASS |
| TC-V12 | Reservation status becomes COLLECTED | PASS |
| TC-V13 | Collected book appears in member's borrowed list | PASS |
| TC-V14 | A borrow record is stored after collection | PASS |
| TC-V15 | Book is unavailable after collection | PASS |
| TC-V16 | Queue is first-come first-served (first is READY) | PASS |
| TC-V17 | Second reservation stays WAITING | PASS |
| TC-V18 | Member not at front of queue cannot collect | PASS |
| TC-V19 | Collect while still WAITING fails | PASS |
| TC-V20 | Cancel a WAITING reservation succeeds | PASS |
| TC-V21 | Status becomes CANCELLED | PASS |
| TC-V22 | Cancelling again fails | PASS |
| TC-V23 | hasReservation is false after cancellation | PASS |
| TC-V24 | Member can reserve again after cancelling | PASS |
| TC-V25 | Cancelling a READY reservation promotes next waiting member | PASS |
| TC-V26 | Book stays held for the promoted member | PASS |
| TC-V27 | Cancelling the only READY reservation releases the book | PASS |
| TC-V28 | Collect after pickup deadline fails | PASS |
| TC-V29 | Overdue reservation becomes EXPIRED | PASS |
| TC-V30 | Cancel of an EXPIRED reservation fails | PASS |
| TC-V31 | Removing a member deletes their reservations | PASS |
| TC-V32 | Removing a member releases the held book | PASS |
| TC-V33 | bookReturned with no reservations makes the book available | PASS |
| TC-V34 | Expired hold is passed to the next waiting member (first EXPIRED, second READY, book held) | PASS |
| TC-V35 | Expired hold with nobody waiting releases the book (EXPIRED, book available) | PASS |

Result: 54 of 54 passed.


### 2.3 System tests

**How to read the input sequences.** Each sequence is what the tester types, one entry per line, shown as `entry → entry → …`. The first number picks a main-menu option (1 Book, 2 Member, 3 Borrow/Return, 4 Reservation, 5 Save, 0 Save and Exit). Inside a sub-menu, `0` goes back. `⏎` means pressing Enter with nothing typed. `Ctrl+D` means the input stream is closed (end of input). `N×500` means the character N repeated 500 times. Entries in quotes contain leading or trailing spaces. For tests with several runs, the program is closed and started again in the same folder. The *Actual result* column shows the lines the program printed that were checked. Results are from Round 2. Tests marked *(added in Round 2)* were written to cover a fix or a nearby feature. Tests that failed in Round 1 show both rounds.

#### File loading (11/11 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| FL01 | Start with the sample data files | `0` | Program starts; reports 20 books, 15 members, 6 reservations; exits normally | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>Goodbye! | PASS |
| FL02 | Members.txt is missing | `0` | No crash; error message; 20 books, 0 members, 0 reservations loaded | Error in Members.txt opening!<br>Data loaded: 20 book(s), 0 member(s), 0 reservation(s). | PASS |
| FL03 | All three data files are missing (first run) | `0` | No crash; starts with an empty library | Data loaded: 0 book(s), 0 member(s), 0 reservation(s). | PASS |
| FL04 | Books.txt has malformed lines (bad ID, missing fields, bad flag) | `0` | The 3 bad lines are skipped with warnings; the 20 valid books still load | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>Warning: Skipping malformed book record on line 22.<br>Warning: Invalid book ID 'xyz' on line 21. Skipping.<br>Warning: Invalid availability flag '7' on line 23. Skipping. | PASS |
| FL05 | Books.txt contains a duplicate book ID | `0` | Duplicate line skipped with a warning; 20 books loaded | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>Warning: Duplicate book ID 1001 on line 21. Skipping. | PASS |
| FL06 | Members.txt contains a duplicate member ID | `0` | Duplicate line skipped with a warning; 15 members loaded | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>Warning: Duplicate member ID 'M001' on line 16. Skipping. | PASS |
| FL07 | Reservations.txt refers to a member that does not exist | `0` | Orphaned reservation skipped with a warning; 6 reservations loaded | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>Warning: Orphaned reservation on line 7 (member or book not found). Skipping. | PASS |
| FL08 | Reservations.txt has an invalid status code (9) and non-numeric data | `0` | Both bad lines skipped with warnings; 6 reservations loaded | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>Warning: Invalid reservation status on line 7. Skipping.<br>Warning: Invalid reservation numeric data on line 8. Skipping. | PASS |
| FL09 | Members.txt saved with Windows line endings (CRLF) | `2 → 5 → M001 → 0 → 0` | IDs and names are read without a hidden carriage return; M001 shown correctly | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>ID: M001<br>Name: Alice Wong<br>Borrowed Books (1): | PASS |
| FL10 | Members.txt contains blank lines | `0` | Blank lines ignored; 15 members loaded; no warnings | Data loaded: 20 book(s), 15 member(s), 6 reservation(s). | PASS |
| FL11 | Book title with an escaped pipe in Books.txt | `1 → 3 → pipes → 0 → 0` | Escape sequence is decoded; title is shown as 'Pipes \| Escaped' | Data loaded: 21 book(s), 15 member(s), 6 reservation(s).<br>ID: 1030 \| Title: Pipes \| Escaped \| Author: Author \| Status: Available | PASS |

#### Persistence (13/13 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| FP01 | Register a member, exit, restart: member is still there | Run 1: `2 → 1 → M016 → Persist Tester → 0 → 0`<br>Run 2 (restart): `2 → 5 → M016 → 0 → 0` | After restart: 16 members loaded and M016 shows the saved name | Data loaded: 20 book(s), 16 member(s), 6 reservation(s).<br>Name: Persist Tester<br>File check: Members.txt contains M016\|Persist Tester\| | PASS |
| FP02 | Add a book, exit, restart: book is still there | Run 1: `1 → 1 → 2001 → Persistence Testing → Tester → 0 → 0`<br>Run 2 (restart): `1 → 3 → persistence → 0 → 0` | After restart: book 2001 found and available | ID: 2001 \| Title: Persistence Testing \| Author: Tester \| Status: Available<br>File check: Books.txt contains 2001\|Persistence Testing\|Tester\|1\| | PASS |
| FP03 | Borrow a book, exit, restart: loan and availability are kept | Run 1: `3 → 1 → M013 → 1006 → 0 → 0`<br>Run 2 (restart): `2 → 5 → M013 → 0 → 0` | After restart: M013 still holds 1006; Books.txt marks 1006 unavailable | - Book ID: 1006 (Operating System Concepts)<br>File check: Books.txt contains 1006\|Operating System Concepts\|Abraham Silberschatz\|0\|<br>File check: Members.txt contains M013\|Marcus Tam\|1006\| | PASS |
| FP04 | Return a book, exit, restart: member list and availability are updated | Run 1: `3 → 2 → M001 → 1002 → 0 → 0`<br>Run 2 (restart): `2 → 5 → M001 → 0 → 0` | After restart: M001 has no loans; 1002 saved as available | Borrowed Books (0): None<br>File check: Books.txt contains Robert C. Martin\|1\| | PASS |
| FP05 | Update a member name, exit, restart | Run 1: `2 → 3 → M002 → Bob Chan Jr → 0 → 0`<br>Run 2 (restart): `2 → 5 → M002 → 0 → 0` | After restart: M002 shows the new name and keeps both loans | Name: Bob Chan Jr<br>Borrowed Books (2):<br>File check: Members.txt contains M002\|Bob Chan Jr\|1003,1005\| | PASS |
| FP06 | Remove a member, exit, restart | Run 1: `2 → 2 → M015 → 0 → 0`<br>Run 2 (restart): `0` | After restart: 14 members; M015 no longer in Members.txt | Data loaded: 20 book(s), 14 member(s), 6 reservation(s).<br>File check: Members.txt no longer contains M015 | PASS |
| FP07 | Create a reservation, exit, restart | Run 1: `4 → 1 → M013 → 1002 → 0 → 0`<br>Run 2 (restart): `0` | After restart: 7 reservations loaded | Data loaded: 20 book(s), 15 member(s), 7 reservation(s).<br>File check: Reservations.txt contains M013\|1002\| | PASS |
| FP08 | Special characters (backslash, colon, comma, apostrophe) survive save and load | Run 1: `1 → 1 → 2002 → Back\slash: C++, Tips & Tricks → O'Neil → 0 → 0`<br>Run 2 (restart): `1 → 3 → tips → 0 → 0` | After restart the title is identical to what was typed | ID: 2002 \| Title: Back\slash: C++, Tips & Tricks \| Author: O'Neil \| Status: Available<br>File check: Books.txt contains Back\\slash: C++, Tips & Tricks | PASS |
| FP09 | Save Data menu option is available while running | `5 → 0` | Message 'All library data saved successfully.' appears twice (option 5 and Save & Exit) | All library data saved successfully. | PASS |
| FP10 | A second load and save cycle leaves all three saved files byte-for-byte unchanged | Run 1: `0`<br>Run 2 (restart): `0` | Files saved by run 2 are identical to the files saved by run 1 (they are not compared with the original sample files) | Data loaded: 20 book(s), 15 member(s), 6 reservation(s).<br>File check: Books.txt, Members.txt and Reservations.txt saved by run 2 are identical to those saved by run 1 | PASS |
| FP11 | Ready-for-pickup reservation survives a restart and can be collected | Run 1: `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 0`<br>Run 2 (restart): `4 → 3 → M013 → 1002 → 0 → 0` | After restart: collect succeeds and prints a due date 14 days ahead | **Round 1 (before the fix):**<br>Collect check: PASS: the reserved book was collected after the restart<br>Due-date check: FAIL: program printed "Reserved book collected successfully. Due date: N/A"<br>**Round 2 (after the fix):**<br>Reserved book collected successfully. Due date: 2026-12-16 07:11:55 | Round 1: **FAIL**<br>Round 2: PASS |
| FP12 | A data file cannot be written on exit (Members.txt is replaced by a folder) *(added in Round 2)* | `0` | Program reports the save error instead of claiming success | Error: Failed to save one or more library data files. | PASS |
| FP13 | Remove a member after collect and return, exit, restart: removal is saved *(added in Round 2)* | Run 1: `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 3 → M013 → 1002 → 0 → 3 → 2 → M013 → 1002 → 0 → 2 → 2 → M013 → 0 → 0`<br>Run 2 (restart): `0` | After restart: 14 members; M013 is in no data file | Data loaded: 20 book(s), 14 member(s), 6 reservation(s).<br>File check: Members.txt no longer contains M013<br>File check: Reservations.txt no longer contains M013\| | PASS |

#### Member management (32/32 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| MM01 | Register a valid member | `2 → 1 → M016 → Test User → 0 → 0` | Member registered successfully. | Member registered successfully. | PASS |
| MM02 | Register a duplicate member ID | `2 → 1 → M001 → Duplicate Person → 4 → 0 → 0` | Error: already exists; member count stays 15 | Error: Member with ID "M001" already exists.<br>--- All Members (15) --- | PASS |
| MM03 | Register with an ID in the wrong format, then cancel | `2 → 1 → ABC → 0 → 0 → 0` | Invalid Member ID format message; 'Operation cancelled.' | Invalid Member ID format. Please use 'M' followed by numbers (e.g., M001), or '0' to cancel.<br>Operation cancelled. | PASS |
| MM04 | ID is only the letter M (boundary: too short) | `2 → 1 → M → 0 → 0 → 0` | Invalid Member ID format | Invalid Member ID format. Please use 'M' followed by numbers (e.g., M001), or '0' to cancel. | PASS |
| MM05 | ID contains a letter after the digits (M12a) | `2 → 1 → M12a → 0 → 0 → 0` | Invalid Member ID format | Invalid Member ID format. Please use 'M' followed by numbers (e.g., M001), or '0' to cancel. | PASS |
| MM06 | Lower-case ID (m017) | `2 → 1 → m017 → 0 → 0 → 0` | Invalid Member ID format | Invalid Member ID format. Please use 'M' followed by numbers (e.g., M001), or '0' to cancel. | PASS |
| MM07 | Name containing '\|' is rejected, then a valid name is accepted | `2 → 1 → M017 → A\|B → Valid Name → 0 → 0` | Message that '\|' is not allowed; re-prompt; registration succeeds | Invalid input. Character '\|' is not allowed.<br>Member registered successfully. | PASS |
| MM08 | Empty name (just Enter), then a valid name | `2 → 1 → M017 → ⏎ → Valid Name → 0 → 0` | 'Input cannot be empty' and re-prompt; registration succeeds | Input cannot be empty. Please try again.<br>Member registered successfully. | PASS |
| MM09 | Name with only spaces, then a valid name | `2 → 1 → M017 → "   " → Valid Name → 0 → 0` | 'Input cannot be empty' and re-prompt; registration succeeds | Input cannot be empty. Please try again.<br>Member registered successfully. | PASS |
| MM10 | Cancel registration with 0 at the ID prompt | `2 → 1 → 0 → 4 → 0 → 0` | 'Operation cancelled.'; member count stays 15 | Operation cancelled.<br>--- All Members (15) --- | PASS |
| MM11 | Leading and trailing spaces in a name are trimmed | `2 → 1 → M016 → "  Zed  " → 5 → M016 → 0 → 0` | Member saved with the name 'Zed' | Name: Zed | PASS |
| MM12 | Spaces around the ID are trimmed | `2 → 1 → "  M016  " → Spacey → 5 → M016 → 0 → 0` | Registered as M016 and found by ID | Member registered successfully.<br>ID: M016 | PASS |
| MM13 | Very long name (500 characters) | `2 → 1 → M016 → N×500 → 5 → M016 → 0 → 0` | Accepted; full name shown | Member registered successfully.<br>Name: N×500 | PASS |
| MM14 | Search / view an existing member (M002, two loans) | `2 → 5 → M002 → 0 → 0` | Shows name Bob Chan and the two borrowed books with titles | Name: Bob Chan<br>Borrowed Books (2):<br>- Book ID: 1003 (Introduction to the Theory of Computation)<br>- Book ID: 1005 (The C++ Programming Language) | PASS |
| MM15 | Search / view a member that does not exist | `2 → 5 → M999 → 0 → 0` | Error: Member ID "M999" not found. | Error: Member ID "M999" not found. | PASS |
| MM16 | Display all members | `2 → 4 → 0 → 0` | Lists 15 members including M001 with 1 borrowed book | --- All Members (15) ---<br>ID: M001 \| Name: Alice Wong \| Borrowed Count: 1 | PASS |
| MM17 | Display all members when there are none | `2 → 4 → 0 → 0` | No registered members. | No registered members. | PASS |
| MM18 | Update a member name | `2 → 3 → M001 → Alice Wong-Lee → 5 → M001 → 0 → 0` | Update message; new name shown; loan kept | Member name updated successfully.<br>Name: Alice Wong-Lee<br>Borrowed Books (1): | PASS |
| MM19 | Update the name of a member that does not exist | `2 → 3 → M999 → Nobody → 0 → 0` | Error: Member ID "M999" not found. | Error: Member ID "M999" not found. | PASS |
| MM20 | Update with a name containing '\|', then a valid name | `2 → 3 → M001 → X\|Y → Alice W → 0 → 0` | '\|' rejected; re-prompt; update succeeds | Invalid input. Character '\|' is not allowed.<br>Member name updated successfully. | PASS |
| MM21 | Remove a member with no loans and no reservations (M015) | `2 → 2 → M015 → 4 → 0 → 0` | Removed; member count drops to 14 | Member "M015" and their reservations removed successfully.<br>--- All Members (14) --- | PASS |
| MM22 | Remove a member with an outstanding loan (M001) | `2 → 2 → M001 → 4 → 0 → 0` | Rejected: still has borrowed books; count stays 15 | Error: Cannot remove member "M001" because they still have borrowed books.<br>--- All Members (15) --- | PASS |
| MM23 | Remove a member that does not exist | `2 → 2 → M999 → 0 → 0` | Error: Member ID "M999" not found. | Error: Member ID "M999" not found. | PASS |
| MM24 | Remove a member who only has a waiting reservation (M012) | `2 → 2 → M012 → 0 → 4 → 5 → 0 → 0` | Member removed together with their reservation (5 reservations remain) | Member "M012" and their reservations removed successfully.<br>--- All Reservations (5) --- | PASS |

| MM25 | Remove a member after they returned every book | `3 → 2 → M001 → 1002 → 0 → 2 → 2 → M001 → 0 → 0` | Return succeeds; member has no loans, so removal succeeds | Book "Clean Code: A Handbook of Agile Software Craftsmanship" returned successfully.<br>Member "M001" and their reservations removed successfully. | PASS |
| MM26 | Remove a member who borrowed and returned a book in the same session | `3 → 1 → M013 → 1006 → 2 → M013 → 1006 → 0 → 2 → 2 → M013 → 0 → 0` | Borrow and return succeed; member has no loans, so removal succeeds | **Round 1 (before the fix):**<br>Book "Operating System Concepts" returned successfully.<br>Error: Cannot remove member "M013" because they are referenced by a borrowing record.<br>**Round 2 (after the fix):**<br>Book "Operating System Concepts" returned successfully.<br>Member "M013" and their reservations removed successfully. | Round 1: **FAIL**<br>Round 2: PASS |
| MM27 | After a member who borrowed and returned is removed, their finished records are gone from the session list *(added in Round 2)* | `3 → 1 → M013 → 1006 → 2 → M013 → 1006 → 0 → 2 → 2 → M013 → 0 → 3 → 3 → 0 → 0` | Member removed; session record list is empty (no record points to the deleted member) | Member "M013" and their reservations removed successfully.<br>No borrow/return transactions recorded in this session. | PASS |
| MM28 | Remove a member who borrowed a book in this session and has not returned it *(added in Round 2)* | `3 → 1 → M013 → 1006 → 0 → 2 → 2 → M013 → 0 → 0` | Rejected: still has borrowed books | Error: Cannot remove member "M013" because they still have borrowed books. | PASS |
| MM29 | A member who collected a reserved book and still holds it cannot be removed *(added in Round 2)* | `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 3 → M013 → 1002 → 0 → 2 → 2 → M013 → 0 → 0` | Rejected: still has borrowed books | Error: Cannot remove member "M013" because they still have borrowed books. | PASS |
| MM30 | Remove a member after collecting and returning a reserved book; record and reservation lists still work *(added in Round 2)* | `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 3 → M013 → 1002 → 0 → 3 → 2 → M013 → 1002 → 0 → 2 → 2 → M013 → 0 → 3 → 3 → 0 → 4 → 5 → 0 → 0` | Member removed; session list empty; reservation list still shown; no crash | Member "M013" and their reservations removed successfully.<br>No borrow/return transactions recorded in this session.<br>--- All Reservations (6) --- | PASS |
| MM31 | Removing a member whose ready hold has someone waiting passes the book to the next member *(added in Round 2)* | `2 → 2 → M005 → 0 → 4 → 5 → 0 → 0` | M005 removed; M013 becomes READY_FOR_PICKUP; no reservation of M005 remains | Member "M005" and their reservations removed successfully.<br>Member: M013 \| Book ID: 1004 \| Status: READY_FOR_PICKUP \| Reserved: 2026-12-02 06:05:15 \| Pickup Deadline: 2026-12-05 07:11:55 | PASS |
| MM32 | Removing a member whose ready hold has nobody waiting makes the book available again *(added in Round 2)* | `2 → 2 → M005 → 0 → 1 → 5 → 0 → 0` | M005 removed; book 1004 is available again | Member "M005" and their reservations removed successfully.<br>ID: 1004 \| Title: Design Patterns: Elements of Reusable Object-Oriented Software \| Author: Erich Gamma | PASS |

#### Book management (15/15 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| BK01 | Add a valid book | `1 → 1 → 2001 → New Title → New Author → 0 → 0` | Book added successfully. | Book added successfully. | PASS |
| BK02 | Add a book with an existing ID (1001) | `1 → 1 → 1001 → Dup → Dup → 0 → 0` | Error: already exists | Error: Book with ID 1001 already exists. | PASS |
| BK03 | Add a book with a negative ID (boundary) | `1 → 1 → -5 → Title → Author → 0 → 0` | Error: Book ID must be a positive integer. | Error: Book ID must be a positive integer. | PASS |
| BK04 | Enter 0 as book ID to cancel (boundary) | `1 → 1 → 0 → 0 → 0` | Operation cancelled. | Operation cancelled. | PASS |
| BK05 | Non-numeric book ID, then cancel | `1 → 1 → abc → 0 → 0 → 0` | Invalid input message and re-prompt | Invalid input. Please enter a valid integer.<br>Operation cancelled. | PASS |
| BK06 | Book ID too large for an int (99999999999), then cancel | `1 → 1 → 99999999999 → 0 → 0 → 0` | Invalid input message and re-prompt | Invalid input. Please enter a valid integer. | PASS |
| BK07 | Title containing '\|' is rejected | `1 → 1 → 2003 → A\|B → Good Title → Author → 0 → 0` | '\|' rejected; re-prompt; book added | Invalid input. Character '\|' is not allowed.<br>Book added successfully. | PASS |
| BK08 | Remove an available book with no reservations (1006) | `1 → 2 → 1006 → 0 → 0` | Book removed successfully | Book ID 1006 removed successfully. | PASS |
| BK09 | Remove a book that is currently borrowed (1002) | `1 → 2 → 1002 → 0 → 0` | Rejected: currently borrowed | Error: Cannot remove book ID 1002 because it is currently borrowed. | PASS |
| BK10 | Remove a book that does not exist | `1 → 2 → 9999 → 0 → 0` | Error: not found | Error: Book ID 9999 not found. | PASS |
| BK11 | Search by title keyword, lower case | `1 → 3 → algorithms → 0 → 0` | Case-insensitive match: books 1001 and 1008 | ID: 1001 \| Title: Data Structures and Algorithms in C++ \| Author: Michael T. Goodrich \| Status: Available<br>ID: 1008 \| Title: Introduction to Algorithms \| Author: Thomas H. Cormen \| Status: Borrowed | PASS |
| BK12 | Search with no match | `1 → 3 → zzzzzz → 0 → 0` | No matching books found. | No matching books found. | PASS |
| BK13 | Display available books | `1 → 5 → 0 → 0` | Lists 1006; does not list borrowed book 1002 | ID: 1006 \| Title: Operating System Concepts \| Author: Abraham Silberschatz | PASS |
| BK14 | Remove a book that was borrowed and returned earlier in the same run (documents known limitation, section 4.3) *(added in Round 2)* | `3 → 1 → M013 → 1006 → 2 → M013 → 1006 → 0 → 1 → 2 → 1006 → 0 → 0` | Currently refused: the book is still referenced by a finished borrow record | Error: Cannot remove book ID 1006 because it is referenced by a borrowing record. | PASS |
| BK15 | Remove an available book whose only reservation was cancelled (documents known limitation, section 4.3) *(added in Round 2)* | `1 → 2 → 1006 → 0 → 0` | Currently refused: the book is still referenced by a reservation record | Error: Cannot remove book ID 1006 because it is referenced by a reservation record. | PASS |

#### Borrow and return (11/11 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| BR01 | Borrow an available book (M013, 1006) | `3 → 1 → M013 → 1006 → 0 → 0` | Success message with the member name and a due date | Book "Operating System Concepts" borrowed by Marcus Tam. Due date: 2026-12-16 07:11:55 | PASS |
| BR02 | Borrow a book that is already borrowed (1002) | `3 → 1 → M013 → 1002 → 0 → 0` | Rejected: currently unavailable; suggests reserving | Book ID 1002 is currently unavailable. You may reserve it instead. | PASS |
| BR03 | Borrow with a member that does not exist | `3 → 1 → M999 → 1006 → 0 → 0` | Error: member not found | Error: Member ID "M999" not found. | PASS |
| BR04 | Borrow a book that does not exist | `3 → 1 → M013 → 9999 → 0 → 0` | Error: book not found | Error: Book ID 9999 not found. | PASS |
| BR05 | Return a borrowed book (M001, 1002) | `3 → 2 → M001 → 1002 → 0 → 0` | Book "..." returned successfully. | Book "Clean Code: A Handbook of Agile Software Craftsmanship" returned successfully. | PASS |
| BR06 | Return a book the member did not borrow (M002, 1002) | `3 → 2 → M002 → 1002 → 0 → 0` | Error: member has not borrowed that book | Error: Member "M002" has not borrowed book ID 1002. | PASS |
| BR07 | Returned book can be borrowed by another member | `3 → 2 → M001 → 1002 → 1 → M013 → 1002 → 0 → 0` | Return then borrow both succeed | Book "Clean Code: A Handbook of Agile Software Craftsmanship" returned successfully.<br>Book "Clean Code: A Handbook of Agile Software Craftsmanship" borrowed by Marcus Tam. Due date: 2026-12-16 07:11:55 | PASS |
| BR08 | One member borrows two different books | `3 → 1 → M013 → 1006 → 1 → M013 → 1009 → 0 → 2 → 5 → M013 → 0 → 0` | Both loans succeed; member details show 2 books | Borrowed Books (2):<br>- Book ID: 1006 (Operating System Concepts)<br>- Book ID: 1009 (Effective Modern C++) | PASS |
| BR09 | Session borrow records are listed after a borrow | `3 → 1 → M013 → 1006 → 3 → 0 → 0` | Record shown for member M013 | Member: M013 \| Book ID: 1006 \| Borrowed: 2026-12-02 07:11:55 \| Due: 2026-12-16 07:11:55 \| Returned: N/A | PASS |
| BR10 | Session borrow records when nothing happened | `3 → 3 → 0 → 0` | No transactions message | No borrow/return transactions recorded in this session. | PASS |
| BR11 | Due date is 14 days after the borrow time | `3 → 1 → M013 → 1006 → 0 → 0` | Due date is borrow time + 14 days (within 2 minutes) | Book "Operating System Concepts" borrowed by Marcus Tam. Due date: 2026-12-16 07:11:56 | PASS |

#### Reservations (22/22 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| RS01 | Reserve a borrowed book (M013, 1002) | `4 → 1 → M013 → 1002 → 0 → 0` | Reservation created | Reservation created for Book ID 1002 by Member "M013". | PASS |
| RS02 | Reserve a book that is available (1006) | `4 → 1 → M013 → 1006 → 0 → 0` | Rejected: book is available | Error: Could not reserve book (book may be available or already reserved by this member). | PASS |
| RS03 | Reserve the same book twice with the same member | `4 → 1 → M013 → 1002 → 1 → M013 → 1002 → 0 → 0` | First succeeds, second rejected | Reservation created for Book ID 1002 by Member "M013".<br>Error: Could not reserve book (book may be available or already reserved by this member). | PASS |
| RS04 | Reserve with a member that does not exist | `4 → 1 → M999 → 1002 → 0 → 0` | Error: member not found | Error: Member ID "M999" not found. | PASS |
| RS05 | Reserve a book that does not exist | `4 → 1 → M013 → 9999 → 0 → 0` | Error: book not found | Error: Book ID 9999 not found. | PASS |
| RS06 | Cancel a waiting reservation (M012, 1003) | `4 → 2 → M012 → 1003 → 0 → 0` | Reservation cancelled successfully. | Reservation cancelled successfully. | PASS |
| RS07 | Cancel a reservation that does not exist | `4 → 2 → M013 → 1003 → 0 → 0` | Error: no active reservation | Error: No active reservation found for this member and book. | PASS |
| RS08 | Cancel, then reserve again | `4 → 1 → M013 → 1002 → 2 → M013 → 1002 → 1 → M013 → 1002 → 0 → 0` | Reservation created twice, cancelled once | Reservation created for Book ID 1002 by Member "M013".<br>Reservation cancelled successfully. | PASS |
| RS09 | Returning a book makes the first waiting member READY (FIFO) | `3 → 2 → M002 → 1003 → 0 → 4 → 5 → 0 → 0` | M012 (first in queue) becomes READY_FOR_PICKUP; M008 stays WAITING | Member: M012 \| Book ID: 1003 \| Status: READY_FOR_PICKUP \| Reserved: 2026-11-19 14:53:20 \| Pickup Deadline: 2026-12-05 07:11:56<br>Member: M008 \| Book ID: 1003 \| Status: WAITING \| Reserved: 2026-11-20 04:46:40 \| Pickup Deadline: N/A | PASS |
| RS10 | A member who is not first in the queue cannot collect | `3 → 2 → M002 → 1003 → 0 → 4 → 3 → M008 → 1003 → 0 → 0` | Error: not ready for pickup | Error: Reservation is not ready for pickup or does not exist. | PASS |
| RS11 | Collect while the reservation is still WAITING | `4 → 3 → M012 → 1003 → 0 → 0` | Error: not ready for pickup | Error: Reservation is not ready for pickup or does not exist. | PASS |
| RS12 | Reserve, return, then collect (full life cycle) | `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 3 → M013 → 1002 → 0 → 2 → 5 → M013 → 0 → 0` | Collect succeeds and prints a due date 14 days ahead; member now holds 1002 | **Round 1 (before the fix):**<br>Collect check: PASS: the reserved book was collected and the member holds it<br>Due-date check: FAIL: program printed "Reserved book collected successfully. Due date: N/A"<br>**Round 2 (after the fix):**<br>Reserved book collected successfully. Due date: 2026-12-16 07:11:56<br>- Book ID: 1002 (Clean Code: A Handbook of Agile Software Craftsmanship) | Round 1: **FAIL**<br>Round 2: PASS |
| RS13 | Pickup deadline is 3 days after the book becomes ready | `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 5 → 0 → 0` | Deadline = ready time + 3 days (within 2 minutes) | Member: M013 \| Book ID: 1002 \| Status: READY_FOR_PICKUP \| Reserved: 2026-12-02 07:11:56 \| Pickup Deadline: 2026-12-05 07:11:56 | PASS |
| RS14 | Cancelling a READY reservation promotes the next waiting member | `4 → 2 → M005 → 1004 → 5 → 0 → 0` | M005 CANCELLED; M013 becomes READY_FOR_PICKUP | Reservation cancelled successfully.<br>Member: M005 \| Book ID: 1004 \| Status: CANCELLED \| Reserved: 2026-12-02 05:48:35 \| Pickup Deadline: 2026-12-04 07:11:55<br>Member: M013 \| Book ID: 1004 \| Status: READY_FOR_PICKUP \| Reserved: 2026-12-02 06:05:15 \| Pickup Deadline: 2026-12-05 07:11:56 | PASS |
| RS15 | Expiry boundary at load: deadline 1 s ago expires, deadline in 1 h stays READY | `4 → 5 → 0 → 0` | M002 EXPIRED; M005 READY_FOR_PICKUP | Member: M002 \| Book ID: 1001 \| Status: EXPIRED \| Reserved: 2026-12-02 04:41:55 \| Pickup Deadline: 2026-12-02 07:11:54<br>Member: M005 \| Book ID: 1004 \| Status: READY_FOR_PICKUP \| Reserved: 2026-12-02 04:41:55 \| Pickup Deadline: 2026-12-02 08:11:55 | PASS |
| RS16 | Collect after the pickup deadline has passed | `4 → 3 → M002 → 1001 → 0 → 0` | Rejected: not ready for pickup (reservation expired) | Error: Reservation is not ready for pickup or does not exist. | PASS |
| RS17 | Run 'Check & Expire Overdue Reservations' | `4 → 4 → 0 → 0` | Confirmation message | Checked and updated expired reservations. | PASS |
| RS18 | Display reservations when there are none | `4 → 5 → 0 → 0` | No reservations found. | No reservations found. | PASS |
| RS19 | An expired ready hold is passed to the next waiting member *(added in Round 2)* | `4 → 5 → 0 → 0` | M002 EXPIRED; M013 (next in queue) becomes READY_FOR_PICKUP | Member: M002 \| Book ID: 1001 \| Status: EXPIRED \| Reserved: 2026-12-02 04:41:55 \| Pickup Deadline: 2026-12-02 07:11:54<br>Member: M013 \| Book ID: 1001 \| Status: READY_FOR_PICKUP \| Reserved: 2026-12-02 04:58:35 \| Pickup Deadline: 2026-12-05 07:11:56 | PASS |
| RS20 | An expired ready hold with nobody waiting releases the book *(added in Round 2)* | `1 → 5 → 0 → 0` | Book 1004 is available again | ID: 1004 \| Title: Design Patterns: Elements of Reusable Object-Oriented Software \| Author: Erich Gamma | PASS |
| RS21 | After collecting a reservation the session record shows real borrow and due dates *(added in Round 2)* | `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 3 → M013 → 1002 → 0 → 3 → 3 → 0 → 0` | Record for M013 / 1002 shows a borrow date and a due date (no N/A) | Member: M013 \| Book ID: 1002 \| Borrowed: 2026-12-02 07:11:56 \| Due: 2026-12-16 07:11:56 \| Returned: N/A | PASS |
| RS22 | A book collected from a reservation can be returned and then borrowed by another member *(added in Round 2)* | `4 → 1 → M013 → 1002 → 0 → 3 → 2 → M001 → 1002 → 0 → 4 → 3 → M013 → 1002 → 0 → 3 → 2 → M013 → 1002 → 1 → M002 → 1002 → 0 → 0` | Return succeeds; the next member can borrow the book | Book "Clean Code: A Handbook of Agile Software Craftsmanship" returned successfully.<br>Book "Clean Code: A Handbook of Agile Software Craftsmanship" borrowed by Bob Chan. Due date: 2026-12-16 07:11:56 | PASS |

#### Menu input validation (14/14 passed)

| ID | Test case | Input sequence | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| IV01 | Main menu: letters instead of a number | `abc → 0` | Invalid input message; menu shown again | Invalid input. Please enter a valid integer. | PASS |
| IV02 | Main menu: out-of-range number (9) | `9 → 0` | Invalid option. Please select 0-5. | Invalid option. Please select 0-5. | PASS |
| IV03 | Main menu: negative number (-1) | `-1 → 0` | Invalid option. Please select 0-5. | Invalid option. Please select 0-5. | PASS |
| IV04 | Main menu: decimal number (1.5) | `1.5 → 0` | Invalid input message | Invalid input. Please enter a valid integer. | PASS |
| IV05 | Main menu: number followed by text (1abc) | `1abc → 0` | Invalid input message | Invalid input. Please enter a valid integer. | PASS |
| IV06 | Main menu: empty line | `⏎ → 0` | Invalid input message | Invalid input. Please enter a valid integer. | PASS |
| IV07 | Main menu: number too large for an int (99999999999) | `99999999999 → 0` | Invalid input message | Invalid input. Please enter a valid integer. | PASS |
| IV08 | Main menu: number with surrounding spaces ( 2 ) | `" 2 " → 4 → 0 → 0` | Accepted as option 2 (Member Management); member list can be displayed | --- All Members (15) --- | PASS |
| IV09 | Main menu: a 10,000-character line | `x×10000 → 0` | Invalid input message; program keeps running | Invalid input. Please enter a valid integer.<br>Goodbye! | PASS |
| IV10 | Member menu: invalid option (9) | `2 → 9 → 0 → 0` | Invalid option. Please select 0-5. | Invalid option. Please select 0-5. | PASS |
| IV11 | Borrow menu: invalid option (9) | `3 → 9 → 0 → 0` | Invalid option. Please select 0-3. | Invalid option. Please select 0-3. | PASS |
| IV12 | Input stream ends (Ctrl+D) at the main menu | `Ctrl+D (nothing else typed)` | No endless loop; data saved and program exits | All library data saved successfully.<br>Goodbye! | PASS |
| IV13 | Input stream ends (Ctrl+D) inside the member menu | `2 → Ctrl+D` | No endless loop; program leaves the menu, saves and exits | Goodbye! | PASS |
| IV14 | Save & Exit writes the data files | `0` | Message shown; the three data files exist | All library data saved successfully.<br>File check: Books.txt, Members.txt and Reservations.txt exist after exit | PASS |

---

## 3. How boundary conditions, invalid inputs and file persistence were verified

### 3.1 Boundary conditions

A boundary test uses the smallest, largest or just-inside and just-outside values of an input.

| Boundary | What was tried | Tests |
|---|---|---|
| Book ID limits | `0` (cancels the action), negative number, number too large for an `int` (99999999999) | BK03, BK04, BK06, IV07 |
| Member ID length and format | only `M` (too short), `M12a`, lower-case `m017`, spaces around a valid ID | MM04, MM05, MM06, MM12 |
| Text length | name with 500 characters, menu input of 10,000 characters | MM13, IV09 |
| Empty and blank text | empty line, line of only spaces, name with leading and trailing spaces | MM08, MM09, MM11, IV06 |
| Menu number range | option 9 (too high), -1 (too low), 0 (exit), ` 2 ` (spaces around a valid number) | IV02, IV03, IV08, IV10, IV11 |
| Collection sizes | 0 members, 0 reservations, 0 books and members (first run) | MM17, RS18, FL03 |
| Time boundaries | reservation deadline 1 second ago (expired) against 1 hour ahead (still valid); due date exactly 14 days ahead; pickup deadline exactly 3 days ahead | RS15, RS16, RS19, RS20, BR11, RS13, TC-V28, TC-V34, TC-V35 |
| End of input | input stream closed at the main menu and inside a sub-menu | IV12, IV13 |

### 3.2 Invalid inputs

An invalid-input test passes only if the program prints a clear message, leaves the data unchanged and keeps running.

- **Wrong type of input in menus:** letters, decimals, numbers followed by text, empty lines (IV01, IV04, IV05, IV06, BK05).
- **Wrong menu choice:** options outside the menu range (IV02, IV03, IV10, IV11).
- **Wrong format:** member IDs that do not follow the `M` + digits rule (MM03 to MM06).
- **Characters that would damage the data files:** the `|` separator in names and titles is rejected and the user is asked again (MM07, MM20, BK07).
- **Things that do not exist:** unknown member or book IDs when viewing, updating, removing, borrowing, returning, reserving or cancelling (MM15, MM19, MM23, BK10, BR03, BR04, RS04, RS05, RS07).
- **Actions the rules forbid:** duplicate member or book ID, deleting a member with a loan, deleting a borrowed book, borrowing an unavailable book, reserving an available book, duplicate reservations, collecting a reservation that is not ready (MM02, MM22, MM28, MM29, BK02, BK09, BR02, RS02, RS03, RS10, RS11, RS16).
- **No endless loop:** closing the input stream (Ctrl+D) at the main menu and inside the member menu makes the program save and exit (IV12, IV13). Other prompts were not tested for this.

### 3.3 File persistence

Persistence was verified in four ways.

1. **Save and reload.** For each kind of data, a test changes it, exits (which saves), starts the program again and checks the result both on screen and in the data file (FP01 to FP07, FP11, FP13). This covers registering, updating and removing members, adding books, borrowing, returning, and creating and collecting reservations.
2. **Round trip and special characters.** Starting and exiting a second time with no changes leaves all three files byte-for-byte identical to the first save (FP10). A title containing a backslash, colon, comma, ampersand and apostrophe is identical after save and reload (FP08). An escaped `|` in a data file is read back correctly (FL11).
3. **Damaged or missing files.** The program is started with missing files, malformed lines, bad numbers, an unknown status code, duplicate IDs, a reservation for a member that does not exist, Windows line endings and blank lines (FL02 to FL10). In each case the good data still loads and the program does not crash. Bad lines are skipped with a warning, and Windows line endings and blank lines are accepted silently.
4. **Save errors.** When a data file cannot be written, the program must say so instead of claiming success (FP12, added in Round 2).

---

## 4. Defects found, how they were fixed, and known limitations

### 4.1 Defects found by testing (Round 1)

| ID | Failing tests | Description | Impact | Status |
|---|---|---|---|---|
| DEF-01 | MM26 | A member who borrowed and returned a book in the same program run cannot be removed. `Library::removeMember` refuses because the member is still referenced by an entry in the session borrow records, even though the book was returned and the member has no loans. | The rule is *reject deletion of members with outstanding loans*. This member has none, so removal should succeed. Workaround: save, restart the program, then remove the member (the session records are not saved, so the block disappears). This was confirmed by test. | Fixed in Round 2 (section 4.2) |
| DEF-02 | RS12, FP11 | Collecting a reserved book printed `Due date: N/A`, and the entry added to the session borrow records showed `Borrowed: N/A, Due: N/A`. The collection itself worked: the member got the book and the reservation became COLLECTED. Cause: `ReservationManager::collect` already creates the loan record with the real due date, then `Library::collectReservation` created a second record for the same loan. The second record is refused as a duplicate, so it has no dates, and that empty record was the one that was printed and stored. | The user was not told the due date of a collected reservation, and the session record list contained a record without dates. | Fixed in Round 2 (section 4.2) |

Note: MM25 passed in Round 1, because that member's loan was loaded from the data file and returned without a new session record. DEF-01 only appeared when the loan was made in the same run.

### 4.2 How the defects were fixed and what was checked afterwards (Round 2)

| Defect | Change in the code | Evidence from the tests |
|---|---|---|
| DEF-01 | `Library::removeMember` now only refuses when the member has a borrow record that is not yet returned. When a member is removed, that member's finished records are also deleted from the session list, so no record is left pointing to a deleted member. | MM26 now passes. MM27 (new) shows the session list is empty after the removal. MM28 and MM29 (new) show a member with an unreturned loan is still rejected. |
| DEF-02 | `Library::collectReservation` now uses the loan record that `ReservationManager::collect` already created, prints its due date, and no longer creates a second record. | RS12 and FP11 now pass: the due date printed is 14 days ahead. RS21 (new) shows the session record has real borrow and due dates. RS22 (new) shows the collected book can be returned and borrowed by someone else. |

Two more improvements were made in the same update. Both have tests that fail on the Round 1 code and pass on the Round 2 code:

- **Save errors are reported.** `FileManager::saveBooks`, `saveMembers` and `saveReservations` now return `true` or `false`, and `Library::saveAllData` prints `Error: Failed to save one or more library data files.` when a write fails. Before, it always printed `All library data saved successfully.` (test FP12).
- **Expired pickup holds are handed on.** `ReservationManager::expireReservations` now gives an expired hold to the next waiting member, or makes the book available again when nobody is waiting. Before, the expired hold only changed its own status and the book stayed unavailable (system tests RS19 and RS20, unit tests TC-V34 and TC-V35).

**Checks that nothing else broke after the edits.**

- **Extra scenarios around the edited code.** Six tests were added: a collected book is returned and borrowed again (RS22); a member holding a collected book cannot be removed (MM29); a member is removed after collect and return and the lists still work (MM30); removing a member whose ready hold has someone waiting passes the book on (MM31); removing one with nobody waiting frees the book (MM32); and the removal is still there after a restart (FP13).
- **Memory checks.** The program and both unit test programs were rebuilt with AddressSanitizer and UndefinedBehaviorSanitizer, which stop the program when it uses memory after it was deleted or goes out of range. The two unit test programs (41 and 54 tests) and all 118 system tests ran with no errors. This matters because the fix for DEF-01 deletes records that hold pointers to a member.
- **Do the new tests detect the old behaviour?** The full suite was also run against the Round 1 code. 10 system tests fail there (FP11, FP12, FP13, MM26, MM27, MM30, RS12, RS19, RS20, RS21), which are the 3 original failures and 7 of the 14 tests added in Round 2. The other 7 (BK14, BK15, MM28, MM29, MM31, MM32, RS22) pass on both versions: they protect rules that were already correct or document current behaviour. TC-V34 and TC-V35 also fail on the Round 1 code. On the Round 2 code every test passes.

### 4.3 Known limitations

- **Removing books** is cautious by design. removeBook refuses when a borrow record or a reservation record still refers to the book. For a book that is borrowed or has an active reservation (waiting or ready for pickup) this is the correct rule, because someone is going to use the book. The same refusal also applies to finished records: a borrow that was already returned in the current run (BK14), or a reservation that was cancelled, collected or expired (BK15). This is a design choice made to avoid records pointing to a deleted book. It is not a defect, because no requirement says otherwise and nothing breaks. On the sample data it affects only book 1001, which has an old reservation record. The tests BK14 and BK15 record the current behaviour. If the rule is ever relaxed so that only active reservations block removal, they will need to be updated.
- **Stale loan records inside `ReservationManager`.** The reservation manager keeps its own list of collected loans. When a member is removed, those entries still point to the deleted member. The list is only read right after a new collection (the newest entry), so no test or memory check found a problem. This is a point to watch if the code is extended, not a defect found by testing.
- Loan dates and the borrow and return history exist only while the program runs. Only the borrowed book IDs, book availability and reservations are saved, so due dates are not restored after a restart. The README states this design. The persistence tests therefore check IDs, availability and reservation status, not dates.
- All results were produced on one Linux machine (Ubuntu 24.04, g++ 13.3).
---

## 5. How to reproduce the tests

`run_system_tests.py` is in the repository root. The two C++ test programs are in the `test/` folder. From the repository root:

```bash
make clean && make

# system tests (needs Python 3); prints PASS or FAIL for every test
python3 run_system_tests.py .

# unit tests for borrowing and reservations
g++ -std=c++17 -I. test/test_borrow_reservation.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp -o test_runner
./test_runner

# unit tests for the member operations
g++ -std=c++11 -Wall -I. test/test_member_management.cpp Library.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp FileManager.cpp -o test_member_management
./test_member_management

# optional memory check: rebuild with sanitizers, then run the system tests on that build
g++ -std=c++11 -g -fsanitize=address,undefined -o library_system main.cpp Library.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp FileManager.cpp
python3 run_system_tests.py .
```

The system test driver copies the data files into a temporary folder for every test, so running it never changes your own `Books.txt`, `Members.txt` or `Reservations.txt`.
