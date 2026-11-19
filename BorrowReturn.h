#ifndef BORROWRETURN_H
#define BORROWRETURN_H

#include "Book.h"
#include "Member.h"
#include <ctime>
#include <string>
#include <vector>

class Reservation {
private:
    Member* member;
    Book* book;
    time_t reservation_date;
    bool active;

public:
    Reservation(Member* reservation_member, Book* reservation_book);

    bool cancel();
    bool isActive() const;

    Member* getMember() const;
    Book* getBook() const;
    time_t getReservationDate() const;
};

class BorrowReturn_record {
private:
    Member* member;
    Book* book;
    time_t borrow_date;
    time_t due_date;
    time_t return_date;
    bool is_borrowed;
    std::vector<Reservation> reservations;

public:
    BorrowReturn_record(Member* record_member, Book* record_book);

    bool borrow();
    bool return_book();

    bool reserve();
    bool cancel_reservation(Member* reservation_member);
    bool isReservedBy(Member* reservation_member) const;
    bool hasReservations() const;
    Reservation* getNextReservation();
    void popNextReservation();

    bool isReturned() const;
    time_t getBorrowDate() const;
    time_t getDueDate() const;
    time_t getReturnDate() const;

    Member* getMember() const;
    Book* getBook() const;
};

#endif