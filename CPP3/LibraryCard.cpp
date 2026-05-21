#include "LibraryCard.hpp"
#include <iostream>
#include <span>
#include <algorithm>

using namespace std;
using namespace library;

namespace library{
    

    int LibraryCard::totalCardsIssued = 0; 

    /* CONSTRUCTORS & DESTRUCTOR */

    // Default constructor
    LibraryCard::LibraryCard()
     : memberName("Guest")
     , memberID("Unknown")
     , borrowCount(0)
     , capacity(DEFAULT_CAPACITY)
     , borrowedBooks(new Book[DEFAULT_CAPACITY])
    {
        totalCardsIssued++;
    }

    // Constructor with parameters
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    LibraryCard::LibraryCard(string memberName, string memberID, size_t capacityVal) 
        : memberName(std::move(memberName))
        , memberID(std::move(memberID))
        , borrowCount(0)
        , capacity(capacityVal)
        , borrowedBooks(new Book[capacityVal])
    { 
        totalCardsIssued++;
    }

    // Copy constructor
    LibraryCard::LibraryCard(const LibraryCard& other) 
        : memberName(other.memberName)
        , memberID(other.memberID)
        , borrowCount(other.borrowCount)
        , capacity(other.capacity) 
        , borrowedBooks(new Book[other.capacity])
    {
        span<const Book> otherBooks(other.borrowedBooks, static_cast<size_t>(other.borrowCount));
        span<Book> thisBooks(borrowedBooks, static_cast<size_t>(borrowCount));
        copy(otherBooks.begin(), otherBooks.end(), thisBooks.begin());

        totalCardsIssued++;
    }

    // Copy assignment operator
    LibraryCard& LibraryCard::operator=(const LibraryCard& other) {
        if (this == &other) {
            return *this; // Self-assignment check
        }

        memberName = other.memberName;
        memberID = other.memberID;
        borrowCount = other.borrowCount;
        capacity = other.capacity;

        delete[] borrowedBooks; 
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory)
        borrowedBooks = new Book[other.capacity];

        span<const Book> otherBooks(other.borrowedBooks, static_cast<size_t>(other.borrowCount));
        span<Book> thisBooks(borrowedBooks, static_cast<size_t>(borrowCount));
        copy(otherBooks.begin(), otherBooks.end(), thisBooks.begin());

        return *this;
    }

    // Move constructor
    LibraryCard::LibraryCard(LibraryCard&& other) noexcept 
        : memberName(std::move(other.memberName))
        , memberID(std::move(other.memberID))
        , borrowCount(other.borrowCount)
        , capacity(other.capacity)
        , borrowedBooks(other.borrowedBooks) // Take ownership of the array
    {
        other.borrowedBooks = nullptr; 
        other.borrowCount = 0;
        other.capacity = 0;
    }

    // Move assignment operator
    LibraryCard& LibraryCard::operator=(LibraryCard&& other) noexcept{
        if (this == &other) {
            return *this; // Self-assignment check
        }
        memberName = std::move(other.memberName);
        memberID = std::move(other.memberID);
        borrowCount = other.borrowCount;
        capacity = other.capacity;
        borrowedBooks = other.borrowedBooks;
        other.borrowedBooks = nullptr;
        other.borrowCount = 0;
        other.capacity = 0;

        return *this;
    }

    LibraryCard::~LibraryCard() {
        delete[] borrowedBooks; 
    }

    /* OUTLINE GETTERS */
    const Book* LibraryCard::getBorrowedBooks() const {
        return borrowedBooks;
    }
    int LibraryCard::getTotalBorrowedPages() const{
        int totalPages = 0;
        span<const Book> books(borrowedBooks, static_cast<size_t>(borrowCount));
        for (const Book& book : books) {
            totalPages += book.getPages();
        }

        return totalPages;
    }

    /* OUTLINE SETTERS */
    void LibraryCard::setMemberName(string name) {
        this->memberName = std::move(name);
    }
    void LibraryCard::setMemberID(string memId) {
        this->memberID = std::move(memId);
    }
    void LibraryCard::setCapacity(size_t capacity) {
        if (capacity < borrowCount) {
            throw invalid_argument("New capacity cannot be less than current borrow count");
        }
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory)
        Book* newArray = new Book[capacity];

        span<const Book> oldBooks(borrowedBooks, static_cast<size_t>(borrowCount));
        span<Book> newBooks(newArray, capacity);
        copy(oldBooks.begin(), oldBooks.end(), newBooks.begin());

        delete[] borrowedBooks;
        borrowedBooks = newArray;
        this->capacity = capacity;
    }

    /* OTHER METHODS OUTLINE */
    void LibraryCard::resize(){
        size_t newCapacity = this->capacity * 2;
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory)
        Book* newArray = new Book[newCapacity];

        span<const Book> oldBooks(borrowedBooks, static_cast<size_t>(borrowCount));
        span<Book> newBooks(newArray, newCapacity);
        copy(oldBooks.begin(), oldBooks.end(), newBooks.begin());

        delete[] borrowedBooks;
        borrowedBooks = newArray;
        capacity = newCapacity;
    }

    bool LibraryCard::borrowBook(const Book& book) { //returns true because of test.cpp
        if (borrowCount >= capacity) {
            resize();
        }

        std::span<Book> books(borrowedBooks, capacity);

        auto indexer = books.begin();
        advance(indexer, borrowCount);

        *indexer = book;

        ++borrowCount;
        return true;
    }
    bool LibraryCard::returnBook(int index) {
        if (index < 0 || index >= borrowCount) {
            return false;
        }
        
        span<Book> books(borrowedBooks, capacity);
        auto indexer = books.begin();
        auto ahead = books.begin();
        advance(indexer, index);

        for (auto curr = indexer; curr != books.begin() + borrowCount - 1; ++curr) {
            advance(ahead, 1);
            *curr = *ahead;
        }

        borrowCount--;
        return true;
    }
    bool LibraryCard::returnBook(const string& name) {

        span<const Book> books(borrowedBooks, static_cast<size_t>(borrowCount));

        size_t indexer = 0;
        for (const auto& book : books) {
            if (book.getTitle() == name) {
                return returnBook(static_cast<int>(indexer));
            }
            ++indexer;
        }
        return false;
    }
    
    void LibraryCard::print(ostream& osStream) {

        span<const Book> books(borrowedBooks, static_cast<size_t>(borrowCount));

        osStream << "Library Card: " << memberName << " | ID: " << memberID << " | Borrowed Books: " << borrowCount << "/" << capacity << "\n";
        for (const Book& book : books) {
            osStream << "  - " << book.getTitle() << " by " << book.getAuthorName() << " | " << book.getPages() << " pages\n";
        }
    } 

    bool LibraryCard::isFull() const {
        return borrowCount >= capacity;
    }

    Book* LibraryCard::findBorrowedBook(const string& name) const {
        
        span<Book> books(borrowedBooks, static_cast<size_t>(borrowCount));
        for (Book& book : books) {
            if (book.getTitle() == name) {
                return &book;
            }
        }
        return nullptr;
    }

    void LibraryCard::clear() {
        delete[] borrowedBooks;
        // NOLINTNEXTLINE(cppcoreguidelines-owning-memory)
        borrowedBooks = new Book[capacity];
        borrowCount = 0;
    }

    /* FRIEND FUNCTIONS */
    bool compareByBorrowCount(const LibraryCard& borrowCount1, const LibraryCard& borrowCount2) {
        return borrowCount1.borrowCount > borrowCount2.borrowCount;
    }
}