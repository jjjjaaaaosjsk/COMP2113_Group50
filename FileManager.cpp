#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <utility>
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


bool isBlank(const string& str) {
    return str.find_first_not_of(" \t\r\n") == string::npos;
}

string escapeField(const string& input) {
    string escaped;
    escaped.reserve(input.size());
    for (char c : input) {
        if (c == '\\' || c == '|') {
            escaped.push_back('\\');
            escaped.push_back(c);
        } else if (c == '\n' || c == '\r') {
            escaped.push_back(' ');
        } else {
            escaped.push_back(c);
        }
    }
    return escaped;
}

vector<string> splitEscapedLine(const string& line, char delimiter = '|') {
    vector<string> fields;
    string current;
    bool escaping = false;

    for (char c : line) {
        if (escaping) {
            current.push_back(c);
            escaping = false;
        } else if (c == '\\') {
            escaping = true;
        } else if (c == delimiter) {
            fields.push_back(current);
            current.clear();
        } else {
            current.push_back(c);
        }
    }

    if (escaping) {
        current.push_back('\\');
    }
    if (!current.empty()) {
        fields.push_back(current);
    }
    return fields;
}

bool parseIntStrict(const string& str, int& out) {
    if (isBlank(str)) {
        return false;
    }
    try {
        size_t pos = 0;
        int val = stoi(str, &pos);
        if (pos != str.size()) {
            return false;
        }
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

bool parseTimeStrict(const string& str, time_t& out) {
    if (isBlank(str)) {
        return false;
    }
    try {
        size_t pos = 0;
        long long val = stoll(str, &pos);
        if (pos != str.size()) {
            return false;
        }
        out = static_cast<time_t>(val);
        return true;
    } catch (...) {
        return false;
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
} // namespace

FileManager::FileManager(const string& bFile, const string& mFile, const string& rFile)
    : bookFile(bFile), memberFile(mFile), reservationFile(rFile) {}

/////////////
// loadBooks()
// Format: BookID|Title|Author|Available|
// (Reservations are persisted independently in Reservations.txt)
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

        vector<string> fields = splitEscapedLine(book_txt_line, '|');
        if (fields.size() < 4 || isBlank(fields[1]) || isBlank(fields[2])) {
            cerr << "Warning: Skipping malformed book record on line " << lineNum << "." << endl;
            continue;
        }

        int id = 0;
        if (!parseIntStrict(fields[0], id) || id <= 0) {
            cerr << "Warning: Invalid book ID '" << fields[0]
                 << "' on line " << lineNum << ". Skipping." << endl;
            continue;
        }

        if (fields[3] != "0" && fields[3] != "1") {
            cerr << "Warning: Invalid availability flag '" << fields[3]
                 << "' on line " << lineNum << ". Skipping." << endl;
            continue;
        }

        if (findBookById(loadedBooks, id) != nullptr) {
            cerr << "Warning: Duplicate book ID " << id
                 << " on line " << lineNum << ". Skipping." << endl;
            continue;
        }

        bool isAvailable = (fields[3] == "1");
        unique_ptr<Book> newBook(new Book(id, fields[1], fields[2]));
        newBook->set_available(isAvailable);
        loadedBooks.push_back(move(newBook));
    }
    return loadedBooks;
}

/////////////
// saveBooks()
bool FileManager::saveBooks(const vector<unique_ptr<Book>>& books) const {
    ofstream bookdataout(bookFile);

    if (bookdataout.fail()) {
        cerr << "Error in " << bookFile << " opening for writing!" << endl;
        return false;
    }

    for (const auto& book : books) {
        if (!book) continue;

        bookdataout << book->get_id() << "|"
                    << escapeField(book->get_title()) << "|"
                    << escapeField(book->get_author()) << "|"
                    << (book->is_available() ? "1" : "0") << "|\n";
    }
    return bookdataout.good();
}

///////////////
// loadMembers()
// Format: MemberID|Name|BookID1,BookID2,...|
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

        vector<string> fields = splitEscapedLine(member_txt_line, '|');
        if (fields.size() < 2 || isBlank(fields[0]) || isBlank(fields[1])) {
            cerr << "Warning: Skipping malformed member record on line " << lineNum << "." << endl;
            continue;
        }

        const string& memberId = fields[0];
        const string& name = fields[1];
        string borrowedStr = (fields.size() >= 3) ? fields[2] : "";

        if (findMemberById(loadedMembers, memberId) != nullptr) {
            cerr << "Warning: Duplicate member ID '" << memberId
                 << "' on line " << lineNum << ". Skipping." << endl;
            continue;
        }

        unique_ptr<Member> newMember(new Member(memberId, name));

        if (!borrowedStr.empty()) {
            stringstream bookStream(borrowedStr);
            string bookId;
            while (getline(bookStream, bookId, ',')) {
                if (!isBlank(bookId)) {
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
bool FileManager::saveMembers(const vector<unique_ptr<Member>>& members) const {
    ofstream memberdataout(memberFile);

    if (memberdataout.fail()) {
        cerr << "Error in " << memberFile << " opening for writing!" << endl;
        return false;
    }

    for (const auto& member : members) {
        if (!member) continue;

        memberdataout << escapeField(member->getMemberID()) << "|"
                      << escapeField(member->getName()) << "|";

        const vector<string>& borrowed = member->getBorrowedBooks();
        for (size_t i = 0; i < borrowed.size(); ++i) {
            if (i > 0) {
                memberdataout << ",";
            }
            memberdataout << escapeField(borrowed[i]);
        }
        memberdataout << "|\n";
    }
    return memberdataout.good();
}

/////////////////////
// loadReservations()
// Format: MemberID|BookID|ReservationDate|PickupDeadline|Status|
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

        vector<string> fields = splitEscapedLine(res_txt_line, '|');
        if (fields.size() < 5 || isBlank(fields[0])) {
            cerr << "Warning: Skipping malformed reservation record on line " << lineNum << "." << endl;
            continue;
        }

        int bookId = 0;
        time_t resDate = 0;
        time_t deadline = 0;
        int statusInt = -1;

        if (!parseIntStrict(fields[1], bookId) ||
            !parseTimeStrict(fields[2], resDate) ||
            !parseTimeStrict(fields[3], deadline) ||
            !parseIntStrict(fields[4], statusInt) ||
            resDate < 0 || deadline < 0) {
            cerr << "Warning: Invalid reservation numeric data on line " << lineNum << ". Skipping." << endl;
            continue;
        }

        if (statusInt < static_cast<int>(ReservationStatus::WAITING) ||
            statusInt > static_cast<int>(ReservationStatus::EXPIRED)) {
            cerr << "Warning: Invalid reservation status on line " << lineNum << ". Skipping." << endl;
            continue;
        }

        Member* memberPtr = findMemberById(members, fields[0]);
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
    }

    reservationManager.expireReservations();
}

/////////////////////
// saveReservations()
bool FileManager::saveReservations(const ReservationManager& reservationManager) const {
    ofstream resdataout(reservationFile);

    if (resdataout.fail()) {
        cerr << "Error in " << reservationFile << " opening for writing!" << endl;
        return false;
    }

    for (const Reservation& res : reservationManager.getReservations()) {
        if (!res.getMember() || !res.getBook()) continue;

        resdataout << escapeField(res.getMember()->getMemberID()) << "|"
                   << res.getBook()->get_id() << "|"
                   << res.getReservationDate() << "|"
                   << res.getPickupDeadline() << "|"
                   << static_cast<int>(res.getStatus()) << "|\n";
    }
    return resdataout.good();
}
