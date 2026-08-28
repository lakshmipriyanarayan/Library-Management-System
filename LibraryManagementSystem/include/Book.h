#ifndef BOOK_H
#define BOOK_H

#include <string>

// Represents a single book in the library catalog.
class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string isbn;
    bool issued;

public:
    Book();
    Book(int id, const std::string& title, const std::string& author,
         const std::string& isbn, bool issued = false);

    // Getters
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getIsbn() const;
    bool isIssued() const;

    // Setters
    void setIssued(bool status);

    // Serialize/deserialize for file storage (pipe-delimited line)
    std::string toFileLine() const;
    static Book fromFileLine(const std::string& line);

    void print() const;
};

#endif
