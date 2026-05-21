#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <fstream>
#include "Book.hpp"
#include "LibraryCard.hpp"

using namespace library;

// ==================== BOOK TESTS ====================

TEST_CASE("Book default constructor") {
    Book b;
    CHECK(b.getTitle() == "Unknown");
    CHECK(b.getPages() == 0);
    CHECK(b.getCategory() == "Unknown");
    CHECK(b.getAvailability() == true);
}

TEST_CASE("Book category assignment - short") {
    Book b("A", "B", "C", 100);
    CHECK(b.getCategory() == "Short");
}

TEST_CASE("Book category assignment - medium") {
    Book b("A", "B", "C", 300);
    CHECK(b.getCategory() == "Medium");
}

TEST_CASE("Book category assignment - long boundary") {
    Book b("A", "B", "C", 501);
    CHECK(b.getCategory() == "Long");
}

TEST_CASE("Book isLargeBook edge cases") {
    Book b1("A", "B", "C", 500);
    Book b2("A", "B", "C", 501);
    CHECK(b1.isLargeBook() == false);
    CHECK(b2.isLargeBook() == true);
}

TEST_CASE("Book copy constructor deep copy basics") {
    Book b1("A", "B", "C", 200);
    Book b2(b1);

    CHECK(b1.getTitle() == b2.getTitle());
    CHECK(b1.getISBN() == b2.getISBN());
    CHECK(b1.getPages() == b2.getPages());
}

// ==================== AUTHOR TESTS ====================

TEST_CASE("Author static counter increments") {
    int before = Author::getTotalAuthorsCreated();
    Author a1;
    Author a2;
    CHECK(Author::getTotalAuthorsCreated() >= before + 2);
}

// ==================== LIBRARY CARD BASIC TESTS ====================

TEST_CASE("LibraryCard default constructor") {
    LibraryCard c;
    CHECK(c.getMemberName() == "Guest");
    CHECK(c.getBorrowCount() == 0);
}

TEST_CASE("Borrow book increases count") {
    LibraryCard c;
    Book b("A", "B", "C", 100);

    c.borrowBook(b);
    CHECK(c.getBorrowCount() == 1);
}

TEST_CASE("Borrow multiple books") {
    LibraryCard c;
    Book b1("A", "B", "C", 100);
    Book b2("D", "E", "F", 200);

    c.borrowBook(b1);
    c.borrowBook(b2);

    CHECK(c.getBorrowCount() == 2);
}

TEST_CASE("Return book by index shifts array") {
    LibraryCard c;
    Book b1("A", "B", "C", 100);
    Book b2("D", "E", "F", 200);

    c.borrowBook(b1);
    c.borrowBook(b2);

    c.returnBook(0);

    CHECK(c.getBorrowCount() == 1);
    CHECK(c.getBorrowedBooks()[0].getTitle() == "D");
}

TEST_CASE("Return invalid index") {
    LibraryCard c;
    CHECK(c.returnBook(99) == false);
    CHECK(c.returnBook(-1) == false);
}

TEST_CASE("Return book by name success") {
    LibraryCard c;
    Book b("A", "B", "C", 100);

    c.borrowBook(b);

    CHECK(c.returnBook("A") == true);
    CHECK(c.getBorrowCount() == 0);
}

TEST_CASE("Return book by name failure") {
    LibraryCard c;
    CHECK(c.returnBook("NotExist") == false);
}

TEST_CASE("Resize triggers automatically") {
    LibraryCard c("Test", "ID", 1);

    Book b1("A", "B", "C", 100);
    Book b2("D", "E", "F", 200);

    c.borrowBook(b1);
    c.borrowBook(b2); // triggers resize

    CHECK(c.getCapacity() >= 2);
    CHECK(c.getBorrowCount() == 2);
}

// ==================== EDGE CASES ====================

TEST_CASE("Clear resets borrow count") {
    LibraryCard c;
    Book b("A", "B", "C", 100);

    c.borrowBook(b);
    c.clear();

    CHECK(c.getBorrowCount() == 0);
}

TEST_CASE("Clear does not break reuse") {
    LibraryCard c;
    Book b("A", "B", "C", 100);

    c.borrowBook(b);
    c.clear();
    c.borrowBook(b);

    CHECK(c.getBorrowCount() == 1);
}

TEST_CASE("Find borrowed book success") {
    LibraryCard c;
    Book b("FindMe", "B", "C", 100);

    c.borrowBook(b);

    Book* found = c.findBorrowedBook("FindMe");
    CHECK(found != nullptr);
    CHECK(found->getTitle() == "FindMe");
}

TEST_CASE("Find borrowed book failure") {
    LibraryCard c;
    CHECK(c.findBorrowedBook("X") == nullptr);
}

TEST_CASE("Total borrowed pages calculation") {
    LibraryCard c;

    Book b1("A", "B", "C", 100);
    Book b2("D", "E", "F", 200);

    c.borrowBook(b1);
    c.borrowBook(b2);

    CHECK(c.getTotalBorrowedPages() == 300);
}

TEST_CASE("Compare borrow count friend function") {
    LibraryCard c1("A", "1", 5);
    LibraryCard c2("B", "2", 5);

    Book b("X", "Y", "Z", 100);

    c1.borrowBook(b);
    c1.borrowBook(b);
    c2.borrowBook(b);

    CHECK(compareByBorrowCount(c1, c2) == true);
}