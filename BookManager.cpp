#include "BookManager.h"
#include <iostream>
bool BookManager::add_book(int id, string title, string author) {
  for(int i=0; i<books.size(); i++){
    if(books[i].get_id() == id){
      return false;
    }
  }
  books.push_back(Book(id, title, author));
  return true;
}

bool BookManager::remove_book(int id) {
  for(int i=0; i<books.size(); i++){
    if(books[i].get_id() == id){
      books.erase(books.begin() + i);
      return true;
    }
  }
  return false;
}

Book* BookManager::find_book(int id) {
  for(int i=0; i<books.size(); i++){
    if(books[i].get_id() == id){
      return &books[i];
    }
  }
  return nullptr;
}

void BookManager::search_by_title(string title) const {
  for(int i=0; i<books.size(); i++){
    if(books[i].get_title() == title){
      cout << books[i].get_id() << " " << books[i].get_title() << " " << books[i].get_author() << endl;
    }}
}

void BookManager::display_all_books() const {
   for(int i=0; i<books.size(); i++){
      cout << books[i].get_id() << " " << books[i].get_title() << " " << books[i].get_author() << " " << books[i].is_available() << endl;
    } 
}

void BookManager::display_available_books() const {
  for(int i=0; i<books.size(); i++){
    if(books[i].is_available()){
      cout << books[i].get_id() << " " << books[i].get_title() << " " << books[i].get_author() << endl;
    }}  
}
