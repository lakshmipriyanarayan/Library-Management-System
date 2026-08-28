#include "Member.h"
#include <sstream>
#include <iostream>
#include <algorithm>

Member::Member() : id(0), name(""), email("") {}

Member::Member(int id, const std::string& name, const std::string& email)
    : id(id), name(name), email(email) {}

int Member::getId() const { return id; }
std::string Member::getName() const { return name; }
std::string Member::getEmail() const { return email; }
const std::vector<int>& Member::getBorrowedBooks() const { return borrowedBookIds; }

void Member::borrowBook(int bookId) {
    borrowedBookIds.push_back(bookId);
}

void Member::returnBook(int bookId) {
    borrowedBookIds.erase(
        std::remove(borrowedBookIds.begin(), borrowedBookIds.end(), bookId),
        borrowedBookIds.end());
}

bool Member::hasBorrowed(int bookId) const {
    return std::find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId)
           != borrowedBookIds.end();
}

std::string Member::toFileLine() const {
    std::ostringstream oss;
    oss << id << "|" << name << "|" << email << "|";
    for (size_t i = 0; i < borrowedBookIds.size(); ++i) {
        oss << borrowedBookIds[i];
        if (i + 1 < borrowedBookIds.size()) oss << ",";
    }
    return oss.str();
}

Member Member::fromFileLine(const std::string& line) {
    std::stringstream ss(line);
    std::string idStr, name, email, borrowedStr;

    std::getline(ss, idStr, '|');
    std::getline(ss, name, '|');
    std::getline(ss, email, '|');
    std::getline(ss, borrowedStr, '|');

    Member m(idStr.empty() ? 0 : std::stoi(idStr), name, email);

    std::stringstream bs(borrowedStr);
    std::string token;
    while (std::getline(bs, token, ',')) {
        if (!token.empty()) m.borrowBook(std::stoi(token));
    }
    return m;
}

void Member::print() const {
    std::cout << "ID: " << id << " | Name: " << name << " | Email: " << email
               << " | Books borrowed: " << borrowedBookIds.size() << "\n";
}
