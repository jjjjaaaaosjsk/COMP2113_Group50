#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "FileManager.h"
#include "Book.h"
#include "Member.h"
#include "BorrowReturn.h"
using namespace std;

FileManager::FileManager(const string& bFile, const string& mFile)
    : bookFile(bFile), memberFile(mFile) {}


/////////////
// loadBooks()
vector<unique_ptr<Book>> FileManager::loadBooks() const {
    vector<unique_ptr<Book>> loadedBooks;
    ifstream bookdatain(bookFile);

    if (bookdatain.fail()) {
        cerr << "Error in " << bookFile << " opening!" << endl;
        return loadedBooks;
    }

    string book_txt_line;
    int lineNum = 0;
    while (getline(bookdatain, book_txt_line)) {
        lineNum++;
        if (!book_txt_line.empty() && book_txt_line.back() == '\r') {
            book_txt_line.pop_back();
        }

        if (book_txt_line.empty()) continue;

        stringstream ss(book_txt_line);
        string bookid, title, author, available, queuestr;

        if (!getline(ss, bookid, '|') ||
            !getline(ss, title, '|') ||
            !getline(ss, author, '|') ||
            !getline(ss, available, '|')) {
            cerr << "Error: skipping the incorrect data in line " << lineNum << "!" << endl;
            continue;
        }
        getline(ss, queuestr, '|');

        try {
            int id = stoi(bookid);
            bool isAvailable = (available == "1");
            unique_ptr<Book> newBook(new Book(id, title, author));
            newBook->set_available(isAvailable);

            if (!queuestr.empty()) {
                stringstream queueStream(queuestr);
                string memberId;
                while (getline(queueStream, memberId, ',')) {
                    if (!memberId.empty()) {
                        // TODO: wait person 1 or 3 to implement the addReservation function
                        // newBook->addReservation(memberId);
                    }
                }
            }
            loadedBooks.push_back(move(newBook));
        } catch (const exception& e) {
            cerr << "Warning: Invalid book ID '" << bookid
                 << "' (" << e.what() << "). Skipping line." << endl;
            continue;
        }
    }
    bookdatain.close();
    return loadedBooks;
}


/////////////
// saveBooks()
void FileManager::saveBooks(const vector<unique_ptr<Book>>& books) const {
    ofstream bookdataout(bookFile);

    if (bookdataout.fail()) {
        cerr << "Error in " << bookFile << " opening for writing!" << endl;
        return;
    }

    for (const auto& book : books) {
        if (!book) continue;

        bookdataout << book->get_id() << "|"
                    << book->get_title() << "|"
                    << book->get_author() << "|"
                    << (book->is_available() ? "1" : "0") << "|";

        // TODO: Wait for Person 1/3 to finalize reservation ownership.
        // If reservations are stored inside Book, output comma-separated member IDs here.

        bookdataout << "\n";
    }
    bookdataout.close();
}



///////////////
// loadMembers()
vector<unique_ptr<Member>> FileManager::loadMembers() const {
    vector<unique_ptr<Member>> loadedMembers;
    ifstream memberdatain(memberFile);

    if (memberdatain.fail()) {
        cerr << "Error in " << memberFile << " opening!" << endl;
        return loadedMembers;
    }

    string member_txt_line;
    int lineNum = 0;

    while (getline(memberdatain, member_txt_line)) {
        lineNum++;

        if (!member_txt_line.empty() && member_txt_line.back() == '\r') {
            member_txt_line.pop_back();
        }
        if (member_txt_line.empty()) continue;

        stringstream ss(member_txt_line);
        string memberId, name, borrowedStr;

        if (!getline(ss, memberId, '|') ||
            !getline(ss, name, '|') ||
            memberId.empty() || name.empty()) {
            cerr << "Warning: Skipping malformed member record on line " << lineNum << endl;
            continue;
        }

        getline(ss, borrowedStr, '|');

        unique_ptr<Member> newMember(new Member(memberId, name));

        if (!borrowedStr.empty()) {
            stringstream bookStream(borrowedStr);
            string bookId;
            while (getline(bookStream, bookId, ',')) {
                if (!bookId.empty()) {
                    newMember->borrowBook(bookId);
                }
            }
        }

        loadedMembers.push_back(move(newMember));
    }
    memberdatain.close();
    return loadedMembers;
}




///////////////
// saveMembers() 
void FileManager::saveMembers(const vector<unique_ptr<Member>>& members) const {
    ofstream memberdataout(memberFile);

    if (memberdataout.fail()) {
        cerr << "Error in " << memberFile << " opening for writing!" << endl;
        return;
    }

    for (const auto& member : members) {
        if (!member) continue;

        memberdataout << member->getMemberID() << "|"
                      << member->getName() << "|";

        const vector<string>& borrowed = member->getBorrowedBooks();
        for (size_t i = 0; i < borrowed.size(); ++i) {
            if (i > 0) {
                memberdataout << ",";
            }
            memberdataout << borrowed[i];
        }
        memberdataout << "|\n";
    }

    memberdataout.close();
}

/////////
