#include "Book.hpp"
#include <iostream>
#include <string>

using namespace std;

namespace library{
    
    int Author::totalAuthorsCreated = 0;

    /* CONSTRUCTORS */

    Author::Author()
    : name("Unknown"),
      country("Unknown"),
      birthYear(0)
    {
        totalAuthorsCreated++;
    }
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    Author::Author(const string& name, const string& country, int birthYear)
    : name(name),
      country(country),
      birthYear(birthYear)
    {
        totalAuthorsCreated++;
    }


    /* CATEGORY CONSTANTS */
    constexpr const char* SHORT = "Short";
    constexpr const char* MEDIUM = "Medium";
    constexpr const char* LONG = "Long";
    constexpr int SHORT_MAX_PAGES = 199;
    constexpr int MEDIUM_MAX_PAGES = 500;


    int Book::totalBooksCreated = 0;
    int Book::currentBookCount = 0;

    /* CONSTRUCTORS */
    // Default constructor
    Book::Book()
    : title("Unknown"),
      pages(0),
      isAvailable(true),
      category("Unknown")
    {
        totalBooksCreated++;
        currentBookCount++;
    }
    // Parameterized constructors with Author object 
    Book::Book(const string& title, const Author& author, const string& isbn, int pages)
    : title(title),
      author(author),
      isbn(isbn),
      pages(pages),
      isAvailable(true)
    {
        setCategoryBasedOnPages();
        totalBooksCreated++;
        currentBookCount++;
    }
    // Parameterized constructor with author name (overloaded)
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    Book::Book(const string& title, const string& authorName, const string& isbn, int pages)
    : title(title),
      author(Author(authorName, "Unknown", 0)), // Create Author with name only
      isbn(isbn),
      pages(pages),
      isAvailable(true)
    {
        setCategoryBasedOnPages();
        totalBooksCreated++;
        currentBookCount++;
    }
    // Copy constructor
    Book::Book(const Book& other)
    : title(other.title),
      author(other.author), // Uses Author's copy constructor
      isbn(other.isbn),
      pages(other.pages),
      isAvailable(other.isAvailable),
      category(other.category)
    {
        totalBooksCreated++;
        currentBookCount++;
    }

    // Copy assignment operator
    Book& Book::operator=(const Book& other) {
        if (this == &other) {
            return *this; // Self-assignment check
        }
        title = other.title;
        author = other.author; // Uses Author's copy assignment
        isbn = other.isbn;
        pages = other.pages;
        isAvailable = other.isAvailable;
        category = other.category;
        return *this;
    }

    // Move constructor
    Book::Book(Book&& other) noexcept
    : title(std::move(other.title)),
      author(std::move(other.author)),
      isbn(std::move(other.isbn)),
      pages(other.pages),
      isAvailable(other.isAvailable),
      category(std::move(other.category))
    {
        totalBooksCreated++;
        currentBookCount++;
    }

    // Move assignment operator
    Book& Book::operator=(Book&& other) noexcept{
        if (this == &other) {   
            return *this; // Self-assignment check
        }
        title = std::move(other.title);
        author = std::move(other.author);
        isbn = std::move(other.isbn);
        pages = other.pages;
        isAvailable = other.isAvailable;
        category = std::move(other.category);
        return *this;
    }

    Book::~Book() {
        currentBookCount--;
    }

    /* OUTLINE GETTERS */
    Author& Book::getAuthorReference(){
        return this->author;
    }
    string Book::getAuthorName() const{
        return this->author.name;
    }
    string Book::getCategory() const{
        return this->category;
    }

    /* OUTLINE SETTERS */
    void Book::setAuthor(string name){
        this->author.name = std::move(name);
    }
    void Book::setAuthor(const Author& author){
        this->author.name = author.name;
        this->author.country = author.country;
        this->author.birthYear = author.birthYear;
    }
    void Book::setCategory(string category){
        this->category = std::move(category);
    }
    void Book::setTitle(string title){
        this->title = std::move(title);
    }
    void Book::setAvailability(bool availability){
        this->isAvailable = availability;
    }

    /* OUTLINE OTHER METHODS */
    bool Book::isLargeBook() const{
        return this->pages > MEDIUM_MAX_PAGES;
    }
    void Book::setCategoryBasedOnPages(){
        if(this->pages <= SHORT_MAX_PAGES){
            this->category = SHORT;
        } else if(this->pages <= MEDIUM_MAX_PAGES){
            this->category = MEDIUM;
        } else {
            this->category = LONG;
        }
    }
    void Book::print(ostream& osStream){ // Example: To Kill a Mockingbird by Harper Lee | ISBN-002 | 281 pages | Available
        osStream << this->title << " by " << this->author.name << " | " << this->isbn 
           << " | " << this->pages << " pages | " 
           << (this->isAvailable ? "Available" : "Not Available") << '\n';
    }

    /* FRIEND FUNCTIONS */
    bool compareByPages(const Book& book1, const Book& book2){
        return book1.pages > book2.pages;
    }
    bool haveSameAuthor(const Book& book1, const Book& book2){
        return book1.author.name == book2.author.name;
    }
};