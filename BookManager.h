#ifndef BOOKMANAGER_H
#define BOOKMANAGER_H

#include "Book.h"
#include <vector>
using namespace std;

class BookManager{
private:
  vector<Book> books;
public:
  bool add_book(int id, string title, string author);
  bool remove_book(int id);
  Book* find_book(int id);
  void search_by_title(string title) const;
  void display_all_books() const;
  void display_available_books() const;
};

#endif
