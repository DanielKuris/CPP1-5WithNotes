#ifndef BOOK_HPP
#define BOOK_HPP
#include <ostream>
#include <string>


namespace library{
    class Author{

        private:
            static int totalAuthorsCreated;

        public:
            std::string name;
            std::string country;
            int birthYear;

            /* CONSTRUCTORS */

            Author();

            Author(const std::string& name, const std::string& country, int birthYear);

            /* GETTERS INLINE */

            static int getTotalAuthorsCreated(){
                return totalAuthorsCreated;
            }

    };

    
    class Book{
        private:
            std::string title; 
            Author author; // Composition: Book HAS-A Author
            std::string isbn; // Unique identifier for the book
            int pages; 
            bool isAvailable; // Only decided by the constructor, never changes after that
            std::string category; // Short, Medium, Long based on page count
            static int totalBooksCreated; // Never decremented, tracks total created
            static int currentBookCount;

        public:
            Book();
            Book(const std::string& title, const Author& author, const std::string& isbn, int pages);
            Book(const std::string& title, const std::string& authorName, const std::string& isbn, int pages); // Overloaded constructor
            Book(const Book& other); // Copy constructor
            Book& operator=(const Book& other); // Copy assignment operator
            Book(Book&& other) noexcept; // Move constructor
            Book& operator=(Book&& other) noexcept; // Move assignment operator
            ~Book(); // Destructor

            /* GETTERS INLINE */
            std::string getTitle() const{
                return this->title;
            }
            Author getAuthor() const{
                return this->author;
            }
            std::string getISBN() const{
                return this->isbn;
            }
            int getPages() const{
                return this->pages;
            }
            bool getAvailability() const{
                return this->isAvailable;
            }
            static int getTotalBooksCreated(){
                return totalBooksCreated;
            }
            static int getCurrentBookCount(){
                return currentBookCount;
            } 
            /* GETTERS OUTLINE */
            Author& getAuthorReference();
            std::string getAuthorName() const;
            std::string getCategory() const;

            /* SETTERS OUTLINE */
            void setAuthor(std::string name);
            void setAuthor(const Author& author);// Overloaded setter
            void setCategory(std::string category);
            void setTitle(std::string title);
            void setAvailability(bool availability);

            /* OTHER METHODS OUTLINE */
            bool isLargeBook() const; // > 500 pages
            void setCategoryBasedOnPages(); // Helper to set category based on page count
            void print(std::ostream& osStream); // Print book details
           

            /* FRIEND FUNCTIONS */
            friend bool compareByPages(const Book& book1, const Book& book2);
            friend bool haveSameAuthor(const Book& book1, const Book& book2);
    };
}

#endif // BOOK_HPP