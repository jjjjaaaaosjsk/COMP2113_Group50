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
            if (reservation.getStatus() != ReservationStatus::READY_FOR_PICKUP) {
                continue;
            }

            // A reserved book is held as unavailable until its owner collects it.
            // Make it borrowable only for the transaction; borrow() marks it
            // unavailable again after a successful borrow.
            book->set_available(true);
            BorrowReturn_record record(member, book);
            if (!record.borrow()) {
                book->set_available(false);
                return false;
            }

            if (!reservation.collect()) {
                book->set_available(true);
                member->returnBook(std::to_string(book->get_id()));
                return false;
            }

            borrowRecords.push_back(record);
            return true;
        }
    }

    return false;
}

// Purpose: Expire overdue READY_FOR_PICKUP holds, promote the next WAITING
//          member for each affected book, or mark the book available if none.
// Inputs: None.
// Output: Updates reservation statuses and book availability flags.
void ReservationManager::expireReservations() {
    std::vector<Book*> booksToRelease;

    for (Reservation& reservation : reservations) {
        bool wasReady = (reservation.getStatus() == ReservationStatus::READY_FOR_PICKUP);
        reservation.expireIfNeeded();
        if (wasReady &&
            reservation.getStatus() == ReservationStatus::EXPIRED &&
            reservation.getBook() != nullptr) {
            booksToRelease.push_back(reservation.getBook());
        }
    }

    for (std::size_t i = 0; i < booksToRelease.size(); ++i) {
        Book* book = booksToRelease[i];
        bool promoted = false;

        for (Reservation& waitingReservation : reservations) {
            if (waitingReservation.getBook() == book &&
                waitingReservation.getStatus() == ReservationStatus::WAITING) {
                waitingReservation.markReady();
                book->set_available(false);
                promoted = true;
                break;
            }
        }

        if (!promoted) {
            book->set_available(true);
        }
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

void ReservationManager::removeReservationsByMember(Member* member) {
    if (member == nullptr) {
        return;
    }

    std::vector<Book*> booksToRelease;

    for (std::vector<Reservation>::iterator it = reservations.begin(); it != reservations.end(); ) {
        if (it->getMember() == member) {
            if (it->getStatus() == ReservationStatus::READY_FOR_PICKUP && it->getBook() != nullptr) {
                booksToRelease.push_back(it->getBook());
            }
            it = reservations.erase(it);
        } else {
            ++it;
        }
    }

    for (std::size_t i = 0; i < booksToRelease.size(); ++i) {
        bookReturned(booksToRelease[i]);
    }
}
