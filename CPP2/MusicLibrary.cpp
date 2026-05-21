#include "Playlist.hpp"
#include <string>
#include <iostream>
#include "MusicLibrary.hpp"

using namespace std;

constexpr int INITIAL_CAPACITY = 2;
constexpr int SECONDS_PER_MINUTE = 60;
constexpr int SECONDS_PER_HOUR = 3600;
constexpr int PADDING_THRESHOLD = 10;

namespace music {



    // Static member for library-wide statistics
    int MusicLibrary::totalSongsAddedEver = 0;  // Tracks total songs ever added across all libraries 

    /**
     * @brief Helper to resize the playlists array
     * Must be implemented in MusicLibrary.cpp.
     */
    void MusicLibrary::resize(){
        int newCapacity = capacity * 2;
    
        Playlist** newPlaylists = new Playlist*[static_cast<size_t>(newCapacity)];
        for (int i = 0; i < count; i++){
            newPlaylists[i] = playlists[i];
        }

        delete[] this->playlists;

        this->playlists = newPlaylists;
        this->capacity = newCapacity;
    }


    // ============ Constructors ============

    /**
     * @brief Default constructor
     * Creates a library with owner "Anonymous" and initial capacity of 2.
     */
    MusicLibrary::MusicLibrary()
        : ownerName("Anonymous"),
        capacity(INITIAL_CAPACITY),
        count(0)    
    {
        this->playlists = new Playlist*[static_cast<size_t>(capacity)];
    }

    /**
     * @brief Parameterized constructor
     * @param ownerName The owner's name
     * @param initialCapacity Initial playlist capacity (default: 2)
     * @throws std::invalid_argument if initialCapacity <= 0
     */
    MusicLibrary::MusicLibrary(const std::string& ownerName, int initialCapacity){
        if (initialCapacity <= 0){
            throw invalid_argument(
                "Initial capacity must be greater than zero, yet received: " + to_string(initialCapacity));
        }

        this->ownerName = ownerName;
        this->capacity = initialCapacity;
        this->count = 0;
        this->playlists = new Playlist*[static_cast<size_t>(capacity)];
    }

    /**
     * @brief Copy constructor - deep copy
     * @param other The library to copy from
     */
    MusicLibrary::MusicLibrary(const MusicLibrary& other)
        : ownerName(other.ownerName)
        , capacity(other.capacity)
        , count(other.count)
    {
        this->playlists = new Playlist*[static_cast<size_t>(capacity)];
        for (int i = 0; i < count; i++){
            this->playlists[i] = new Playlist(*other.playlists[i]);
        }
    }
    // Copy assignment
    MusicLibrary& MusicLibrary::operator=(const MusicLibrary& other){
        if (this == &other){
            return *this;
        }

        // Clean up existing playlists
        for (int i = 0; i < count; i++){
            delete playlists[i];
        }
        delete[] playlists;

        // Copy data from other
        this->ownerName = other.ownerName;
        this->capacity = other.capacity;
        this->count = other.count;

        this->playlists = new Playlist*[static_cast<size_t>(capacity)];
        for (int i = 0; i < count; i++){
            this->playlists[i] = (other.playlists[i] != nullptr) ? new Playlist(*other.playlists[i]) : nullptr;
        }
        return *this;
    }
    // Move constructor
    MusicLibrary::MusicLibrary(MusicLibrary&& other) noexcept
        : ownerName(std::move(other.ownerName)),
        playlists(other.playlists),
        capacity(other.capacity),
        count(other.count)
    {
        // Leave other in a valid state
        other.playlists = nullptr;
        other.capacity = 0;
        other.count = 0;
    }       
    // Move assignment
    MusicLibrary& MusicLibrary::operator=(MusicLibrary&& other) noexcept{
        if (this == &other){
            return *this;
        }

        // Clean up existing playlists
        for (int i = 0; i < count; i++){
            delete playlists[i];
        }
        delete[] playlists;

        // Move data from other
        this->ownerName = std::move(other.ownerName);
        this->playlists = other.playlists;
        this->capacity = other.capacity;
        this->count = other.count;

        // Leave other in a valid state
        other.playlists = nullptr;
        other.capacity = 0;
        other.count = 0;

        return *this;
    }

