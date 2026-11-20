#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include <memory>

class Book;
class Member;

class FileManager {
private:
    std::string bookFile;
    std::string memberFile;

public:
    FileManager(const std::string& bFile = "Books.txt",
                const std::string& mFile = "Members.txt");

    std::vector<std::unique_ptr<Book>> loadBooks() const;
    std::vector<std::unique_ptr<Member>> loadMembers() const;

    void saveBooks(const std::vector<std::unique_ptr<Book>>& books) const;
    void saveMembers(const std::vector<std::unique_ptr<Member>>& members) const;
};

#endif
