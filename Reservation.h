#ifndef RESERVATION_H
#define RESERVATION_H

#include "Book.h"
#include "BorrowReturn.h"
#include "Member.h"
#include <ctime>
#include <vector>

enum class ReservationStatus {
    WAITING,
    READY_FOR_PICKUP,
    COLLECTED,
    CANCELLED,
    EXPIRED
};

class Reservation {
private:
    Member* member;
    Book* book;
    time_t reservationDate;
    time_t pickupDeadline;
    ReservationStatus status;

public:
    Reservation(Member* reservationMember, Book* reservationBook,
            time_t resDate, time_t deadline, ReservationStatus resStatus);
    Reservation(Member* reservationMember, Book* reservationBook);

    Member* getMember() const;
    Book* getBook() const;
    time_t getReservationDate() const;
    time_t getPickupDeadline() const;
    ReservationStatus getStatus() const;

    void markReady();
    bool collect();
    bool cancel();
    void expireIfNeeded();
};

class ReservationManager {
private:
    std::vector<Reservation> reservations;
    std::vector<BorrowReturn_record> borrowRecords;

public:
    void addLoadedReservation(const Reservation& reservation);
    bool reserve(Member* member, Book* book);
    bool cancel(Member* member, Book* book);
    void removeReservationsByMember(Member* member);

    void bookReturned(Book* book);
    bool collect(Member* member, Book* book);
    void expireReservations();

    bool hasReservation(Member* member, Book* book) const;
    const std::vector<Reservation>& getReservations() const;
    const std::vector<BorrowReturn_record>& getBorrowRecords() const;
};

#endif
