#include "BorrowReturn.h"

#include <string>

namespace {
const time_t LOAN_DURATION_SECONDS = 14 * 24 * 60 * 60;
}


BorrowReturn_record::BorrowReturn_record(Member* record_member, Book* record_book)
    : member(record_member),
      book(record_book),
      borrow_date(0),
      due_date(0),
      return_date(0) {}

bool BorrowReturn_record::borrow() {
    if (member == nullptr || book == nullptr ||
        (borrow_date != 0 && return_date == 0) || !book->is_available()) {
        return false;
    }

    for (const std::string& borrowed_id : member->getBorrowedBooks()) {
        if (borrowed_id == std::to_string(book->get_id())) {
            return false;
        }
    }

    borrow_date = std::time(nullptr);
    due_date = borrow_date + LOAN_DURATION_SECONDS;
    return_date = 0;
    book->set_available(false);
    member->borrowBook(std::to_string(book->get_id()));
    return true;
}

bool BorrowReturn_record::return_book() {
    if (member == nullptr || book == nullptr || borrow_date == 0 || return_date != 0) {
        return false;
    }

    return_date = std::time(nullptr);
    member->returnBook(std::to_string(book->get_id()));
    book->set_available(true);

    return true;
}

time_t BorrowReturn_record::getBorrowDate() const {
    return borrow_date;
}

time_t BorrowReturn_record::getDueDate() const {
    return due_date;
}

time_t BorrowReturn_record::getReturnDate() const {
    return return_date;
}

Member* BorrowReturn_record::getMember() const {
    return member;
}

Book* BorrowReturn_record::getBook() const {
    return book;
}
