#include "Book.h"
#include <sstream>
#include <iostream>
#include <iomanip>

Book::Book() : id(0), title(""), author(""), isbn(""), issued(false) {}

Book::Book(int id, const std::string& title, const std::string& author,
           const std::string& isbn, bool issued)
    : id(id), title(title), author(author), isbn(isbn), issued(issued) {}

int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getIsbn() const { return isbn; }
bool Book::isIssued() const { return issued; }

void Book::setIssued(bool status) { issued = status; }

std::string Book::toFileLine() const {
    std::ostringstream oss;
    oss << id << "|" << title << "|" << author << "|" << isbn << "|" << (issued ? 1 : 0);
    return oss.str();
}

Book Book::fromFileLine(const std::string& line) {
    std::stringstream ss(line);
    std::string idStr, title, author, isbn, issuedStr;

    std::getline(ss, idStr, '|');
    std::getline(ss, title, '|');
    std::getline(ss, author, '|');
    std::getline(ss, isbn, '|');
    std::getline(ss, issuedStr, '|');

    int id = idStr.empty() ? 0 : std::stoi(idStr);
    bool issued = (issuedStr == "1");

    return Book(id, title, author, isbn, issued);
}

void Book::print() const {
    std::cout << std::left
               << std::setw(5) << id
               << std::setw(30) << title
               << std::setw(20) << author
               << std::setw(15) << isbn
               << (issued ? "Issued" : "Available") << "\n";
}
