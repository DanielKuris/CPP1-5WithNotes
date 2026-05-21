
#include <string>
#include <iostream>
#include "Song.hpp"

using namespace std;

constexpr int SECONDS_PER_MINUTE = 60;
constexpr int SECONDS_PER_HOUR = 3600;
constexpr int PADDING_THRESHOLD = 10;

namespace music {


    // Static member to track total number of Song objects created
    int Song::songCount = 0; 


    // ============ Constructors ============

    /**
     * @brief Default constructor
     * Creates an "Unknown" song with 0 duration.
     * Should increment songCount.
     */
    
    // Using initializer list
    Song::Song() : title("Unknown"), artist("Unknown"), durationSeconds(0) {
        songCount++;
    }

    /**
     * @brief Parameterized constructor
     * @param title The song title
     * @param artist The artist name
     * @param durationSeconds Duration in seconds (must be >= 0)
     * @throws std::invalid_argument if durationSeconds is negative
     * Should increment songCount.
     */
    Song::Song(const std::string& title, const std::string& artist, int durationSeconds){
        if (durationSeconds < 0){
            throw invalid_argument(
                "Duration cannot be negative, yet received: " + to_string(durationSeconds));
        }

        this->title = title;
        this->artist = artist;
        this->durationSeconds = durationSeconds;
        songCount++;
    }

    /**
     * @brief Copy constructor
     * @param other The song to copy from
     * Should increment songCount.
     */
    Song::Song(const Song& other)
        : title(other.title),
        artist(other.artist),
        durationSeconds(other.durationSeconds)
    {
        songCount++;
    }
    // Copy assignment
    // Does not increment songCount
    Song& Song::operator=(const Song& other){
        if (this == &other) {
            return *this; 
        }
        this->title = other.title;
        this->artist = other.artist;
        this->durationSeconds = other.durationSeconds;
        return *this;
    }
    // Move constructor
    // Increments songCount
    Song::Song(Song&& other) noexcept
        : title(std::move(other.title)),
        artist(std::move(other.artist)),
        durationSeconds(other.durationSeconds)  // Duration is an integer, therefore moving is equivalent to copying
    {  
        songCount++;
    }        
    // Move assignment
    // Does not increment songCount
    Song& Song::operator=(Song&& other) noexcept{
        if (this == &other){
            return *this;
        }
        this-> title = std::move(other.title);
        this->artist = std::move(other.artist);
        this->durationSeconds = other.durationSeconds; // Duration is an integer, therefore moving is equivalent to copying
        return *this;
    }
    /**
     * @brief Destructor
     * Should decrement songCount.
     */
    Song::~Song(){
        songCount--;
    }

    // ============ Setters (outline implementations) ============

    /**
     * @brief Set the song title
     * @param title New title
     * Must be implemented in Song.cpp (outline).
     */
    void Song::setTitle(const std::string& title){
        this->title = title;
    }

    /**
     * @brief Set the artist name
     * @param artist New artist name
     * Must be implemented in Song.cpp (outline).
     */
    void Song::setArtist(const std::string& artist){
        this->artist = artist;
    }

    /**
     * @brief Set the duration
     * @param seconds New duration in seconds
     * @throws std::invalid_argument if seconds is negative
     * Must be implemented in Song.cpp (outline).
     */
    void Song::setDuration(int seconds){
        if (seconds < 0){
            throw invalid_argument(
                "Duration cannot be negative, yet received: " + to_string(seconds));
        }
        this->durationSeconds = seconds;
    }

    // ============ Static methods ============

    /**
     * @brief Get the total count of Song objects currently in memory
     * @return The current song count
     * Must be implemented in Song.cpp.
     */
    int Song::getSongCount(){
        return songCount;
    }

    // ============ Utility methods ============

    /**
     * @brief Get duration formatted as "MM:SS"
     * @return Formatted duration string
     * Example: 185 seconds -> "3:05"
     * Must be implemented in Song.cpp.
     */
    std::string Song::getFormattedDuration() const{
        int minutes = durationSeconds / SECONDS_PER_MINUTE;
        int seconds = durationSeconds % SECONDS_PER_MINUTE;
        return to_string(minutes) + ":" + (seconds < PADDING_THRESHOLD ? "0" : "") + to_string(seconds);
    }



} // namespace music