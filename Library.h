#ifndef LIBRARY_ORGANIZATION_LIBRARY_H
#define LIBRARY_ORGANIZATION_LIBRARY_H
#include <iostream>
#include "Book.h"
class Book;

class Library {
    std::string name;
    Book* books_list = nullptr;
    int books_count = 0;
    Reader *readers_list = nullptr;
    int readers_count = 0;


    std::string GenreToString(Genre genre) const {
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

public:
    Library(const std::string &name);
    void AddToLibrary();
    void RemoveFromLibrary();
    void SearchByTitle(const std::string &title) const;
    void SearchByAuthor(const std::string &author) const;
    void SearchByGenre(const Genre genre) const;
    void PrintLibrary() const;
    void PrintReaders() const;
    void FindTopReader() const;
    void RemoveBookFromLibrary(const Book& book);
    void AddBookToLibrary(const Book& book);

    void RemoveReaderFromLibrary(const Reader& reader);
    void AddReaderToLibrary(const Reader& reader);

    ~Library() {
        delete[] books_list;
        books_list = nullptr;
        delete[] readers_list;
        readers_list = nullptr;
    }
};


#endif