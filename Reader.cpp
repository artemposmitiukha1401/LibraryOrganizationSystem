#include "Reader.h"
#include "Book.h"
#include <iostream>

std::string Reader::GenerateID() {
    constexpr int ID_LENGTH = 10;
    const char chars[] = {
        '0','1','2','3','4','5','6','7','8','9',
        'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
        'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'
    };

    std::string id;
    for (int i = 0; i < ID_LENGTH; i++) {
        constexpr int CHARS_COUNT = 62;
        id += chars[rand() % CHARS_COUNT];
    }

    return id;
}

Reader::Reader(const std::string &full_name) {
    this->full_name = full_name;
    id = GenerateID();
}

Reader::Reader(const Reader& other) {
    full_name = other.full_name;
    id = other.id;
    visit_count = other.visit_count;
    taken_books_count = other.taken_books_count;

    if (other.taken_books != nullptr && other.taken_books_count > 0) {
        taken_books = new Book*[taken_books_count];
        for (int i = 0; i < taken_books_count; i++)
            taken_books[i] = other.taken_books[i];
    }
    else
        taken_books = nullptr;

}

Reader& Reader::operator=(const Reader& other) {
    if (this == &other)
        return *this;

    delete[] taken_books;

    full_name = other.full_name;
    id = other.id;
    visit_count = other.visit_count;
    taken_books_count = other.taken_books_count;

    if (other.taken_books != nullptr && other.taken_books_count > 0) {
        taken_books = new Book*[taken_books_count];
        for (int i = 0; i < taken_books_count; i++)
            taken_books[i] = other.taken_books[i];
    }
    else
        taken_books = nullptr;


    return *this;
}

void Reader::TakeBook( Book* book) {
    try {
        if (book == nullptr) {
            throw std::invalid_argument("Book pointer is null");
        }
        if (book->IsTaken() || taken_books_count == 3)
           throw std::runtime_error("Invalid book info");

        if (taken_books == nullptr) {
            taken_books = new Book*[1];
            taken_books[0] = book;
            book->Take();
            book->SetCurrentReader(this);
            taken_books_count = 1;
            visit_count++;
            return;
        }

        Book** buffer_arr = new Book*[taken_books_count + 1];
        for (int i = 0; i < taken_books_count; i++)
            buffer_arr[i] = taken_books[i];
        buffer_arr[taken_books_count] = book;
        taken_books_count++;
        delete[] taken_books;
        taken_books = buffer_arr;
        book->SetCurrentReader(this);
        visit_count++;
        book->Take();
    }
    catch (std::exception &e) {
        std::cerr << e.what() << "\n";
    }
}
void Reader::PassBook(Book* book) {
    try {
        int passed_book_index = -1;
        for (int i = 0; i < taken_books_count; i++) {
            if (taken_books[i] == book) {
                passed_book_index = i;
                break;
            }
        }
        if (passed_book_index == -1) {
            throw std::runtime_error("Book not found");
        }

        if (taken_books_count == 1) {
            delete[] taken_books;
            taken_books = nullptr;
            taken_books_count = 0;
            book->Pass();
            book->SetCurrentReader(nullptr);
            return;
        }

        Book** buffer_arr = new Book*[taken_books_count - 1];
        int j = 0;
        for (int i = 0; i < taken_books_count; i++) {
            if (i != passed_book_index) {
                buffer_arr[j++] = taken_books[i];
            }
        }
        delete[] taken_books;
        taken_books = buffer_arr;
        taken_books_count--;
        visit_count++;
        book->SetCurrentReader(nullptr);
        book->Pass();
    }
    catch (std::exception &e){
        std::cerr << e.what() << "\n";
    }
}

void Reader::PrintTakenBooks() const {
    for (int i = 0; i < taken_books_count; i++)
        taken_books[i]->PrintBookInfo();
}

bool Reader::operator==(const Reader &reader) const {
    return full_name == reader.full_name && id == reader.id;
}

void Reader::PrintReader() const {
    std::cout << "READER ID: " << id
    << "\nNAME: " << full_name
    << "\nVISIT COUNT: " << visit_count << std::endl;
    std::cout << std::endl;
}
