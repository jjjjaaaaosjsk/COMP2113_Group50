#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include <memory>

class Book;
class Member;
class ReservationManager;

class FileManager {
private:
    std::string bookFile;
    std::string memberFile;
    std::string reservationFile;

public:
    // Purpose: Initialize FileManager with paths to the book, member, and reservation data files.
    // Inputs: bFile, mFile, rFile (filenames; default to Books.txt, Members.txt, Reservations.txt).
    FileManager(const std::string& bFile = "Books.txt",
                const std::string& mFile = "Members.txt",
                const std::string& rFile = "Reservations.txt");

    // Purpose: Read and validate book records from bookFile into dynamically allocated Book objects.
    // Inputs: None (reads bookFile).
    // Output: Returns a vector of std::unique_ptr<Book> owning all valid loaded books.
    std::vector<std::unique_ptr<Book>> loadBooks() const;

    // Purpose: Read and validate member records (including borrowed book IDs) from memberFile.
    // Inputs: None (reads memberFile).
    // Output: Returns a vector of std::unique_ptr<Member> owning all valid loaded members.
    std::vector<std::unique_ptr<Member>> loadMembers() const;

    // Purpose: Read reservation records from reservationFile, link non-owning pointers, and expire overdue holds.
    // Inputs: reservationManager (target manager), books & members (owning containers for pointer lookup).
    // Output: Populates reservationManager with valid loaded reservations.
    void loadReservations(ReservationManager& reservationManager,
                          const std::vector<std::unique_ptr<Book>>& books,
                          const std::vector<std::unique_ptr<Member>>& members) const;

    // Purpose: Serialize all Book objects to bookFile with delimiter escaping.
    // Inputs: books (read-only reference to the owning book vector).
    // Output: Returns true if the file was opened and written cleanly; false on write failure.
    bool saveBooks(const std::vector<std::unique_ptr<Book>>& books) const;

    // Purpose: Serialize all Member objects and their borrowed book IDs to memberFile.
    // Inputs: members (read-only reference to the owning member vector).
    // Output: Returns true if the file was opened and written cleanly; false on write failure.
    bool saveMembers(const std::vector<std::unique_ptr<Member>>& members) const;

    // Purpose: Serialize all reservations from reservationManager to reservationFile.
    // Inputs: reservationManager (read-only reference to ReservationManager).
    // Output: Returns true if the file was opened and written cleanly; false on write failure.
    bool saveReservations(const ReservationManager& reservationManager) const;
};

#endif
