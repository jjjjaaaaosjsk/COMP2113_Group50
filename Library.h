#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Member.h"
#include "BorrowReturn.h"
#include "Reservation.h"
#include "FileManager.h"

#include <memory>
#include <string>
#include <vector>

class Library {
private:
    std::vector<std::unique_ptr<Book>> books;
    std::vector<std::unique_ptr<Member>> members;
    std::vector<BorrowReturn_record> borrowRecords;
    ReservationManager reservationManager;
    FileManager fileManager;

    // Helper lookup functions
    Book* findBookById(int id) const;
    Member* findMemberById(const std::string& memberId) const;
    bool memberHasBook(const Member* member, const std::string& bookIdStr) const;
    std::string statusToString(ReservationStatus status) const;
    std::string formatTime(time_t t) const;

public:
    Library();

    // ==================== Persistence (File I/O) ====================

    // Purpose: Load books, members, and reservations from disk and expire overdue holds.
    // Inputs: None.
    // Output: Populates internal containers and prints a load summary.
    void loadAllData();

    // Purpose: Persist all books, members, and reservations to disk.
    // Inputs: None.
    // Output: Prints a confirmation message only if all three file writes succeed.
    void saveAllData() const;

    // ==================== Book Management ====================

    // Purpose: Validate and add a new book to the library catalog.
    // Inputs: id (positive unique book ID), title, author (non-empty, no '|').
    // Output: Returns true if added; false on validation or duplicate-ID failure.
    bool addBook(int id, const std::string& title, const std::string& author);

    // Purpose: Remove an available book if no reservation or borrow record references it.
    // Inputs: id (Book ID to remove).
    // Output: Returns true if removed; false if not found, borrowed, or still referenced.
    bool removeBook(int id);

    // Purpose: Search books by case-insensitive partial title match.
    // Inputs: keyword (title substring to match).
    // Output: Prints matching books or a not-found message.
    void searchBookByTitle(const std::string& keyword) const;

    void displayAllBooks() const;
    void displayAvailableBooks() const;

    // ==================== Member Management ====================

    // Purpose: Validate and register a new library member.
    // Inputs: id (unique non-empty member ID, no '|'), name (non-empty, no '|').
    // Output: Returns true if registered; false on invalid or duplicate input.
    bool addMember(const std::string& id, const std::string& name);

    // Purpose: Remove a member with no active loans; cleans up their reservations and
    //          completed session borrow records before freeing the Member object.
    // Inputs: id (Member ID to remove).
    // Output: Returns true if removed; false if not found or still holding borrowed books.
    bool removeMember(const std::string& id);

    // Purpose: Update an existing member's name.
    // Inputs: id (Member ID), newName (non-empty, no '|').
    // Output: Returns true if updated; false if invalid name or member not found.
    bool updateMemberName(const std::string& id, const std::string& newName);

    void displayAllMembers() const;
    void displayMemberDetails(const std::string& id) const;

    // ==================== Borrowing & Returning ====================

    // Purpose: Check out an available book to a member and record a 14-day session loan.
    // Inputs: memberId (borrowing member), bookId (book to borrow).
    // Output: Returns true if borrowed; false if invalid ID or book unavailable.
    bool borrowBook(const std::string& memberId, int bookId);

    // Purpose: Process a book return, update session history, and notify the reservation queue.
    // Inputs: memberId (returning member), bookId (book being returned).
    // Output: Returns true if returned successfully; false otherwise.
    bool returnBook(const std::string& memberId, int bookId);

    void displayBorrowRecords() const;

    // ==================== Reservation Management ====================

    // Purpose: Place a member in the reservation queue for a currently unavailable book.
    // Inputs: memberId (reserving member), bookId (book to reserve).
    // Output: Returns true if reserved; false if invalid ID, available, or duplicate.
    bool reserveBook(const std::string& memberId, int bookId);

    // Purpose: Cancel a member's active reservation and hand off or release the book if ready.
    // Inputs: memberId (member ID), bookId (reserved book ID).
    // Output: Returns true if cancelled; false if no matching active reservation exists.
    bool cancelReservation(const std::string& memberId, int bookId);

    // Purpose: Complete pickup of a READY_FOR_PICKUP reservation and store the loan in Library.
    // Inputs: memberId (collecting member), bookId (reserved book ID).
    // Output: Returns true if collected and recorded with a 14-day due date; false otherwise.
    bool collectReservation(const std::string& memberId, int bookId);

    // Purpose: Expire overdue pickup holds and promote the next waiting member or release the book.
    // Inputs: None.
    // Output: Updates reservation statuses and prints confirmation.
    void expireReservations();

    void displayAllReservations() const;
};

#endif
