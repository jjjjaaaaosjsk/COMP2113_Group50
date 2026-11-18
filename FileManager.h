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
    FileManager(std::string bFile = "books.txt", std::string mFile = "members.txt");


    std::vector<std::unique_ptr<Book>> loadBooks();
    std::vector<std::unique_ptr<Member>> loadMembers();

    void saveBooks(const std::vector<std::unique_ptr<Book>>& books);
    void saveMembers(const std::vector<std::unique_ptr<Member>>& members);
};

#endif
