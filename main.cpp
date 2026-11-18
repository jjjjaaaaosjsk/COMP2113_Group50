#include <iostream>
#include "BookManager.h"
using namespace std;

int main() {
    BookManager manager;

    manager.add_book(1001, "Harry Potter", "Rowling");
    manager.add_book(1002, "The Hobbit", "Tolkien");
    manager.add_book(1003, "1984", "Orwell");

    cout << "All books:" << endl;
    manager.display_all_books();

    return 0;
}
