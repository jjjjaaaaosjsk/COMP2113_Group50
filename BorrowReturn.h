#ifndef BORROWRETURN_H
#define BORROWRETURN_H

#include "Book.h"
#include "Member.h"
#include <ctime>

class BorrowReturn_record {
private:
    Member* member;
    Book* book;
    time_t borrow_date;
    time_t due_date;
    time_t return_date;

public:
    BorrowReturn_record(Member* record_member, Book* record_book);

    bool borrow();
    bool return_book();

    time_t getBorrowDate() const;
    time_t getDueDate() const;
    time_t getReturnDate() const;

    Member* getMember() const;
    Book* getBook() const;
};

#endif