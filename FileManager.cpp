#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "FileManager.h"
#include "Book.h"
#include "Member.h"
using namespace std;

FileManager::FileManager(string bFile, string mfile )
    : bookFile(bFile), memberFile(mfile){}

vector<unique_ptr<Book>> FileManager::loadBooks(){
    vector<unique_ptr<Book>> loadedBooks;
    ifstream bookdatain(bookFile);
    
    if (bookdatain.fail()) {
        cerr << " Error in Book.txt opening !" << endl ;
        return loadedBooks;
        }
    
    string book_txt_line;
    while (getline(bookdatain, book_txt_line)){
        if (book_txt_line.empty()) continue;

        stringstream ss(book_txt_line);
        string bookid, title, author, available, queuestr;

        getline(ss, bookid,'|');
        getline(ss, title,'|');
        getline(ss, author,'|');
        getline(ss, available,'|');
        getline(ss, queuestr,'|');

        int id = stoi(bookid);

        bool isAvailable = (available == "1");
        unique_ptr<Book> newBook = make_unique<Book>(id, title, author);
        newBook->set_available(isAvailable);
    }
}
