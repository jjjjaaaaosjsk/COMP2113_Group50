#include "Book.h"
using namespace std;
Book::Book(int book_id, string book_title, string book_author){
  id = book_id;
  title = book_title;
  author = book_author;
  available = true;
}
