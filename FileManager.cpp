#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "FileManager.h"
#include "Book.h"
#include "Member.h"
#include "BorrowReturn.h"
using namespace std;

//loadbooks()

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
    int lineNum = 0;
    while (getline(bookdatain, book_txt_line)){
        lineNum++;
        if (book_txt_line.empty()) continue;

        stringstream ss(book_txt_line);
        string bookid, title, author, available, queuestr;

        if (!getline(ss, bookid,'|')||
        !getline(ss, title,'|')||
        !getline(ss, author,'|')||
        !getline(ss, available,'|')){
            cerr << "Error: skipping the incorrect data in line" << lineNum << '!' << endl;
            continue;
        }
        getline(ss, queuestr,'|');

        try {
            int id = stoi(bookid);
            bool isAvailable = (available == "1");
            unique_ptr<Book> newBook(new Book(id, title, author));
            newBook->set_available(isAvailable);


            if (!queuestr.empty()) {
                std::stringstream queueStream(queuestr);
                std::string memberId;
                while (std::getline(queueStream, memberId, ',')) {
                    if (!memberId.empty()) {
                        // TODO: wait person1 or 3 to implement the addreservation function
                        // newbook->addReservation(memberId);
                    }  
                }
            }
            loadedBooks.push_back(std::move(newBook));
    }
    catch (const exception& e) {
        cerr << "Warning: Invalid book ID '" << bookid
             << "' (" << e.what() << "). Skipping line." << endl;
        continue;
    }
    bookdatain.close();
    return loadedBooks;
}
}
//saveBooks()





////////


//loadMembers()
vector<unique_ptr<Member>> FileManager::loadMembers() {
    vector<unique_ptr<Member>> loadedMembers;
    ifstream memberdatain(memberFile);

    if (memberdatain.fail()) {
        cerr << "Error in " << memberFile << " opening!" << endl;
        return loadedMembers;
    }

    string member_txt_line;
    int lineNum = 0;

    while (getline(memberdatain, member_txt_line)) {
        lineNum++;

        if (!member_txt_line.empty() && member_txt_line.back() == '\r') {
            member_txt_line.pop_back();
        }
        if (member_txt_line.empty()) continue;

        stringstream ss(member_txt_line);
        string memberId, name, borrowedStr;

        if (!getline(ss, memberId, '|') ||
            !getline(ss, name, '|') ||
            memberId.empty() || name.empty()) {
            cerr << "Warning: Skipping malformed member record on line " << lineNum << endl;
            continue;
        }

        getline(ss, borrowedStr, '|');

        unique_ptr<Member> newMember(new Member(memberId, name));

        if (!borrowedStr.empty()) {
            stringstream bookStream(borrowedStr);
            string bookId;
            while (getline(bookStream, bookId, ',')) {
                if (!bookId.empty()) {
                    newMember->borrowBook(bookId);
                }
            }
        }

        loadedMembers.push_back(move(newMember));
    }

    return loadedMembers;
}



////////

//saveMembers()





////////
