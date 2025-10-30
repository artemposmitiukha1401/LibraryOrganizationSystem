#include "Reader.h"
#include "Book.h"
#include "Library.h"
#include <iostream>

Library::Library(const std::string &name) {
    this->name = name;
}

void Library::SearchByTitle(const std::string &title) const {
      try {
          if (books_list == nullptr || books_count == 0)
              throw std::runtime_error("Invalid arr info");
          for (int i = 0; i < books_count; i++) {
              if (books_list[i].GetTitle() == title) {
                  books_list[i].PrintBookInfo();
                  return;
              }
          }
          std::cout << title << " not found\n";
      }
    catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
    }
}


void Library::SearchByAuthor(const std::string &author) const{
    try {
        if (books_list == nullptr || books_count == 0)
            throw std::runtime_error("Invalid arr info");
        bool isFound = false;
        for (int i = 0; i < books_count; i++) {
            if (books_list[i].GetAuthor() == author) {
                books_list[i].PrintBookInfo();
                isFound = true;
            }
        }
        if (!isFound) std::cout << author << " has no books in library\n";
    }
    catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
    }
}

void Library::SearchByGenre(const Genre genre) const{
    bool isFound = false;
    for (int i = 0; i < books_count; i++) {
        if (books_list[i].GetGenre() == genre) {
            books_list[i].PrintBookInfo();
            isFound = true;
        }

    }
    if (!isFound) std::cout << "No books in genre: " << GenreToString(genre) << "\n";
}

void Library::PrintLibrary() const{
    for (int i = 0; i < books_count; i++)
        books_list[i].PrintBookInfo();
}

void Library::PrintReaders() const {
    for (int i = 0; i < readers_count; i++)
        readers_list[i].PrintReader();
}
void Library::FindTopReader() const {
    try {
        if (readers_list == nullptr || readers_count == 0)
            throw std::runtime_error("No readers in library");

        int top_reader_index = 0;
        for (int i = 1; i < readers_count; i++) {
            if (readers_list[i].GetVisitsCount() > readers_list[top_reader_index].GetVisitsCount())
                top_reader_index = i;
        }
        readers_list[top_reader_index].PrintReader();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}


void Library::AddBookToLibrary(const Book& book) {
    if (books_list == nullptr) {
        books_list = new Book[1];
        books_list[0] = book;
        books_count = 1;
        return;
    }

    Book* buffer_arr = new Book[books_count + 1];
    for (int i = 0; i < books_count; i++)
        buffer_arr[i] = books_list[i];
    buffer_arr[books_count] = book;
    books_count++;
    delete[] books_list;
    books_list = buffer_arr;
}

void Library::RemoveBookFromLibrary(const Book& book){
    try {
        if (books_list == nullptr || books_count == 0)
            throw std::runtime_error("Invalid arr info");
        int removed_book_index = -1;
        for (int i = 0; i < books_count; i++) {
            if (books_list[i] == book) {
                removed_book_index = i;
                break;
            }
        }
        if (removed_book_index == -1) {
           throw std::runtime_error("Book not found");
        }

        if (books_count == 1) {
            delete[] books_list;
            books_list = nullptr;
            books_count = 0;
            return;
        }

        Book* buffer_arr = new Book[books_count - 1];
        int j = 0;
        for (int i = 0; i < books_count; i++) {
            if (i != removed_book_index) {
                buffer_arr[j++] = books_list[i];
            }
        }
        delete[] books_list;
        books_list = buffer_arr;
        books_count--;
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}


void Library::AddReaderToLibrary(const Reader& reader) {
    if (readers_list == nullptr) {
        readers_list = new Reader[1];
        readers_list[0] = reader;
        readers_count = 1;
        return;
    }

    Reader* buffer_arr = new Reader[readers_count + 1];
    for (int i = 0; i < readers_count; i++)
        buffer_arr[i] = readers_list[i];
    buffer_arr[readers_count] = reader;
    readers_count++;
    delete[] readers_list;
    readers_list = buffer_arr;
}

void Library::RemoveReaderFromLibrary(const Reader& reader) {
    try {
        if (readers_list == nullptr || readers_count == 0)
            throw std::runtime_error("No readers in library");
        int removed_reader_index = -1;
        for (int i = 0; i < readers_count; i++) {
            if (readers_list[i] == reader) {
                removed_reader_index = i;
                break;
            }
        }
        if (removed_reader_index == -1) {
            throw std::runtime_error("Reader not found");
        }

        if (readers_count == 1) {
            delete[] readers_list;
            readers_list = nullptr;
            readers_count = 0;
            return;
        }

        Reader* buffer_arr = new Reader[readers_count - 1];
        int j = 0;
        for (int i = 0; i < readers_count; i++) {
            if (i != removed_reader_index) {
                buffer_arr[j++] = readers_list[i];
            }
        }
        delete[] readers_list;
        readers_list = buffer_arr;
        readers_count--;
    }
    catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }
}
