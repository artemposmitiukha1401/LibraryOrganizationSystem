#ifndef LIBRARY_ORGANIZATION_READER_H
#define LIBRARY_ORGANIZATION_READER_H
#include <string>


class Book;

class Reader {
     std::string id;
    std::string full_name;
    int visit_count = 0;
    int taken_books_count = 0;
    Book** taken_books = nullptr;

    static std::string GenerateID();
    public:
    Reader& operator=(const Reader& other);
    Reader(const Reader& other);
    Reader() = default;
    Reader(const std::string &full_name);
    void TakeBook(Book* book);
    int GetVisitsCount() const { return visit_count; }
    void PassBook(Book* book);
    void PrintTakenBooks() const;
    bool operator==(const Reader& reader) const;
    void PrintReader() const;
    ~Reader() {
        delete[] taken_books;
    }
};


#endif