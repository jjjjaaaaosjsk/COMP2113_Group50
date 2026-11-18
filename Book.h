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
    int getId() const;
    int get_id() const;
    string get_title() const;
    string get_author() const;
    bool is_available() const;
    void set_available(bool status);
};

#endif
