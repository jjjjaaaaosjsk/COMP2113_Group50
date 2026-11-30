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
    FileManager(const std::string& bFile = "Books.txt",
                const std::string& mFile = "Members.txt",
                const std::string& rFile = "Reservations.txt");

    std::vector<std::unique_ptr<Book>> loadBooks() const;
    std::vector<std::unique_ptr<Member>> loadMembers() const;
    void loadReservations(ReservationManager& reservationManager,
                          const std::vector<std::unique_ptr<Book>>& books,
                          const std::vector<std::unique_ptr<Member>>& members) const;

    bool saveBooks(const std::vector<std::unique_ptr<Book>>& books) const;
    bool saveMembers(const std::vector<std::unique_ptr<Member>>& members) const;
    bool saveReservations(const ReservationManager& reservationManager) const;
};

#endif
