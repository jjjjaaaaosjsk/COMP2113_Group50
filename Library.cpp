#include "Library.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <iostream>

Library::Library() : fileManager("Books.txt", "Members.txt", "Reservations.txt") {}

// ==================== Private Helpers ====================

Book* Library::findBookById(int id) const {
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (books[i] && books[i]->get_id() == id) {
            return books[i].get();
        }
    }
    return nullptr;
}

Member* Library::findMemberById(const std::string& memberId) const {
    for (std::size_t i = 0; i < members.size(); ++i) {
        if (members[i] && members[i]->getMemberID() == memberId) {
            return members[i].get();
        }
    }
    return nullptr;
}

bool Library::memberHasBook(const Member* member, const std::string& bookIdStr) const {
    if (!member) {
        return false;
    }
    const std::vector<std::string>& borrowed = member->getBorrowedBooks();
    return std::find(borrowed.begin(), borrowed.end(), bookIdStr) != borrowed.end();
}

std::string Library::statusToString(ReservationStatus status) const {
    switch (status) {
        case ReservationStatus::WAITING:
            return "WAITING";
        case ReservationStatus::READY_FOR_PICKUP:
            return "READY_FOR_PICKUP";
        case ReservationStatus::COLLECTED:
            return "COLLECTED";
        case ReservationStatus::CANCELLED:
            return "CANCELLED";
        case ReservationStatus::EXPIRED:
            return "EXPIRED";
        default:
            return "UNKNOWN";
    }
}

std::string Library::formatTime(time_t t) const {
    if (t == 0) {
        return "N/A";
    }
    char buffer[32];
    std::tm* tmPtr = std::localtime(&t);
    if (!tmPtr) {
        return "N/A";
    }
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tmPtr);
    return std::string(buffer);
}

// ==================== Persistence ====================

// Purpose: Load books, members, and reservations from disk and expire overdue holds.
// Inputs: None.
// Output: Populates internal containers and prints a summary.
void Library::loadAllData() {
    books = fileManager.loadBooks();
    members = fileManager.loadMembers();
    fileManager.loadReservations(reservationManager, books, members);
    reservationManager.expireReservations();
    std::cout << "Data loaded: " << books.size() << " book(s), "
              << members.size() << " member(s), "
              << reservationManager.getReservations().size() << " reservation(s).\n";
}

// Purpose: Save all books, members, and reservations to disk.
// Inputs: None.
// Output: Prints success only if all three file writes succeed.
void Library::saveAllData() const {
    bool okBooks = fileManager.saveBooks(books);
    bool okMembers = fileManager.saveMembers(members);
    bool okReservations = fileManager.saveReservations(reservationManager);

    if (okBooks && okMembers && okReservations) {
        std::cout << "All library data saved successfully.\n";
    } else {
        std::cout << "Error: Failed to save one or more library data files.\n";
    }
}
// ==================== Book Management ====================

bool Library::addBook(int id, const std::string& title, const std::string& author) {
    if (id <= 0) {
        std::cout << "Error: Book ID must be a positive integer.\n";
        return false;
    }
    if (title.find_first_not_of(" \t\r\n") == std::string::npos ||
        author.find_first_not_of(" \t\r\n") == std::string::npos ||
        title.find('|') != std::string::npos ||
        author.find('|') != std::string::npos) {
        std::cout << "Error: Book title and author cannot be empty or contain '|'.\n";
        return false;
    }
    if (findBookById(id) != nullptr) {
        std::cout << "Error: Book with ID " << id << " already exists.\n";
        return false;
    }
    books.push_back(std::unique_ptr<Book>(new Book(id, title, author)));
    std::cout << "Book added successfully.\n";
    return true;
}

bool Library::removeBook(int id) {
    for (std::vector<std::unique_ptr<Book>>::iterator it = books.begin(); it != books.end(); ++it) {
        if ((*it) && (*it)->get_id() == id) {
            if (!(*it)->is_available()) {
                std::cout << "Error: Cannot remove book ID " << id << " because it is currently borrowed.\n";
                return false;
            }
            const std::vector<Reservation>& resList = reservationManager.getReservations();
            for (std::size_t i = 0; i < resList.size(); ++i) {
                if (resList[i].getBook() == it->get()) {
                    std::cout << "Error: Cannot remove book ID " << id
                              << " because it is referenced by a reservation record.\n";
                    return false;
                }
            }
            for (std::size_t i = 0; i < borrowRecords.size(); ++i) {
                if (borrowRecords[i].getBook() == it->get()) {
                    std::cout << "Error: Cannot remove book ID " << id
                              << " because it is referenced by a borrowing record.\n";
                    return false;
                }
            }
            books.erase(it);
            std::cout << "Book ID " << id << " removed successfully.\n";
            return true;
        }
    }
    std::cout << "Error: Book ID " << id << " not found.\n";
    return false;
}

