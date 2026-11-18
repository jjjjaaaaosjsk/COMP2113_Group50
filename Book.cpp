#include "Book.h"
using namespace std;
Book::Book(int book_id, string book_title, string book_author){
  id = book_id;
  title = book_title;
  author = book_author;
  available = true;
}

int Book::get_id() const{
  return id;
}

string Book::get_title() const{
  return title;
}

string Book::get_author() const{
  return author;
}

bool Book::is_available() const{
  return available;
}

void Book::set_available(bool status){
  available = status;
}
