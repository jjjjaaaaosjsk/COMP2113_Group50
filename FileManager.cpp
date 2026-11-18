#include <iostream>
#include <fstream>
#include <string>
#include "FileManager.h"
#include "Book.h"
#include "Member.h"
using namespace std;

FileManager::FileManager(string bFile, string mfile ):bookFile(bFile), memberFile{}

vector<unique_ptr<Book>> FileManager::loadBooks(){
    vector<unique_ptr<Book>> loadedBooks;

    ifstream bookdatain("Book.txt");
    if (bookdatain.fail()) {
        cerr << " Error in Book.txt opening !" << endl ;
        return loadedBooks;
        }
    
    string book_txt_line;
    while (getline(bookdatain,book_txt_line)){
        
    }
}
