#include "Book.h"
#include "Reader.h"
#include <iostream>
#include <ostream>

std::string Book::GenreToString(Genre genre) {
    switch (genre) {
        case Genre::Fiction:         return "Fiction";
        case Genre::NonFiction:      return "Non-Fiction";
        case Genre::Mystery:         return "Mystery";
        case Genre::Fantasy:         return "Fantasy";
        case Genre::ScienceFiction:  return "Science Fiction";
        case Genre::Romance:         return "Romance";
        case Genre::Historical:      return "Historical";
        case Genre::Thriller:        return "Thriller";
        case Genre::Biography:       return "Biography";
        case Genre::SelfHelp:        return "Self-Help";
        case Genre::None:            return "None";
        default:                     return "Unknown";
    }
}

Book::Book(const std::string &title, const std::string &author, Genre genre) {
    this->title = title;
    this->author = author;
    this->genre = genre;
}

void Book::PrintBookInfo() const {
    std::cout << "TITLE: " << this->title
        << "\nAUTHOR: " << this->author
        << "\nGENRE: " << GenreToString(this->genre);
    this->isTaken ? std::cout << "\nTAKEN\n" : std::cout << "\nFREE\n";
    std::cout << std::endl;
}

Book::Book(const Book &book) {
    this->title = book.title;
    this->author = book.author;
    this->genre = book.genre;
    this->isTaken = book.isTaken;
}

void Book::SetCurrentReader(Reader *reader) {
    current_reader = reader;
}

bool Book::operator==(const Book &book) const {
    return (this->title == book.GetTitle() && this->author == book.GetAuthor() && this->genre == book.GetGenre());
}

bool Book::operator==(Book *book) const {
    return (this->title == book->GetTitle() && this->author == book->GetAuthor() && this->genre == book->GetGenre());
}
