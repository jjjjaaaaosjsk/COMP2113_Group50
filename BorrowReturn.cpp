#include "BorrowReturn.h"

Reservation::Reservation(Member* reservation_member, Book* reservation_book) {
    // TODO: Store the member and book, set the reservation date, and activate it.
}

bool Reservation::cancel() {
    // TODO: Cancel this reservation if it is active.
    return false;
}

bool Reservation::isActive() const {
    // TODO: Return whether this reservation is active.
    return false;
}

Member* Reservation::getMember() const {
    // TODO: Return the associated member.
    return nullptr;
}

Book* Reservation::getBook() const {
    // TODO: Return the associated book.
    return nullptr;
}

time_t Reservation::getReservationDate() const {
    // TODO: Return the reservation date.
    return 0;
}


BorrowReturn_record::BorrowReturn_record(Member* record_member, Book* record_book) {
    // TODO: Store the member and book and initialise all record fields.
}

bool BorrowReturn_record::borrow() {
    // TODO: Implement borrowing.
    return false;
}

bool BorrowReturn_record::return_book() {
    // TODO: Implement returning.
    return false;
}

bool BorrowReturn_record::reserve() {
    // TODO: Implement reservation creation.
    return false;
}

bool BorrowReturn_record::cancel_reservation(Member* reservation_member) {
    // TODO: Find and cancel the member's reservation.
    return false;
}

bool BorrowReturn_record::isReservedBy(Member* reservation_member) const {
    // TODO: Check whether reservation_member has an active reservation.
    return false;
}

bool BorrowReturn_record::hasReservations() const {
    // TODO: Check whether at least one active reservation exists.
    return false;
}

Reservation* BorrowReturn_record::getNextReservation() {
    // TODO: Return the first active reservation without removing it.
    return nullptr;
}

void BorrowReturn_record::popNextReservation() {
    // TODO: Remove the first active reservation.
}

bool BorrowReturn_record::isReturned() const {
    // TODO: Return whether this borrow record has been returned.
    return false;
}

time_t BorrowReturn_record::getBorrowDate() const {
    // TODO: Return the borrow date.
    return 0;
}

time_t BorrowReturn_record::getDueDate() const {
    // TODO: Return the due date.
    return 0;
}

time_t BorrowReturn_record::getReturnDate() const {
    // TODO: Return the return date.
    return 0;
}

Member* BorrowReturn_record::getMember() const {
    // TODO: Return the associated member.
    return nullptr;
}

Book* BorrowReturn_record::getBook() const {
    // TODO: Return the associated book.
    return nullptr;
}
