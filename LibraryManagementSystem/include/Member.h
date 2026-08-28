#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>

// Represents a library member who can borrow books.
class Member {
private:
    int id;
    std::string name;
    std::string email;
    std::vector<int> borrowedBookIds;

public:
    Member();
    Member(int id, const std::string& name, const std::string& email);

    int getId() const;
    std::string getName() const;
    std::string getEmail() const;
    const std::vector<int>& getBorrowedBooks() const;

    void borrowBook(int bookId);
    void returnBook(int bookId);
    bool hasBorrowed(int bookId) const;

    std::string toFileLine() const;
    static Member fromFileLine(const std::string& line);

    void print() const;
};

#endif
