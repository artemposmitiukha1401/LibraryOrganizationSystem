#include <iostream>
#include "Book.h"
#include "Library.h"
#include "Reader.h"

int main() {
    srand(time(nullptr));
    Library library("ITStep");
    // library.FindTopReader();
    Book test_book{"Dune", "Frank Herbert", Genre::ScienceFiction};
    Book test_book2{"dfsgfd", "fdsgf", Genre::ScienceFiction};
    Book test_book3{"dfsfgf", "dfsg", Genre::ScienceFiction};
    Book test_book4{"sfgfdgf", "fsgfsdg", Genre::Biography};
    library.AddBookToLibrary(test_book);
    library.AddBookToLibrary(test_book2);
    library.AddBookToLibrary(test_book3);
    library.AddBookToLibrary(test_book4);
    // library.PrintLibrary();
    Reader test_reader{"Artem Posmitiukha"};

    library.AddReaderToLibrary(test_reader);
    test_reader.TakeBook(&test_book);
    test_reader.TakeBook(&test_book2);
    test_reader.TakeBook(&test_book3);
    test_reader.PrintTakenBooks();
    library.SearchByTitle("Dune");




    return 0;
}
