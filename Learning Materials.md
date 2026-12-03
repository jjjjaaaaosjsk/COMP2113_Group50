# **Learning Materials: Basic OOP, Smart Pointers (`std::unique_ptr`) & RAII in C++11**

**Course:** COMP2113 Programming Technologies (2026–2027)  
**Group:** Group 50 — Library Management System  
**Prepared by:** Jayden (Person 4)

---

## 1. Why We Learned These Topics

In COMP2113, writing small programs with basic variables, arrays, and manual `new` / `delete` is usually manageable. Once our group of five started building a full Library Management System with books, members, borrowing records, reservations, and file saving, doing everything procedurally with raw pointers got messy very quickly. Without clear structure, it is easy for one person's code to accidentally overwrite another module's data, or for someone to forget a single `delete` and cause a memory leak.

To keep our codebase clean and satisfy the project's non-syllabus C++ requirement, we focused on two connected topics:

* **Basic Object-Oriented Programming (OOP) in C++:** Organizing our data and functions into self-contained classes (`Book`, `Member`, `BorrowReturn_record`, `Reservation`, `FileManager`, and `Library`) instead of parallel arrays.
* **Smart Pointers (`std::unique_ptr`) & RAII (our non-syllabus topic):** Managing dynamically allocated `Book` and `Member` objects safely without having to write manual `delete` loops.

---

## 2. Part 1: Basic OOP Concepts Used in Our Project

**Class vs. Object (Blueprint vs. Real Instance)**  
A class is just the blueprint, while an object is the actual instance created in memory at runtime. For example, `class Book` in `Book.h` defines what every book has (`id`, `title`, `author`, `available`). When `FileManager::loadBooks()` reads `Books.txt`, each line creates one real `Book` object holding all four fields for that specific book.

**Encapsulation (Keeping Data Private)**  
Instead of leaving variables public where any function can change them by mistake, we mark attributes `private` (such as `id` and `available` in `Book.h`, or `borrowedBooks` in `Member.h`) and only allow access through public getters and setters like `get_id()`, `set_available()`, and `borrowBook()`. That way, other modules cannot accidentally put a book or member into a broken state.

**Abstraction (Separating `.h` and `.cpp`)**  
Each module splits its interface (`.h`) from its implementation (`.cpp`). For example, `FileManager.h` only exposes clean functions like `loadBooks()` and `saveBooks()`. When `Library.cpp` calls `loadBooks()`, it does not need to know anything about `stringstream`, `|` delimiter escaping, or stripping Windows `\r` characters—all of that stays hidden inside `FileManager.cpp`.

**Member Initializer Lists**  
In C++, constructors can initialize member variables directly using a colon (`:`) before the curly braces `{}` instead of assigning them inside the body:

```cpp
FileManager::FileManager(const string& bFile, const string& mFile, const string& rFile)
    : bookFile(bFile), memberFile(mFile), reservationFile(rFile) {}
```

For `std::string`, assigning inside `{}` creates empty strings first and then overwrites them, whereas the initializer list constructs them directly in one step.

**Constructor Overloading (Not Overriding)**  
It is easy to mix up *overloading* and *overriding*. **Overloading** means having two functions or constructors with the same name but different parameter lists inside the *same* class (no inheritance needed). **Overriding** is only for inheritance when a child class redefines a parent's `virtual` function with the exact same signature.

In `Reservation.h`, we used **constructor overloading** so we could keep the normal 2-parameter constructor for brand-new reservations while adding a 5-parameter constructor for `FileManager` to restore saved timestamps and statuses from `Reservations.txt`:

```cpp
Reservation(Member* reservationMember, Book* reservationBook);
Reservation(Member* reservationMember, Book* reservationBook,
            time_t resDate, time_t deadline, ReservationStatus resStatus);
```

**Composition (Connecting Classes Together)**  
Instead of putting everything into one giant `main.cpp`, we used composition: `Library` holds the vectors of books, members, and borrow records alongside a `ReservationManager` and a `FileManager`, coordinating how they talk to each other.

---

## 3. Part 2: Smart Pointers (`std::unique_ptr`) & RAII

**What is RAII?**  
RAII stands for *Resource Acquisition Is Initialization*. The name sounds heavy, but the idea is simple: tie the lifetime of a resource (like heap memory or a file stream) to a local stack object.

