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

    // Persistence (File I/O)
    void loadAllData();
    void saveAllData() const;

    // Book Management
    bool addBook(int id, const std::string& title, const std::string& author);
    bool removeBook(int id);
    void searchBookByTitle(const std::string& keyword) const;
    void displayAllBooks() const;
    void displayAvailableBooks() const;

    // Member Management
    bool addMember(const std::string& id, const std::string& name);
    bool removeMember(const std::string& id);
    bool updateMemberName(const std::string& id, const std::string& newName);
    void displayAllMembers() const;
    void displayMemberDetails(const std::string& id) const;

    // Borrowing & Returning
    bool borrowBook(const std::string& memberId, int bookId);
    bool returnBook(const std::string& memberId, int bookId);
    void displayBorrowRecords() const;

    // Reservation Management
    bool reserveBook(const std::string& memberId, int bookId);
    bool cancelReservation(const std::string& memberId, int bookId);
    bool collectReservation(const std::string& memberId, int bookId);
    void expireReservations();
    void displayAllReservations() const;
};

#endif
