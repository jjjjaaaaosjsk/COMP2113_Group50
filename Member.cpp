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

bool Member::borrowBook(string bookID)
{
    int n = borrowedBooks.size();
    for (int i = 0; i < n; i++)
    {
        if (borrowedBooks[i] == bookID)
            return false;
    }
    borrowedBooks.push_back(bookID);
    return true;
}

bool Member::returnBook(string bookID)
{
    int n = borrowedBooks.size();
    for (int i = 0; i < n; i++)
    {
        if (borrowedBooks[i] == bookID)
        {
            for (int j = i; j < n - 1; j++)
                borrowedBooks[j] = borrowedBooks[j + 1];
            borrowedBooks.pop_back();
            return true;
        }
    }
    return false;
}

bool Member::hasBorrowedBooks() const
{
    return borrowedBooks.size() > 0;
}