void Library::searchBookByTitle(const std::string& keyword) const {
    std::string lowerKey = keyword;
    std::transform(lowerKey.begin(), lowerKey.end(), lowerKey.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    bool found = false;
    std::cout << "\n--- Search Results for \"" << keyword << "\" ---\n";
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (!books[i]) continue;
        std::string lowerTitle = books[i]->get_title();
        std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        if (lowerTitle.find(lowerKey) != std::string::npos) {
            std::cout << "ID: " << books[i]->get_id()
                      << " | Title: " << books[i]->get_title()
                      << " | Author: " << books[i]->get_author()
                      << " | Status: " << (books[i]->is_available() ? "Available" : "Borrowed")
                      << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "No matching books found.\n";
    }
}

void Library::displayAllBooks() const {
    if (books.empty()) {
        std::cout << "No books in the library.\n";
        return;
    }
    std::cout << "\n--- All Books (" << books.size() << ") ---\n";
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (!books[i]) continue;
        std::cout << "ID: " << books[i]->get_id()
                  << " | Title: " << books[i]->get_title()
                  << " | Author: " << books[i]->get_author()
                  << " | Status: " << (books[i]->is_available() ? "Available" : "Borrowed")
                  << "\n";
    }
}

void Library::displayAvailableBooks() const {
    bool found = false;
    std::cout << "\n--- Available Books ---\n";
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (books[i] && books[i]->is_available()) {
            std::cout << "ID: " << books[i]->get_id()
                      << " | Title: " << books[i]->get_title()
                      << " | Author: " << books[i]->get_author() << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "No books are currently available.\n";
    }
}

// ==================== Member Management ====================

bool Library::addMember(const std::string& id, const std::string& name) {
    if (id.find_first_not_of(" \t\r\n") == std::string::npos ||
        name.find_first_not_of(" \t\r\n") == std::string::npos ||
        id.find('|') != std::string::npos ||
        name.find('|') != std::string::npos) {
        std::cout << "Error: Member ID and name cannot be empty or contain '|'.\n";
        return false;
    }
    if (findMemberById(id) != nullptr) {
        std::cout << "Error: Member with ID \"" << id << "\" already exists.\n";
        return false;
    }
    members.push_back(std::unique_ptr<Member>(new Member(id, name)));
    std::cout << "Member registered successfully.\n";
    return true;
}

bool Library::removeMember(const std::string& id) {
    for (std::vector<std::unique_ptr<Member>>::iterator it = members.begin(); it != members.end(); ++it) {
        if ((*it) && (*it)->getMemberID() == id) {
            if ((*it)->hasBorrowedBooks()) {
                std::cout << "Error: Cannot remove member \"" << id
                          << "\" because they still have borrowed books.\n";
                return false;
            }
            for (std::size_t i = 0; i < borrowRecords.size(); ++i) {
                if (borrowRecords[i].getMember() == it->get() &&
                    borrowRecords[i].getReturnDate() == 0) {
                    std::cout << "Error: Cannot remove member \"" << id
                              << "\" because they are referenced by a borrowing record.\n";
                    return false;
                }
            }
            for (std::vector<BorrowReturn_record>::iterator brIt = borrowRecords.begin();
                 brIt != borrowRecords.end(); ) {
                if (brIt->getMember() == it->get()) {
                    brIt = borrowRecords.erase(brIt);
                } else {
                    ++brIt;
                }
            }
            reservationManager.removeReservationsByMember(it->get());

            members.erase(it);
            std::cout << "Member \"" << id << "\" and their reservations removed successfully.\n";
            return true;
        }
    }
    std::cout << "Error: Member ID \"" << id << "\" not found.\n";
    return false;
}

bool Library::updateMemberName(const std::string& id, const std::string& newName) {
    if (newName.find_first_not_of(" \t\r\n") == std::string::npos ||
        newName.find('|') != std::string::npos) {
        std::cout << "Error: Member name cannot be empty or contain '|'.\n";
        return false;
    }
    Member* member = findMemberById(id);
    if (!member) {
        std::cout << "Error: Member ID \"" << id << "\" not found.\n";
        return false;
    }
    member->setName(newName);
    std::cout << "Member name updated successfully.\n";
    return true;
}

