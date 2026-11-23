#include "Library.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <cctype>

// ==================== Input Validation Helpers ====================

int getValidInt(const std::string& prompt) {
    std::string line;
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            continue;
        }
        std::istringstream iss(line);
        char extra;
        if ((iss >> value) && !(iss >> extra)) {
            return value;
        }
        std::cout << "Invalid input. Please enter a valid integer.\n";
    }
}

std::string getNonEmptyLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            std::cin.clear();
            continue;
        }
        std::size_t first = line.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            std::size_t last = line.find_last_not_of(" \t\r\n");
            return line.substr(first, last - first + 1);
        }
        std::cout << "Input cannot be empty. Please try again.\n";
    }
}

std::string getValidMemberID(const std::string& prompt) {
    while (true) {
        std::string id = getNonEmptyLine(prompt);
        bool valid = (id.length() >= 2 && id[0] == 'M');
        for (std::size_t i = 1; i < id.length() && valid; ++i) {
            if (!std::isdigit(static_cast<unsigned char>(id[i]))) {
                valid = false;
            }
        }
        if (valid) {
            return id;
        }
        std::cout << "Invalid Member ID format. Please use 'M' followed by numbers (e.g., M001).\n";
    }
}
// ==================== Submenus ====================

void bookMenu(Library& library) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n========== Book Management ==========\n"
                  << "1. Add Book\n"
                  << "2. Remove Book\n"
                  << "3. Search Book by Title\n"
                  << "4. Display All Books\n"
                  << "5. Display Available Books\n"
                  << "0. Back to Main Menu\n"
                  << "=====================================\n";
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                int id = getValidInt("Enter Book ID (integer): ");
                std::string title = getNonEmptyLine("Enter Book Title: ");
                std::string author = getNonEmptyLine("Enter Book Author: ");
                library.addBook(id, title, author);
                break;
            }
            case 2: {
                int id = getValidInt("Enter Book ID to remove: ");
                library.removeBook(id);
                break;
            }
            case 3: {
                std::string keyword = getNonEmptyLine("Enter title keyword to search: ");
                library.searchBookByTitle(keyword);
                break;
            }
            case 4:
                library.displayAllBooks();
                break;
            case 5:
                library.displayAvailableBooks();
                break;
            case 0:
                break;
            default:
                std::cout << "Invalid option. Please select 0-5.\n";
        }
    }
}

void memberMenu(Library& library) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n========= Member Management =========\n"
                  << "1. Register Member\n"
                  << "2. Remove Member\n"
                  << "3. Update Member Name\n"
                  << "4. Display All Members\n"
                  << "5. View Member Details\n"
                  << "0. Back to Main Menu\n"
                  << "=====================================\n";
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                std::string id = getValidMemberID("Enter Member ID (e.g., M001): ");
                std::string name = getNonEmptyLine("Enter Member Name: ");
                library.addMember(id, name);
                break;
            }
            case 2: {
                std::string id = getNonEmptyLine("Enter Member ID to remove: ");
                library.removeMember(id);
                break;
            }
            case 3: {
                std::string id = getNonEmptyLine("Enter Member ID: ");
                std::string newName = getNonEmptyLine("Enter New Name: ");
                library.updateMemberName(id, newName);
                break;
            }
            case 4:
                library.displayAllMembers();
                break;
            case 5: {
                std::string id = getNonEmptyLine("Enter Member ID: ");
                library.displayMemberDetails(id);
                break;
            }
            case 0:
                break;
            default:
                std::cout << "Invalid option. Please select 0-5.\n";
        }
    }
}

void borrowReturnMenu(Library& library) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n======= Borrowing & Returning =======\n"
                  << "1. Borrow Book\n"
                  << "2. Return Book\n"
                  << "3. View Session Borrow Records\n"
                  << "0. Back to Main Menu\n"
                  << "=====================================\n";
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                std::string memberId = getNonEmptyLine("Enter Member ID: ");
                int bookId = getValidInt("Enter Book ID: ");
                library.borrowBook(memberId, bookId);
                break;
            }
            case 2: {
                std::string memberId = getNonEmptyLine("Enter Member ID: ");
                int bookId = getValidInt("Enter Book ID: ");
                library.returnBook(memberId, bookId);
                break;
            }
            case 3:
                library.displayBorrowRecords();
                break;
            case 0:
                break;
            default:
                std::cout << "Invalid option. Please select 0-3.\n";
        }
    }
}

void reservationMenu(Library& library) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n====== Reservation Management =======\n"
                  << "1. Reserve Book\n"
                  << "2. Cancel Reservation\n"
                  << "3. Collect Reserved Book\n"
                  << "4. Check & Expire Overdue Reservations\n"
                  << "5. Display All Reservations\n"
                  << "0. Back to Main Menu\n"
                  << "=====================================\n";
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                std::string memberId = getNonEmptyLine("Enter Member ID: ");
                int bookId = getValidInt("Enter Book ID: ");
                library.reserveBook(memberId, bookId);
                break;
            }
            case 2: {
                std::string memberId = getNonEmptyLine("Enter Member ID: ");
                int bookId = getValidInt("Enter Book ID: ");
                library.cancelReservation(memberId, bookId);
                break;
            }
            case 3: {
                std::string memberId = getNonEmptyLine("Enter Member ID: ");
                int bookId = getValidInt("Enter Book ID: ");
                library.collectReservation(memberId, bookId);
                break;
            }
            case 4:
                library.expireReservations();
                break;
            case 5:
                library.displayAllReservations();
                break;
            case 0:
                break;
            default:
                std::cout << "Invalid option. Please select 0-5.\n";
        }
    }
}

// ==================== Main Entry Point ====================

int main() {
    Library library;
    std::cout << "==========================================\n"
              << "   Welcome to Library Management System   \n"
              << "==========================================\n";
    library.loadAllData();

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n============= Main Menu =============\n"
                  << "1. Book Management\n"
                  << "2. Member Management\n"
                  << "3. Borrowing & Returning\n"
                  << "4. Reservation Management\n"
                  << "5. Save Data\n"
                  << "0. Save & Exit\n"
                  << "=====================================\n";
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1:
                bookMenu(library);
                break;
            case 2:
                memberMenu(library);
                break;
            case 3:
                borrowReturnMenu(library);
                break;
            case 4:
                reservationMenu(library);
                break;
            case 5:
                library.saveAllData();
                break;
            case 0:
                library.saveAllData();
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid option. Please select 0-5.\n";
        }
    }

    return 0;
}
