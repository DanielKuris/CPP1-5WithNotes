#include "Song.hpp"
#include <string>
#include <iostream>
#include "Playlist.hpp"

using namespace std;

constexpr int INITIAL_CAPACITY = 4;
constexpr int SECONDS_PER_MINUTE = 60;
constexpr int SECONDS_PER_HOUR = 3600;
constexpr int PADDING_THRESHOLD = 10;

namespace music {

    // Static member to track total playlists created (never decremented)
    int Playlist::totalPlaylistsCreated = 0; 

    /**
     * @brief Helper method to resize the internal array when full
     * Should double the capacity.
     * Must be implemented in Playlist.cpp.
     */
    void Playlist::resize(){
        int newCapacity = capacity * 2;
    
        Song** newSongs = new Song*[static_cast<size_t>(newCapacity)];
        for (int i = 0; i < count; i++){
            newSongs[i] = songs[i];
        }

        delete[] this->songs;

        this->songs = newSongs;
        this->capacity = newCapacity;
    }


    // ============ Constructors ============

    /**
     * @brief Default constructor
     * Creates an empty playlist named "Untitled" with initial capacity of 4.
     * Should increment totalPlaylistsCreated.
     */
    Playlist::Playlist()
        : name("Untitled"),
        capacity(INITIAL_CAPACITY),
        count(0)
    {
        this->songs = new Song*[static_cast<size_t>(capacity)];
        totalPlaylistsCreated++;
    }

    /**
     * @brief Parameterized constructor
     * @param name The playlist name
     * @param initialCapacity Initial capacity (default: 4)
     * @throws std::invalid_argument if initialCapacity <= 0
     * Should increment totalPlaylistsCreated.
     */
    Playlist::Playlist(const std::string& name, int initialCapacity){
        if (initialCapacity <= 0){
            throw invalid_argument(
                "Initial capacity must be greater than zero, yet received: " + to_string(initialCapacity));
        }

        this->name = name;
        this->capacity = initialCapacity;
        this->count = 0;
        this->songs = new Song*[static_cast<size_t>(capacity)];
        totalPlaylistsCreated++;
    }

    /**
     * @brief Copy constructor - performs deep copy
     * @param other The playlist to copy from
     * Should increment totalPlaylistsCreated.
     * Must create new Song objects (deep copy).
     */
    Playlist::Playlist(const Playlist& other) 
        : name(other.name),
        capacity(other.capacity),
        count(other.count)
    {

        this->songs = new Song*[static_cast<size_t>(capacity)];
        for (int i = 0; i < count; i++){
            this->songs[i] = new Song(*other.songs[i]);
        }
        totalPlaylistsCreated++;
    }
    // Copy assignment
    Playlist& Playlist::operator=(const Playlist& other){
        if (this == &other){
            return *this;
        }

        // Clean up existing songs
        for (int i = 0; i < count; i++){
            delete songs[i];
        }
        delete[] songs;

        // Copy data from other
        this->name = other.name;
        this->capacity = other.capacity;
        this->count = other.count;

        this->songs = new Song*[static_cast<size_t>(capacity)];
        for (int i = 0; i < count; i++){
            if (other.songs[i] != nullptr) {
                this->songs[i] = new Song(*other.songs[i]);
            } else {
                this->songs[i] = nullptr;
            }
        }
        return *this;
    }
        // Move constructor
    Playlist::Playlist(Playlist&& other) noexcept
        : name(std::move(other.name)),
        songs(other.songs),
        capacity(other.capacity),
        count(other.count)
    {
        totalPlaylistsCreated++;

        // Leave other in a valid state
        other.songs = nullptr;
        other.capacity = 0;
        other.count = 0;
    }       
    // Move assignment
    Playlist& Playlist::operator=(Playlist&& other) noexcept{
        if (this == &other){
            return *this;
        }

        // Clean up existing songs
        for (int i = 0; i < count; i++){
            delete songs[i];
        }
        delete[] songs;

        // Move data from other
        this->name = std::move(other.name);
        this->songs = other.songs;
        this->capacity = other.capacity;
        this->count = other.count;

        // Leave other in a valid state
        other.songs = nullptr;
        other.capacity = 0;
        other.count = 0;

        return *this;
    }