void Library::displayAllMembers() const {
    if (members.empty()) {
        std::cout << "No registered members.\n";
        return;
    }
    std::cout << "\n--- All Members (" << members.size() << ") ---\n";
    for (std::size_t i = 0; i < members.size(); ++i) {
        if (!members[i]) continue;
        std::cout << "ID: " << members[i]->getMemberID()
                  << " | Name: " << members[i]->getName()
                  << " | Borrowed Count: " << members[i]->getBorrowedBooks().size() << "\n";
    }
}

void Library::displayMemberDetails(const std::string& id) const {
    Member* member = findMemberById(id);
    if (!member) {
        std::cout << "Error: Member ID \"" << id << "\" not found.\n";
        return;
    }
    std::cout << "\n--- Member Details ---\n";
    std::cout << "ID: " << member->getMemberID() << "\n";
    std::cout << "Name: " << member->getName() << "\n";
    const std::vector<std::string>& borrowed = member->getBorrowedBooks();
    std::cout << "Borrowed Books (" << borrowed.size() << "): ";
    if (borrowed.empty()) {
        std::cout << "None\n";
    } else {
        std::cout << "\n";
        for (std::size_t i = 0; i < borrowed.size(); ++i) {
            std::cout << "  - Book ID: " << borrowed[i];
            try {
                int bId = std::stoi(borrowed[i]);
                Book* b = findBookById(bId);
                if (b) {
                    std::cout << " (" << b->get_title() << ")";
                }
            } catch (...) {
                // Ignore if stored ID is non-numeric
            }
            std::cout << "\n";
        }
    }
}

// ==================== Borrowing & Returning ====================

bool Library::borrowBook(const std::string& memberId, int bookId) {
    Member* member = findMemberById(memberId);
    if (!member) {
        std::cout << "Error: Member ID \"" << memberId << "\" not found.\n";
        return false;
    }
    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Error: Book ID " << bookId << " not found.\n";
        return false;
    }
    if (!book->is_available()) {
        std::cout << "Book ID " << bookId << " is currently unavailable. You may reserve it instead.\n";
        return false;
    }

    BorrowReturn_record record(member, book);
    if (!record.borrow()) {
        std::cout << "Error: Borrowing failed.\n";
        return false;
    }

    // Bridge int bookId <-> string bookID for Member class
    std::string bookIdStr = std::to_string(bookId);
    if (!memberHasBook(member, bookIdStr)) {
        member->borrowBook(bookIdStr);
    }
    book->set_available(false);
    borrowRecords.push_back(record);

    std::cout << "Book \"" << book->get_title() << "\" borrowed by " << member->getName()
              << ". Due date: " << formatTime(record.getDueDate()) << "\n";
    return true;
}

// Purpose: Process a book return, update session history, and notify the reservation queue.
// Inputs: memberId (returning member), bookId (book being returned).
// Output: Returns true if returned successfully; false otherwise.
bool Library::returnBook(const std::string& memberId, int bookId) {
    Member* member = findMemberById(memberId);
    if (!member) {
        std::cout << "Error: Member ID \"" << memberId << "\" not found.\n";
        return false;
    }
    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Error: Book ID " << bookId << " not found.\n";
        return false;
    }

    std::string bookIdStr = std::to_string(bookId);
    bool returned = false;

    // First try to match an active record from the current session
    for (std::size_t i = 0; i < borrowRecords.size(); ++i) {
        if (borrowRecords[i].getMember() == member &&
            borrowRecords[i].getBook() == book &&
            borrowRecords[i].getReturnDate() == 0) {
            returned = borrowRecords[i].return_book();
            break;
        }
    }

    // Fallback: book was borrowed in a previous session (loaded from file)
    if (!returned) {
        if (!memberHasBook(member, bookIdStr)) {
            std::cout << "Error: Member \"" << memberId << "\" has not borrowed book ID " << bookId << ".\n";
            return false;
        }
        BorrowReturn_record record(member, book);
        record.return_book();
        returned = true;
    }

    if (memberHasBook(member, bookIdStr)) {
        member->returnBook(bookIdStr);
    }
    book->set_available(true);

    // Notify reservation queue that the book is back
    reservationManager.bookReturned(book);

    std::cout << "Book \"" << book->get_title() << "\" returned successfully.\n";
    return true;
}

