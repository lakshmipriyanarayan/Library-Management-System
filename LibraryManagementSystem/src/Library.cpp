#include "Library.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

Library::Library(const std::string& booksFile, const std::string& membersFile)
    : booksFilePath(booksFile), membersFilePath(membersFile) {}

int Library::nextBookId() const {
    int maxId = 0;
    for (const auto& b : books) maxId = std::max(maxId, b.getId());
    return maxId + 1;
}

int Library::nextMemberId() const {
    int maxId = 0;
    for (const auto& m : members) maxId = std::max(maxId, m.getId());
    return maxId + 1;
}

Book* Library::findBookById(int id) {
    for (auto& b : books) if (b.getId() == id) return &b;
    return nullptr;
}

Member* Library::findMemberById(int id) {
    for (auto& m : members) if (m.getId() == id) return &m;
    return nullptr;
}

void Library::loadData() {
    books.clear();
    members.clear();

    std::ifstream bf(booksFilePath);
    std::string line;
    if (bf.is_open()) {
        while (std::getline(bf, line)) {
            if (!line.empty()) books.push_back(Book::fromFileLine(line));
        }
        bf.close();
    }

    std::ifstream mf(membersFilePath);
    if (mf.is_open()) {
        while (std::getline(mf, line)) {
            if (!line.empty()) members.push_back(Member::fromFileLine(line));
        }
        mf.close();
    }
}

void Library::saveData() const {
    std::ofstream bf(booksFilePath, std::ios::trunc);
    for (const auto& b : books) bf << b.toFileLine() << "\n";
    bf.close();

    std::ofstream mf(membersFilePath, std::ios::trunc);
    for (const auto& m : members) mf << m.toFileLine() << "\n";
    mf.close();
}

void Library::addBook(const std::string& title, const std::string& author, const std::string& isbn) {
    Book b(nextBookId(), title, author, isbn, false);
    books.push_back(b);
    saveData();
    std::cout << "Book added with ID " << b.getId() << "\n";
}

bool Library::removeBook(int bookId) {
    auto it = std::remove_if(books.begin(), books.end(),
        [bookId](const Book& b) { return b.getId() == bookId; });
    if (it == books.end()) return false;
    books.erase(it, books.end());
    saveData();
    return true;
}

void Library::listBooks() const {
    if (books.empty()) {
        std::cout << "No books in catalog.\n";
        return;
    }
    std::cout << std::left << std::setw(5) << "ID" << std::setw(30) << "Title"
               << std::setw(20) << "Author" << std::setw(15) << "ISBN" << "Status\n";
    std::cout << std::string(80, '-') << "\n";
    for (const auto& b : books) b.print();
}

std::vector<Book> Library::searchByTitle(const std::string& keyword) const {
    std::vector<Book> results;
    for (const auto& b : books) {
        std::string title = b.getTitle();
        std::string lowerTitle = title, lowerKey = keyword;
        std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
        std::transform(lowerKey.begin(), lowerKey.end(), lowerKey.begin(), ::tolower);
        if (lowerTitle.find(lowerKey) != std::string::npos) results.push_back(b);
    }
    return results;
}

std::vector<Book> Library::searchByAuthor(const std::string& keyword) const {
    std::vector<Book> results;
    for (const auto& b : books) {
        std::string author = b.getAuthor();
        std::string lowerAuthor = author, lowerKey = keyword;
        std::transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(), ::tolower);
        std::transform(lowerKey.begin(), lowerKey.end(), lowerKey.begin(), ::tolower);
        if (lowerAuthor.find(lowerKey) != std::string::npos) results.push_back(b);
    }
    return results;
}

void Library::addMember(const std::string& name, const std::string& email) {
    Member m(nextMemberId(), name, email);
    members.push_back(m);
    saveData();
    std::cout << "Member added with ID " << m.getId() << "\n";
}

void Library::listMembers() const {
    if (members.empty()) {
        std::cout << "No members registered.\n";
        return;
    }
    for (const auto& m : members) m.print();
}

bool Library::issueBook(int bookId, int memberId) {
    Book* book = findBookById(bookId);
    Member* member = findMemberById(memberId);

    if (!book || !member) {
        std::cout << "Invalid book ID or member ID.\n";
        return false;
    }
    if (book->isIssued()) {
        std::cout << "Book is already issued to another member.\n";
        return false;
    }

    book->setIssued(true);
    member->borrowBook(bookId);
    saveData();
    return true;
}

bool Library::returnBook(int bookId, int memberId) {
    Book* book = findBookById(bookId);
    Member* member = findMemberById(memberId);

    if (!book || !member) {
        std::cout << "Invalid book ID or member ID.\n";
        return false;
    }
    if (!member->hasBorrowed(bookId)) {
        std::cout << "This member did not borrow this book.\n";
        return false;
    }

    book->setIssued(false);
    member->returnBook(bookId);
    saveData();
    return true;
}