    /**
     * @brief Destructor
     * Must delete all Song objects AND the array itself.
     * This is crucial for valgrind testing!
     */
    Playlist::~Playlist(){
        for (int i = 0; i < count; i++){
            delete songs[i];
        }
        delete[] songs;
    }

    
    // ============ Setters (outline implementations) ============

    /**
     * @brief Set the playlist name
     * @param name New name
     * Must be implemented in Playlist.cpp.
     */
    void Playlist::setName(const std::string& name){
        this->name = name;
    }

    // ============ Static methods ============

    /**
     * @brief Get total number of playlists ever created
     * @return The total count
     * Must be implemented in Playlist.cpp.
     */
    int Playlist::getTotalPlaylistsCreated(){
        return totalPlaylistsCreated;
    }

    // ============ Song management ============

    /**
     * @brief Add a song to the playlist (creates a copy)
     * @param song The song to add
     * If capacity is reached, should call resize().
     * Must be implemented in Playlist.cpp.
     */
    void Playlist::addSong(const Song& song){
        if (count >= capacity){
            resize();
        }
        songs[count] = new Song(song);
        count++;
    }

    /**
     * @brief Remove a song by index
     * @param index The index to remove
     * @return true if removed, false if index invalid
     * Must shift remaining songs to fill the gap.
     * Must delete the removed Song object.
     * Must be implemented in Playlist.cpp.
     */
    bool Playlist::removeSong(int index){
        if (index < 0 || index >= count){
            return false;
        }

        delete songs[index];

        // Shift remaining songs left
        for (int i = index; i < count - 1; i++){
            songs[i] = songs[i + 1];
        }
        songs[count - 1] = nullptr; // Clear last slot
        count--;
        return true;
    }

    /**
     * @brief Remove a song by title and artist
     * @param title The song title
     * @param artist The artist name
     * @return true if found and removed, false otherwise
     * Must be implemented in Playlist.cpp.
     */
    bool Playlist::removeSong(const std::string& title, const std::string& artist){
        for (int i = 0; i < count; i++){
            if (songs[i]->getTitle() == title && songs[i]->getArtist() == artist){
                return removeSong(i);
            }
        }
        return false;
    }

    /**
     * @brief Find a song by title
     * @param title The title to search for
     * @return Pointer to the song if found, nullptr otherwise
     * Must be implemented in Playlist.cpp.
     */
    Song* Playlist::findSong(const std::string& title) const{
        for (int i = 0; i < count; i++){
            if (songs[i]->getTitle() == title){
                return songs[i];
            }
        }
        return nullptr;
    }

    /**
     * @brief Get total duration of all songs
     * @return Total duration in seconds
     * Must be implemented in Playlist.cpp.
     */
    int Playlist::getTotalDuration() const{
        int totalDuration = 0;
        for (int i = 0; i < count; i++){
            totalDuration += songs[i]->getDuration();
        }
        return totalDuration;
    }

    /**
     * @brief Get formatted total duration as "H:MM:SS" or "M:SS"
     * @return Formatted string
     * If total duration is one hour or more, format as "H:MM:SS" (e.g., "1:05:30").
     * Otherwise, format as "M:SS" (e.g., "20:28").
     * Seconds and minutes parts should always be zero-padded to two digits.
     * Must be implemented in Playlist.cpp.
     */
    std::string Playlist::getFormattedTotalDuration() const{
        int totalSeconds = getTotalDuration();
        int hours = totalSeconds / SECONDS_PER_HOUR;
        int minutes = (totalSeconds % SECONDS_PER_HOUR) / SECONDS_PER_MINUTE;
        int seconds = totalSeconds % SECONDS_PER_MINUTE;

        if (hours > 0){
            return to_string(hours) + ":" + 
                (minutes < PADDING_THRESHOLD ? "0" : "") + to_string(minutes) + ":" + 
                (seconds < PADDING_THRESHOLD ? "0" : "") + to_string(seconds);
        } 

        return to_string(minutes) + ":" + 
        (seconds < PADDING_THRESHOLD ? "0" : "") + to_string(seconds);
    }

    /**
     * @brief Clear all songs from the playlist
     * Must delete all Song objects.
     * Must be implemented in Playlist.cpp.
     */
    void Playlist::clear(){
        for (int i = 0; i < count; i++){
            delete songs[i];
        }

        delete[] songs;

        capacity = INITIAL_CAPACITY;
        songs = new Song*[static_cast<size_t>(capacity)];
        count = 0;
    }



} // namespace music