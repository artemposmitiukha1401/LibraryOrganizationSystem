#ifndef LIBRARY_ORGANIZATION_BOOK_H
#define LIBRARY_ORGANIZATION_BOOK_H
#include <string>

#include "Reader.h"

class Reader;

enum class Genre {
    Fiction, NonFiction, Mystery, Fantasy,
    ScienceFiction,Romance, Historical,
    Thriller,Biography, SelfHelp, None
};


class Book {
    std::string title;
    std::string author;
    Genre genre = Genre::None;
    bool isTaken = false;
    Reader *current_reader = nullptr;

    static std::string GenreToString(Genre genre);
public:
    Book() = default;
    Book(const std::string &title, const std::string &author, Genre genre);
    void PrintBookInfo() const;

    Book(const Book& book);
    void SetCurrentReader(Reader *reader);

    std::string GetTitle() const { return title; }
    std::string GetAuthor() const { return author; }
    Genre GetGenre() const { return genre; }
    bool IsTaken() const { return isTaken; }

    void Take() { isTaken = true; }
    void Pass() { isTaken = false; }

    bool operator==(const Book& book) const;
    bool operator==(Book* book) const;


    ~Book() = default;
};


#endif