* When the object is created, it acquires the resource.
* When the object goes out of scope (at a closing `}`, an early `return`, or an exception), its destructor runs automatically and frees the resource.

**What is `std::unique_ptr`?**  
Defined in `<memory>`, `std::unique_ptr<T>` wraps a raw pointer and enforces **exclusive ownership**—only one `unique_ptr` can own a specific object on the heap at any time.

A common beginner question is: *what is actually stored inside `unique_ptr<Book>`—just the book ID?* It actually stores a memory address (pointer) pointing to the **entire `Book` object** on the heap (containing its `id`, `title`, `author`, and `available`).

Because ownership is exclusive, you cannot copy a `unique_ptr`:

```cpp
#include <memory>

std::unique_ptr<Book> b1(new Book(1001, "C++ Primer", "Stanley B. Lippman"));
// std::unique_ptr<Book> b2 = b1; // Compile error! Copying is not allowed.
```

If you want to pass ownership to another variable or push it into a `std::vector`, you have to use `std::move()`:

```cpp
std::unique_ptr<Book> b2 = std::move(b1); // Now b2 owns the Book, and b1 becomes nullptr.
```

> **C++11 Note:** Many online tutorials use `std::make_unique<Book>(...)`, which was added in C++14. Since our `Makefile` compiles with `-std=c++11`, we initialize ours using `std::unique_ptr<Book>(new Book(...))`.

---

## 4. Why `std::vector<std::unique_ptr<Book>>` Instead of `std::vector<Book>`?

Early on, we had a `BookManager` class that stored books by value in a `std::vector<Book>`. When we integrated everything into `Library`, we switched to `std::vector<std::unique_ptr<Book>>`. Here is why:

| Feature | `std::vector<Book>` (By Value) | `std::vector<Book*>` (Raw Pointers) | `std::vector<std::unique_ptr<Book>>` (Our Choice) |
| :--- | :--- | :--- | :--- |
| **Memory Cleanup** | Automatic | Manual (`delete` loop needed) | Automatic (RAII) |
| **Pointer Stability** | Unstable — resizing or erasing moves books to new addresses | Stable — books stay fixed on the heap | Stable — books stay fixed on the heap |
| **Memory Leak Risk** | None | High (easy to miss a `delete`) | None |

In our system, `Reservation` and `BorrowReturn_record` store raw pointers (`Book*` and `Member*`) to point at which book is reserved or borrowed. If we had used `std::vector<Book>`, adding a new book could cause the vector to resize and relocate every `Book` in memory, immediately breaking every `Book*` pointer in `ReservationManager`. With `std::vector<std::unique_ptr<Book>>`, the vector only holds lightweight pointers while every `Book` stays at a fixed address on the heap.

---

## 5. How We Used It in Our Codebase

### A. Creating and Moving Books in `FileManager.cpp`
When `FileManager::loadBooks()` reads a valid line from `Books.txt`, it builds one complete `Book` object on the heap, sets its availability, and moves its `unique_ptr` into `loadedBooks`:

```cpp
bool isAvailable = (fields[3] == "1");
unique_ptr<Book> newBook(new Book(id, fields[1], fields[2]));
newBook->set_available(isAvailable);
loadedBooks.push_back(move(newBook));
```

If a line fails parsing before `push_back`, `newBook` goes out of scope and automatically deletes the unfinished `Book` so nothing leaks. When `loadBooks()` returns `loadedBooks`, ownership transfers straight to `Library::books` without copying any `Book` objects.

### B. Reading Without Copying in `FileManager::saveBooks()`
When saving to disk, `FileManager` only needs to read the books, not own them. We pass the vector by `const` reference and loop with `const auto&` (if we forgot `&`, the loop would try to copy each `unique_ptr` and fail to compile):

```cpp
bool FileManager::saveBooks(const vector<unique_ptr<Book>>& books) const {
    ofstream bookdataout(bookFile);

    if (bookdataout.fail()) {
        cerr << "Error in " << bookFile << " opening for writing!" << endl;
        return false;
    }

    for (const auto& book : books) {
        if (!book) continue;

        bookdataout << book->get_id() << "|"
                    << escapeField(book->get_title()) << "|"
                    << escapeField(book->get_author()) << "|"
                    << (book->is_available() ? "1" : "0") << "|\n";
    }
    return bookdataout.good();
}
```

### C. Single Owner + Non-Owning Observer Pointers in `Library`
`Library.h` owns all books and members:

