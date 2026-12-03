// test_borrow_reservation.cpp - unit tests for borrowing and reservation (Person 3)
// Build: g++ -std=c++17 -I. -o test_runner test/test_borrow_reservation.cpp Book.cpp Member.cpp BorrowReturn.cpp Reservation.cpp
#include "Book.h"
#include "Member.h"
#include "BorrowReturn.h"
#include "Reservation.h"
#include <iostream>
#include <ctime>
using namespace std;

static int passed = 0, failed = 0;
#define CHECK(id, desc, cond) do { if (cond) { ++passed; cout << "[PASS] " << id << ": " << desc << endl; } \
    else { ++failed; cout << "[FAIL] " << id << ": " << desc << endl; } } while (0)

int main() {
    const time_t DAY = 24 * 60 * 60;

    // ---- Borrowing ----
    { Member m("M1", "Alice"); Book b(1, "C++ Primer", "Lippman"); BorrowReturn_record r(&m, &b);
      time_t before = time(nullptr);
      bool ok = r.borrow();
      CHECK("TC-B01", "Borrow an available book succeeds", ok);
      CHECK("TC-B02", "Book becomes unavailable after borrowing", !b.is_available());
      CHECK("TC-B03", "Book ID is added to member's borrowed list", m.getBorrowedBooks().size() == 1 && m.getBorrowedBooks()[0] == "1");
      CHECK("TC-B04", "Due date is 14 days after borrow date", r.getDueDate() - r.getBorrowDate() == 14 * DAY);
      CHECK("TC-B05", "Borrow date is the current time", r.getBorrowDate() >= before && r.getBorrowDate() <= time(nullptr));
      CHECK("TC-B06", "Borrowing the same record twice fails", !r.borrow()); }

    { Member m1("M1", "Alice"), m2("M2", "Bob"); Book b(1, "C++ Primer", "Lippman");
      BorrowReturn_record r1(&m1, &b), r2(&m2, &b);
      r1.borrow();
      CHECK("TC-B07", "Borrowing an already borrowed book by another member fails", !r2.borrow());
      CHECK("TC-B08", "Failed borrow does not change second member's list", !m2.hasBorrowedBooks()); }

    { Member m("M1", "Alice"); Book b(1, "T", "A");
      BorrowReturn_record r1(nullptr, &b), r2(&m, nullptr);
      CHECK("TC-B09", "Borrow with null member fails", !r1.borrow());
      CHECK("TC-B10", "Borrow with null book fails", !r2.borrow()); }

    { Member m("M1", "Alice"); Book b(1, "T", "A"); b.set_available(false); BorrowReturn_record r(&m, &b);
      CHECK("TC-B11", "Borrow of a book marked unavailable fails", !r.borrow()); }

    { Member m("M1", "Alice"); Book b1(1, "T1", "A"), b2(2, "T2", "B"); BorrowReturn_record r1(&m, &b1), r2(&m, &b2);
      r1.borrow(); r2.borrow();
      CHECK("TC-B12", "One member can borrow multiple different books", m.getBorrowedBooks().size() == 2); }

    // ---- Returning ----
    { Member m("M1", "Alice"); Book b(1, "T", "A"); BorrowReturn_record r(&m, &b); r.borrow();
      bool ok = r.return_book();
      CHECK("TC-R01", "Return a borrowed book succeeds", ok);
      CHECK("TC-R02", "Book becomes available after return", b.is_available());
      CHECK("TC-R03", "Book ID is removed from member's list", !m.hasBorrowedBooks());
      CHECK("TC-R04", "Return date is recorded", r.getReturnDate() != 0);
      CHECK("TC-R05", "Returning twice fails", !r.return_book());
      CHECK("TC-R06", "Book can be borrowed again by a new record after return", BorrowReturn_record(&m, &b).borrow()); }

    { Member m("M1", "Alice"); Book b(1, "T", "A"); BorrowReturn_record r(&m, &b);
      CHECK("TC-R07", "Returning a book that was never borrowed fails", !r.return_book()); }

    // ---- Reservation ----
    { ReservationManager rm; Member m("M1", "Alice"); Book b(1, "T", "A");
      CHECK("TC-V01", "Reserving an available book is rejected", !rm.reserve(&m, &b)); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow();
      CHECK("TC-V02", "Reserving a borrowed book succeeds", rm.reserve(&m2, &b));
      CHECK("TC-V03", "hasReservation returns true after reserving", rm.hasReservation(&m2, &b));
      CHECK("TC-V04", "Reservation status is WAITING", rm.getReservations()[0].getStatus() == ReservationStatus::WAITING);
      CHECK("TC-V05", "Duplicate reservation by same member is rejected", !rm.reserve(&m2, &b));
      CHECK("TC-V06", "Reserve with null member fails", !rm.reserve(nullptr, &b));
      CHECK("TC-V07", "Reserve with null book fails", !rm.reserve(&m2, nullptr)); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow(); rm.reserve(&m2, &b);
      r.return_book(); rm.bookReturned(&b);
      const Reservation& res = rm.getReservations()[0];
      CHECK("TC-V08", "Return triggers READY_FOR_PICKUP for first waiting member", res.getStatus() == ReservationStatus::READY_FOR_PICKUP);
      CHECK("TC-V09", "Book is held (unavailable) for the reserving member", !b.is_available());
      CHECK("TC-V10", "Pickup deadline is 3 days after being ready", res.getPickupDeadline() - time(nullptr) > 3 * DAY - 5 && res.getPickupDeadline() - time(nullptr) <= 3 * DAY);
      CHECK("TC-V11", "Collect by the reserving member succeeds", rm.collect(&m2, &b));
      CHECK("TC-V12", "Reservation status becomes COLLECTED", rm.getReservations()[0].getStatus() == ReservationStatus::COLLECTED);
      CHECK("TC-V13", "Collected book appears in member's borrowed list", m2.getBorrowedBooks().size() == 1);
      CHECK("TC-V14", "A borrow record is stored after collection", rm.getBorrowRecords().size() == 1);
      CHECK("TC-V15", "Book is unavailable after collection", !b.is_available()); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"), m3("M3", "Carol"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow(); rm.reserve(&m2, &b); rm.reserve(&m3, &b);
      r.return_book(); rm.bookReturned(&b);
      CHECK("TC-V16", "Queue is first-come first-served (first is READY)", rm.getReservations()[0].getStatus() == ReservationStatus::READY_FOR_PICKUP);
      CHECK("TC-V17", "Second reservation stays WAITING", rm.getReservations()[1].getStatus() == ReservationStatus::WAITING);
      CHECK("TC-V18", "Member not at front of queue cannot collect", !rm.collect(&m3, &b)); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow(); rm.reserve(&m2, &b);
      CHECK("TC-V19", "Collect while still WAITING fails", !rm.collect(&m2, &b));
      CHECK("TC-V20", "Cancel a WAITING reservation succeeds", rm.cancel(&m2, &b));
      CHECK("TC-V21", "Status becomes CANCELLED", rm.getReservations()[0].getStatus() == ReservationStatus::CANCELLED);
      CHECK("TC-V22", "Cancelling again fails", !rm.cancel(&m2, &b));
      CHECK("TC-V23", "hasReservation is false after cancellation", !rm.hasReservation(&m2, &b));
      CHECK("TC-V24", "Member can reserve again after cancelling", rm.reserve(&m2, &b)); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"), m3("M3", "Carol"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow(); rm.reserve(&m2, &b); rm.reserve(&m3, &b);
      r.return_book(); rm.bookReturned(&b);
      rm.cancel(&m2, &b);
      CHECK("TC-V25", "Cancelling a READY reservation promotes next waiting member", rm.getReservations()[1].getStatus() == ReservationStatus::READY_FOR_PICKUP);
      CHECK("TC-V26", "Book stays held for the promoted member", !b.is_available()); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow(); rm.reserve(&m2, &b);
      r.return_book(); rm.bookReturned(&b); rm.cancel(&m2, &b);
      CHECK("TC-V27", "Cancelling the only READY reservation releases the book", b.is_available()); }

    { ReservationManager rm; Member m("M1", "Alice"), n("M2", "Bob"); Book b(1, "T", "A"); b.set_available(false);
      time_t now = time(nullptr);
      rm.addLoadedReservation(Reservation(&m, &b, now - 5 * DAY, now - 1 * DAY, ReservationStatus::READY_FOR_PICKUP));
      CHECK("TC-V28", "Collect after pickup deadline fails", !rm.collect(&m, &b));
      CHECK("TC-V29", "Overdue reservation becomes EXPIRED", rm.getReservations()[0].getStatus() == ReservationStatus::EXPIRED);
      CHECK("TC-V30", "Cancel of an EXPIRED reservation fails", !rm.cancel(&m, &b)); }

    { ReservationManager rm; Member m1("M1", "Alice"), m2("M2", "Bob"); Book b(1, "T", "A");
      BorrowReturn_record r(&m1, &b); r.borrow(); rm.reserve(&m2, &b);
      r.return_book(); rm.bookReturned(&b);
      rm.removeReservationsByMember(&m2);
      CHECK("TC-V31", "Removing a member deletes their reservations", rm.getReservations().empty());
      CHECK("TC-V32", "Removing a member releases the held book", b.is_available()); }

    { ReservationManager rm; Book b(1, "T", "A"); b.set_available(false);
      rm.bookReturned(&b);
      CHECK("TC-V33", "bookReturned with no reservations makes the book available", b.is_available()); }

    { ReservationManager rm; Member a("M1", "Alice"), b("M2", "Bob"); Book bk(1, "T", "A"); bk.set_available(false);
      time_t now = time(nullptr);
      rm.addLoadedReservation(Reservation(&a, &bk, now - 5 * DAY, now - 10, ReservationStatus::READY_FOR_PICKUP));
      rm.addLoadedReservation(Reservation(&b, &bk, now - 4 * DAY, 0, ReservationStatus::WAITING));
      rm.expireReservations();
      CHECK("TC-V34", "Expired hold is passed to the next waiting member (first EXPIRED, second READY, book held)",
            rm.getReservations()[0].getStatus() == ReservationStatus::EXPIRED &&
            rm.getReservations()[1].getStatus() == ReservationStatus::READY_FOR_PICKUP && !bk.is_available()); }

    { ReservationManager rm; Member a("M1", "Alice"); Book bk(1, "T", "A"); bk.set_available(false);
      time_t now = time(nullptr);
      rm.addLoadedReservation(Reservation(&a, &bk, now - 5 * DAY, now - 10, ReservationStatus::READY_FOR_PICKUP));
      rm.expireReservations();
      CHECK("TC-V35", "Expired hold with nobody waiting releases the book (EXPIRED, book available)",
            rm.getReservations()[0].getStatus() == ReservationStatus::EXPIRED && bk.is_available()); }

    cout << "\nPassed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
