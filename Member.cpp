#include "Member.h"

Member::Member() {}

const vector<string>& Member::getBorrowedBooks() const
{
    return borrowedBooks;
}

Member::Member(string id, string name)
{
    memberID = id;
    this->name = name;
}

string Member::getMemberID() const
{
    return memberID;
}

string Member::getName() const
{
    return name;
}

void Member::setName(string name)
{
    this->name = name;
}

void Member::borrowBook(string bookID)
{
    borrowedBooks.push_back(bookID);
}

void Member::returnBook(string bookID)
{
    for (std::size_t i = 0; i < borrowedBooks.size(); i++)
    {
        if (borrowedBooks[i] == bookID)
        {
            borrowedBooks.erase(borrowedBooks.begin() + i);
            break;
        }
    }
}

bool Member::hasBorrowedBooks() const
{
    return !borrowedBooks.empty();
}