    /**
     * @brief Destructor
     * Must delete all Playlist objects (which in turn delete their Songs).
     * This tests proper cascading destruction!
     */
    MusicLibrary::~MusicLibrary(){
        for (int i = 0; i < count; i++){
            delete playlists[i];
        }
        delete[] playlists;
    }

    // ============ Setters (outline) ============

    /**
     * @brief Set owner name
     * Must be implemented in MusicLibrary.cpp.
     */
    void MusicLibrary::setOwnerName(const std::string& name){
        this->ownerName = name;
    }

    // ============ Static methods ============

    /**
     * @brief Get total songs ever added across all libraries
     * @return The total count
     * Must be implemented in MusicLibrary.cpp.
     */
    int MusicLibrary::getTotalSongsAddedEver(){
        return totalSongsAddedEver;
    }

    /**
     * @brief Increment the total songs counter
     * Called internally when adding songs.
     * Must be implemented in MusicLibrary.cpp.
     */
    void MusicLibrary::incrementTotalSongs(){
        totalSongsAddedEver++;
    }

    // ============ Playlist management ============

    /**
     * @brief Create and add a new empty playlist
     * @param name The playlist name
     * @return Reference to the created playlist
     * Must be implemented in MusicLibrary.cpp.
     */
    Playlist& MusicLibrary::createPlaylist(const std::string& name){
        if (count >= capacity){
            resize();
        }
        playlists[count] = new Playlist(name);
        count++;
        return *playlists[count - 1];
    }

    /**
     * @brief Add an existing playlist (creates a copy)
     * @param playlist The playlist to add
     * Must be implemented in MusicLibrary.cpp.
     */
    void MusicLibrary::addPlaylist(const Playlist& playlist){
        if (count >= capacity){
            resize();
        }
        playlists[count] = new Playlist(playlist);
        count++;
    }

    /**
     * @brief Remove a playlist by index
     * @param index The index
     * @return true if removed, false if invalid index
     * Must be implemented in MusicLibrary.cpp.
     */
    bool MusicLibrary::removePlaylist(int index){
        if (index < 0 || index >= count){
            return false;
        }

        delete playlists[index];

        // Shift remaining playlists left
        for (int i = index; i < count - 1; i++){
            playlists[i] = playlists[i + 1];
        }
        playlists[count - 1] = nullptr; // Clear last slot
        count--;
        return true;
    }

    /**
     * @brief Remove a playlist by name
     * @param name The playlist name
     * @return true if found and removed
     * Must be implemented in MusicLibrary.cpp.
     */
    bool MusicLibrary::removePlaylist(const std::string& name){
        for (int i = 0; i < count; i++){
            if (playlists[i]->getName() == name){
                return removePlaylist(i);
            }
        }
        return false;
    }

    /**
     * @brief Find a playlist by name
     * @param name The name to search for
     * @return Pointer to playlist if found, nullptr otherwise
     * Must be implemented in MusicLibrary.cpp.
     */
    Playlist* MusicLibrary::findPlaylist(const std::string& name) const{
        for (int i = 0; i < count; i++){
            if (playlists[i]->getName() == name){
                return playlists[i];
            }
        }
        return nullptr;
    }

    /**
     * @brief Get total duration of all songs in all playlists
     * @return Total duration in seconds
     * Must be implemented in MusicLibrary.cpp.
     */
    int MusicLibrary::getTotalDuration() const{
        int totalDuration = 0;
        for (int i = 0; i < count; i++){
            totalDuration += playlists[i]->getTotalDuration();
        }
        return totalDuration;
    }

    /**
     * @brief Get total number of songs across all playlists
     * @return Total song count
     * Must be implemented in MusicLibrary.cpp.
     */
    int MusicLibrary::getTotalSongCount() const{
        int totalSongs = 0;
        for (int i = 0; i < count; i++){
            totalSongs += playlists[i]->getCount();
        }
        return totalSongs;
    }

    /**
     * @brief Clear all playlists
     * Must delete all Playlist objects.
     * Must be implemented in MusicLibrary.cpp.
     */
    void MusicLibrary::clear(){
        for (int i = 0; i < count; i++){
            delete playlists[i];
        }

        delete[] playlists;

        capacity = INITIAL_CAPACITY;
        playlists = new Playlist*[static_cast<size_t>(capacity)];
        count = 0;

    }

} // namespace music