```cpp
std::vector<std::unique_ptr<Book>> books;
std::vector<std::unique_ptr<Member>> members;
```

When `ReservationManager` or `BorrowReturn_record` needs to look at a book or member, `Library` lends them a non-owning raw pointer using `.get()`:

```cpp
Book* Library::findBookById(int id) const {
    for (std::size_t i = 0; i < books.size(); ++i) {
        if (books[i] && books[i]->get_id() == id) {
            return books[i].get();
        }
    }
    return nullptr;
}
```

When the program exits and `Library` goes out of scope, every `Book` and `Member` is automatically freed.

---

## 6. Real Bugs & Mistakes We Hit

Using `std::unique_ptr` stops memory leaks, but it does not magically prevent every pointer bug. Here are the main mistakes we ran into while building and testing the system:

1. **Forgetting `std::move()`:** Writing `loadedBooks.push_back(newBook);` causes a compiler error about a deleted copy constructor. You always need `std::move()` when moving a named `unique_ptr` into a vector.
2. **Using a pointer after `std::move()`:** Once `std::move(newBook)` runs, `newBook` becomes `nullptr`. Calling `newBook->set_available(...)` *after* `push_back(move(newBook))` crashes the program. Always finish setting up the object before moving it.
3. **Dangling Observer Pointers (`heap-use-after-free`):** This was our biggest debugging lesson. When we ran **AddressSanitizer (ASan)**, deleting a member who still had a reservation caused a `heap-use-after-free` crash later inside `FileManager::saveReservations()`.
   * **Why it happened:** When `Library` ran `members.erase(it)`, the `unique_ptr<Member>` immediately freed that `Member` on the heap. However, `Reservation` still held a raw `Member*` pointing to that old memory address. Freeing an object in C++ does **not** automatically set external raw pointers to `nullptr`, so `if (!res.getMember())` could not catch it.
   * **How we fixed it:** Before `Library::removeMember()` erases a member, it calls `reservationManager.removeReservationsByMember()` to delete that member's reservations (and release or promote any held book), and clears any completed session borrow records referencing that member. Likewise, `Library::removeBook()` blocks deleting any book still referenced by reservations or borrowing records. We verified this with ASan, `test/test_borrow_reservation.cpp` (TC-V31/TC-V32), and `run_system_tests.py` (MM24).

---

## 7. Quick Self-Check Questions (For Teammates)

1. **Why is adding a 5-parameter `Reservation` constructor called *overloading* instead of *overriding*?**  
   **Answer:** Both constructors are inside the same `Reservation` class with different parameter lists and no inheritance involved. Overriding only happens when a derived class redefines a `virtual` function from a base class.
2. **Why do we use `books[i].get()` instead of `std::move(books[i])` in `Library::findBookById()`?**  
   **Answer:** `findBookById()` only lends temporary access to the book. Calling `std::move()` would take ownership away from `Library::books` and leave a `nullptr` in the vector.
3. **Why is `&` required in `for (const auto& book : books)` inside `FileManager::saveBooks()`?**  
   **Answer:** Without `&`, C++ tries to copy each `std::unique_ptr<Book>`, which causes a compile error because `unique_ptr` cannot be copied.
4. **If `Library` destroys a `std::unique_ptr<Member>`, do raw `Member*` pointers inside `Reservation` automatically turn into `nullptr`?**  
   **Answer:** No. They become dangling pointers pointing to freed memory, so the owner (`Library`) must always clear or block active references before erasing a `unique_ptr`.

---

## 8. What We Learned

Working on `FileManager` helped us finally connect how smart pointers and OOP work together in real C++ code. At first, I was unsure what a `std::unique_ptr` actually is and what it holds—I wondered if it only stored a book ID or if each split field from the text file went into the vector separately. After tracing `loadBooks()` step by step, it clicked that a `std::unique_ptr<Book>` is an owning wrapper around a memory address pointing to one complete `Book` object on the heap, with its ID, title, author, and availability all encapsulated inside that single class instance. Once a line from `Books.txt` is parsed and built into a full `Book` object, pushing it into `std::vector<std::unique_ptr<Book>>` with `std::move()` hands ownership cleanly to the container without copying the object or needing manual `delete` calls, making both RAII and OOP feel much more concrete than just reading about them in theory.

## 9. AI declaration
We used Google Gemini to assist in preparing and polishing this learning material.