void Library::displayBorrowRecords() const {
    if (borrowRecords.empty()) {
        std::cout << "No borrow/return transactions recorded in this session.\n";
        return;
    }
    std::cout << "\n--- Session Borrow/Return Records ---\n";
    for (std::size_t i = 0; i < borrowRecords.size(); ++i) {
        const BorrowReturn_record& rec = borrowRecords[i];
        std::cout << "Member: " << (rec.getMember() ? rec.getMember()->getMemberID() : "N/A")
                  << " | Book ID: " << (rec.getBook() ? std::to_string(rec.getBook()->get_id()) : "N/A")
                  << " | Borrowed: " << formatTime(rec.getBorrowDate())
                  << " | Due: " << formatTime(rec.getDueDate())
                  << " | Returned: " << formatTime(rec.getReturnDate()) << "\n";
    }
}

// ==================== Reservation Management ====================

bool Library::reserveBook(const std::string& memberId, int bookId) {
    Member* member = findMemberById(memberId);
    if (!member) {
        std::cout << "Error: Member ID \"" << memberId << "\" not found.\n";
        return false;
    }
    Book* book = findBookById(bookId);
    if (!book) {
        std::cout << "Error: Book ID " << bookId << " not found.\n";
        return false;
    }

    if (reservationManager.reserve(member, book)) {
        std::cout << "Reservation created for Book ID " << bookId
                  << " by Member \"" << memberId << "\".\n";
        return true;
    }
    std::cout << "Error: Could not reserve book (book may be available or already reserved by this member).\n";
    return false;
}

bool Library::cancelReservation(const std::string& memberId, int bookId) {
    Member* member = findMemberById(memberId);
    Book* book = findBookById(bookId);
    if (!member || !book) {
        std::cout << "Error: Invalid Member ID or Book ID.\n";
        return false;
    }
    if (reservationManager.cancel(member, book)) {
        std::cout << "Reservation cancelled successfully.\n";
        return true;
    }
    std::cout << "Error: No active reservation found for this member and book.\n";
    return false;
}

// Purpose: Complete pickup of a ready reservation and store the loan record in Library.
// Inputs: memberId (member collecting the book), bookId (reserved book ID).
// Output: Returns true if collected and recorded; false otherwise.
bool Library::collectReservation(const std::string& memberId, int bookId) {
    Member* member = findMemberById(memberId);
    Book* book = findBookById(bookId);
    if (!member || !book) {
        std::cout << "Error: Invalid Member ID or Book ID.\n";
        return false;
    }
    if (reservationManager.collect(member, book)) {
        const std::vector<BorrowReturn_record>& resRecords = reservationManager.getBorrowRecords();
        if (!resRecords.empty()) {
            const BorrowReturn_record& record = resRecords.back();
            borrowRecords.push_back(record);
            
            std::string bookIdStr = std::to_string(bookId);
            if (!memberHasBook(member, bookIdStr)) {
                member->borrowBook(bookIdStr);
            }
            book->set_available(false);
            std::cout << "Reserved book collected successfully. Due date: "
                      << formatTime(record.getDueDate()) << "\n";
            return true;
        }
    }
    std::cout << "Error: Reservation is not ready for pickup or does not exist.\n";
    return false;
}

// Purpose: Expire overdue pickup holds and release or reassign affected books.
// Inputs: None.
// Output: Updates reservation statuses and prints confirmation.
void Library::expireReservations() {
    reservationManager.expireReservations();
    std::cout << "Checked and updated expired reservations.\n";
}

void Library::displayAllReservations() const {
    const std::vector<Reservation>& list = reservationManager.getReservations();
    if (list.empty()) {
        std::cout << "No reservations found.\n";
        return;
    }
    std::cout << "\n--- All Reservations (" << list.size() << ") ---\n";
    for (std::size_t i = 0; i < list.size(); ++i) {
        const Reservation& r = list[i];
        std::cout << "Member: " << (r.getMember() ? r.getMember()->getMemberID() : "N/A")
                  << " | Book ID: " << (r.getBook() ? std::to_string(r.getBook()->get_id()) : "N/A")
                  << " | Status: " << statusToString(r.getStatus())
                  << " | Reserved: " << formatTime(r.getReservationDate())
                  << " | Pickup Deadline: " << formatTime(r.getPickupDeadline()) << "\n";
    }
}
