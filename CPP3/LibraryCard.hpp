#ifndef LIBRARYCARD_HPP
#define LIBRARYCARD_HPP
#include "Book.hpp"
#include <iostream>
#include <cstddef>

using namespace std;

constexpr size_t DEFAULT_CAPACITY = 3; // Default capacity for borrowed books

namespace library {
    
    class LibraryCard { 
        
        private:
            string memberName;
            string memberID; // Unique identifier for the library card
            Book* borrowedBooks; // Dynamic array of borrowed books
            int borrowCount; // Number of books currently borrowed
            size_t capacity; // Maximum number of books that can be borrowed
            static int totalCardsIssued; // Tracks total library cards issued
        public:
            /* CONSTRUCTORS & DESTRUCTOR */
            LibraryCard();
            LibraryCard(string memberName, string memberID, size_t capacity = DEFAULT_CAPACITY);
            LibraryCard(const LibraryCard& other); // Copy constructor
            LibraryCard& operator=(const LibraryCard& other); // Copy assignment operator
            LibraryCard(LibraryCard&& other) noexcept; // Move constructor
            LibraryCard& operator=(LibraryCard&& other) noexcept; // Move assignment operator
            ~LibraryCard(); // Destructor

            /* GETTERS INLINE */
            string getMemberName() const{
                return this->memberName;
            }
            string getMemberID() const{
                return this->memberID;
            }
            int getBorrowCount() const{
                return this->borrowCount;
            }
            size_t getCapacity() const{
                return this->capacity;
            }
            static int getTotalCardsIssued(){
                return totalCardsIssued;
            }

            /* GETTERS OUTLINE */
            const Book* getBorrowedBooks() const; // Returns pointer to borrowed books array
            int getTotalBorrowedPages() const; // Sum of pages of all borrowed books

            /* SETTERS OUTLINE */
            void setMemberName(string name);
            void setMemberID(string memId);
            void setCapacity(size_t capacity);

            /* OTHER METHODS OUTLINE */
            void resize(); // Helper to resize the borrowedBooks array when capacity is reached
            bool borrowBook(const Book& book); // Borrows a book if capacity allows
            bool returnBook(int index); // Returns a book by index
            bool returnBook(const string& name); // Overloaded: Returns a book by name
            void print(ostream& osStream); // Print card details and borrowed books
            bool isFull() const; // Check if borrow count has reached capacity
            Book* findBorrowedBook(const string& name) const; // Helper to find a borrowed book by name
            void clear(); // Clears all borrowed books (used in destructor and copy constructor)

            /* FRIEND FUNCTIONS */
            friend bool compareByBorrowCount(const LibraryCard& borrowCount1, const LibraryCard& borrowCount2);

    };
}

#endif // LIBRARYCARD_HPP