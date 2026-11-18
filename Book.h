#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <vector>

using namespace std;

class Book{
  private:
    int id;
    string title;
    string author;
    bool available;
  public:
    Book(int book_id, string book_title, string book_author);
};

#endif
