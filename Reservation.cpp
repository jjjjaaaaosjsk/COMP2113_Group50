#include "Reservation.h"

namespace {
const time_t PICKUP_TIME = 3 * 24 * 60 * 60;
}

Reservation::Reservation(Member* reservationMember, Book* reservationBook)
    : member(reservationMember),
      book(reservationBook),
      reservationDate(std::time(nullptr)),
      pickupDeadline(0),
      status(ReservationStatus::WAITING) {}

Reservation::Reservation(Member* reservationMember, Book* reservationBook,
                         time_t resDate, time_t deadline, ReservationStatus resStatus)
    : member(reservationMember),
      book(reservationBook),
      reservationDate(resDate),
      pickupDeadline(deadline),
      status(resStatus) {}

void ReservationManager::addLoadedReservation(const Reservation& reservation) {
    reservations.push_back(reservation);
}

Member* Reservation::getMember() const {
    return member;
}

Book* Reservation::getBook() const {
    return book;
}

time_t Reservation::getReservationDate() const {
    return reservationDate;
}

time_t Reservation::getPickupDeadline() const {
    return pickupDeadline;
}

ReservationStatus Reservation::getStatus() const {
    return status;
}

void Reservation::markReady() {
    time_t now = std::time(nullptr);
    pickupDeadline = now + PICKUP_TIME;
    status = ReservationStatus::READY_FOR_PICKUP;
}

bool Reservation::collect() {
    if (status != ReservationStatus::READY_FOR_PICKUP) {
        return false;
    }

    status = ReservationStatus::COLLECTED;
    return true;
}

bool Reservation::cancel() {
    if (status == ReservationStatus::COLLECTED ||
        status == ReservationStatus::CANCELLED ||
        status == ReservationStatus::EXPIRED) {
        return false;
    }

    status = ReservationStatus::CANCELLED;
    return true;
}

void Reservation::expireIfNeeded() {
    if (status == ReservationStatus::READY_FOR_PICKUP &&
        pickupDeadline != 0 && std::time(nullptr) >= pickupDeadline) {
        status = ReservationStatus::EXPIRED;
    }
}

bool ReservationManager::reserve(Member* member, Book* book) {
    if (member == nullptr || book == nullptr || book->is_available()) {
        return false;
    }

    if (hasReservation(member, book)) {
        return false;
    }

    reservations.push_back(Reservation(member, book));
    return true;
}

bool ReservationManager::cancel(Member* member, Book* book) {
    if (member == nullptr || book == nullptr) {
        return false;
    }

    for (Reservation& reservation : reservations) {
        if (reservation.getMember() == member &&
            reservation.getBook() == book) {
            bool wasReady = reservation.getStatus() == ReservationStatus::READY_FOR_PICKUP;
            if (reservation.cancel()) {
                if (wasReady) {
                    expireReservations();

                    for (Reservation& waitingReservation : reservations) {
                        if (waitingReservation.getBook() == book &&
                            waitingReservation.getStatus() == ReservationStatus::WAITING) {
                            waitingReservation.markReady();
                            book->set_available(false);
                            return true;
                        }
                    }

                    book->set_available(true);
                }
                return true;
            }
        }
    }

    return false;
}

void ReservationManager::bookReturned(Book* book) {
    if (book == nullptr) {
        return;
    }

    expireReservations();

    for (Reservation& reservation : reservations) {
        if (reservation.getBook() == book &&
            reservation.getStatus() == ReservationStatus::WAITING) {
            reservation.markReady();
            book->set_available(false);
            return;
        }
    }

    book->set_available(true);
}

bool ReservationManager::collect(Member* member, Book* book) {
    if (member == nullptr || book == nullptr) {
        return false;
    }

    expireReservations();

    for (Reservation& reservation : reservations) {
        if (reservation.getMember() == member &&
            reservation.getBook() == book) {
            if (reservation.collect()) {
                BorrowReturn_record record(member, book);
                if (!record.borrow()) {
                    reservation.markReady();
                    return false;
                }

                borrowRecords.push_back(record);
                return true;
            }
        }
    }

    return false;
}

void ReservationManager::expireReservations() {
    for (Reservation& reservation : reservations) {
        reservation.expireIfNeeded();
    }
}

bool ReservationManager::hasReservation(Member* member, Book* book) const {
    if (member == nullptr || book == nullptr) {
        return false;
    }

    for (const Reservation& reservation : reservations) {
        ReservationStatus status = reservation.getStatus();

        if (reservation.getMember() == member &&
            reservation.getBook() == book &&
            status != ReservationStatus::COLLECTED &&
            status != ReservationStatus::CANCELLED &&
            status != ReservationStatus::EXPIRED) {
            return true;
        }
    }

    return false;
}

const std::vector<Reservation>& ReservationManager::getReservations() const {
    return reservations;
}

const std::vector<BorrowReturn_record>& ReservationManager::getBorrowRecords() const {
    return borrowRecords;
}
