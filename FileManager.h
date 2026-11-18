#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include <memory>
using namespace std;

class Book;
class Member;

class FileManager {
private:
    string bookFile;
    string memberFile;

public:
    FileManager(string bFile = "books.txt", string mFile = "members.txt");


    vector<unique_ptr<Book>> loadBooks();
    vector<unique_ptr<Member>> loadMembers();

    void saveBooks(const vector<unique_ptr<Book>>& books);
    void saveMembers(const vector<unique_ptr<Member>>& members);
};

#endif
