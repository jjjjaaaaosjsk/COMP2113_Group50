#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "FileManager.h"
#include "Book.h"
#include "Member.h"
#include "Reservation.h"
using namespace std;

namespace {
void stripCR(string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

Book* findBookById(const vector<unique_ptr<Book>>& books, int bookId) {
    for (const auto& book : books) {
        if (book && book->get_id() == bookId) {
            return book.get();
        }
    }
    return nullptr;
}

Member* findMemberById(const vector<unique_ptr<Member>>& members, const string& memberId) {
    for (const auto& member : members) {
        if (member && member->getMemberID() == memberId) {
            return member.get();
        }
    }
    return nullptr;
}
}

FileManager::FileManager(const string& bFile, const string& mFile, const string& rFile)
    : bookFile(bFile), memberFile(mFile), reservationFile(rFile) {}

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
        stripCR(book_txt_line);
        if (book_txt_line.empty()) continue;

        stringstream ss(book_txt_line);
        string bookid, title, author, available;

        if (!getline(ss, bookid, '|') ||
            !getline(ss, title, '|') ||
            !getline(ss, author, '|') ||
            !getline(ss, available, '|')) {
            cerr << "Error: skipping the incorrect data in line " << lineNum << "!" << endl;
            continue;
        }

        try {
            int id = stoi(bookid);
            bool isAvailable = (available == "1");
            unique_ptr<Book> newBook(new Book(id, title, author));
            newBook->set_available(isAvailable);
            loadedBooks.push_back(move(newBook));
        } catch (const exception& e) {
            cerr << "Warning: Invalid book ID '" << bookid
                 << "' (" << e.what() << "). Skipping line." << endl;
            continue;
        }
    }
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
                    << (book->is_available() ? "1" : "0") << "|\n";
    }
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
        stripCR(member_txt_line);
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
}

/////////////////////
// loadReservations()
void FileManager::loadReservations(ReservationManager& reservationManager,
                                   const vector<unique_ptr<Book>>& books,
                                   const vector<unique_ptr<Member>>& members) const {
    ifstream resdatain(reservationFile);

    if (resdatain.fail()) {
        cerr << "Error in " << reservationFile << " opening!" << endl;
        return;
    }

    string res_txt_line;
    int lineNum = 0;

    while (getline(resdatain, res_txt_line)) {
        lineNum++;
        stripCR(res_txt_line);
        if (res_txt_line.empty()) continue;

        stringstream ss(res_txt_line);
        string memberId, bookIdStr, resDateStr, deadlineStr, statusStr;

        if (!getline(ss, memberId, '|') ||
            !getline(ss, bookIdStr, '|') ||
            !getline(ss, resDateStr, '|') ||
            !getline(ss, deadlineStr, '|') ||
            !getline(ss, statusStr, '|')) {
            cerr << "Warning: Skipping malformed reservation record on line " << lineNum << endl;
            continue;
        }

        try {
            int bookId = stoi(bookIdStr);
            time_t resDate = static_cast<time_t>(stoll(resDateStr));
            time_t deadline = static_cast<time_t>(stoll(deadlineStr));
            int statusInt = stoi(statusStr);

            if (statusInt < static_cast<int>(ReservationStatus::WAITING) ||
                statusInt > static_cast<int>(ReservationStatus::EXPIRED)) {
                cerr << "Warning: Invalid reservation status on line " << lineNum << endl;
                continue;
            }

            Member* memberPtr = findMemberById(members, memberId);
            Book* bookPtr = findBookById(books, bookId);
            if (!memberPtr || !bookPtr) {
                cerr << "Warning: Orphaned reservation on line " << lineNum
                     << " (member or book not found). Skipping." << endl;
                continue;
            }

            ReservationStatus status = static_cast<ReservationStatus>(statusInt);

            reservationManager.addLoadedReservation(
                Reservation(memberPtr, bookPtr, resDate, deadline, status)
            );
        } catch (const exception& e) {
            cerr << "Warning: Invalid reservation data on line " << lineNum
                 << " (" << e.what() << "). Skipping." << endl;
            continue;
        }
    }

    reservationManager.expireReservations();
}

/////////////////////
// saveReservations()
void FileManager::saveReservations(const ReservationManager& reservationManager) const {
    ofstream resdataout(reservationFile);

    if (resdataout.fail()) {
        cerr << "Error in " << reservationFile << " opening for writing!" << endl;
        return;
    }

    for (const Reservation& res : reservationManager.getReservations()) {
        if (!res.getMember() || !res.getBook()) continue;

        resdataout << res.getMember()->getMemberID() << "|"
                   << res.getBook()->get_id() << "|"
                   << res.getReservationDate() << "|"
                   << res.getPickupDeadline() << "|"
                   << static_cast<int>(res.getStatus()) << "|\n";
    }
}
