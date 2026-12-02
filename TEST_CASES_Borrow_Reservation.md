# Borrowing and Reservation Test Cases (Person 3)

Build and run:

```bash
g++ -std=c++17 -I. -o test_runner test/test_borrow_reservation.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp
./test_runner
```

| ID | Test case | Result |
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

**Total: 54 test cases, 54 passed, 0 failed.**

Note: results were obtained against the current repository files, including the current Member.h and Member.cpp (borrowBook/returnBook return bool). TC-V34 and TC-V35 were added after the expiry hand-over fix in ReservationManager::expireReservations.
