#include <iostream>
#include <limits>
#include "Library.h"

// Clears bad input state and discards the rest of the current line.
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "Please enter a valid number: ";
        clearInput();
    }
    clearInput();
    return value;
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

void printMenu() {
    std::cout << "\n===== Library Management System =====\n";
    std::cout << "1. Add Book\n";
    std::cout << "2. Remove Book\n";
    std::cout << "3. List All Books\n";
    std::cout << "4. Search Book by Title\n";
    std::cout << "5. Search Book by Author\n";
    std::cout << "6. Add Member\n";
    std::cout << "7. List All Members\n";
    std::cout << "8. Issue Book\n";
    std::cout << "9. Return Book\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    Library library("data/books.txt", "data/members.txt");
    library.loadData();

    bool running = true;
    while (running) {
        printMenu();
        int choice;
        std::cin >> choice;
        clearInput();

        switch (choice) {
            case 1: {
                std::string title = readLine("Title: ");
                std::string author = readLine("Author: ");
                std::string isbn = readLine("ISBN: ");
                library.addBook(title, author, isbn);
                break;
            }
            case 2: {
                int id = readInt("Book ID to remove: ");
                if (library.removeBook(id))
                    std::cout << "Book removed.\n";
                else
                    std::cout << "Book not found.\n";
                break;
            }
            case 3:
                library.listBooks();
                break;
            case 4: {
                std::string keyword = readLine("Title keyword: ");
                auto results = library.searchByTitle(keyword);
                if (results.empty()) std::cout << "No matches found.\n";
                for (const auto& b : results) b.print();
                break;
            }
            case 5: {
                std::string keyword = readLine("Author keyword: ");
                auto results = library.searchByAuthor(keyword);
                if (results.empty()) std::cout << "No matches found.\n";
                for (const auto& b : results) b.print();
                break;
            }
            case 6: {
                std::string name = readLine("Member name: ");
                std::string email = readLine("Member email: ");
                library.addMember(name, email);
                break;
            }
            case 7:
                library.listMembers();
                break;
            case 8: {
                int bookId = readInt("Book ID to issue: ");
                int memberId = readInt("Member ID: ");
                if (library.issueBook(bookId, memberId))
                    std::cout << "Book issued successfully.\n";
                break;
            }
            case 9: {
                int bookId = readInt("Book ID to return: ");
                int memberId = readInt("Member ID: ");
                if (library.returnBook(bookId, memberId))
                    std::cout << "Book returned successfully.\n";
                break;
            }
            case 0:
                running = false;
                std::cout << "Goodbye!\n";
                break;
            default:
                std::cout << "Invalid option, try again.\n";
        }
    }

    return 0;
}
