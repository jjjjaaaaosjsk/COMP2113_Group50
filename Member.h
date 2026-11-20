#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>

using namespace std;

class Member {
private:
    string memberID;
    string name;
    vector<string> borrowedBooks;

public:
    const vector<string>& getBorrowedBooks() const;
    Member();
    Member(string id, string name);

    string getMemberID() const;
    string getName() const;

    void setName(string name);

    void borrowBook(string bookID);
    void returnBook(string bookID);

    bool hasBorrowedBooks() const;
};

#endif
