#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <string>
#include "Book.h"
#include "Member.h"

// Core system that manages books, members, and issue/return operations.
// Handles persistence to disk so data survives between runs.
class Library {
private:
    std::vector<Book> books;
    std::vector<Member> members;

    std::string booksFilePath;
    std::string membersFilePath;

    int nextBookId() const;
    int nextMemberId() const;

    Book* findBookById(int id);
    Member* findMemberById(int id);

public:
    Library(const std::string& booksFile, const std::string& membersFile);

    void loadData();
    void saveData() const;

    // Book operations
    void addBook(const std::string& title, const std::string& author, const std::string& isbn);
    bool removeBook(int bookId);
    void listBooks() const;
    std::vector<Book> searchByTitle(const std::string& keyword) const;
    std::vector<Book> searchByAuthor(const std::string& keyword) const;

    // Member operations
    void addMember(const std::string& name, const std::string& email);
    void listMembers() const;

    // Transactions
    bool issueBook(int bookId, int memberId);
    bool returnBook(int bookId, int memberId);
};

#endif
