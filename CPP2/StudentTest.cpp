#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Song.hpp"
#include "Playlist.hpp"
#include "MusicLibrary.hpp"

using namespace music;

// ==================== SONG TESTS ====================

TEST_CASE("Song self-assignment does not break state") {
    Song s("A", "B", 100);
    s = s;
    CHECK(s.getTitle() == "A");
}

TEST_CASE("Song move leaves source in valid state") {
    Song s1("A", "B", 100);
    Song s2 = std::move(s1);

    CHECK(s2.getTitle() == "A");
    CHECK_NOTHROW(Song(std::move(s2)));
}

TEST_CASE("Song copy does not affect original") {
    Song s1("A", "B", 100);
    Song s2 = s1;

    s2 = Song("X", "Y", 200);

    CHECK(s1.getTitle() == "A");
}

// ==================== PLAYLIST TESTS ====================

TEST_CASE("Playlist initial state is empty") {
    Playlist p("Test");
    CHECK(p.getCount() == 0);
}

TEST_CASE("Playlist add triggers resize when capacity exceeded") {
    Playlist p("P");

    // assuming default capacity is small (e.g., 2 or 4)
    p.addSong(Song("A", "B", 10));
    p.addSong(Song("C", "D", 20));
    p.addSong(Song("E", "F", 30)); // should trigger resize

    CHECK(p.getCount() == 3);
}

TEST_CASE("Playlist remove invalid index returns false") {
    Playlist p("P");
    p.addSong(Song("A", "B", 10));

    CHECK(p.removeSong(5) == false);
}

TEST_CASE("Playlist remove last song updates count correctly") {
    Playlist p("P");
    p.addSong(Song("A", "B", 10));

    p.removeSong(0);
    CHECK(p.getCount() == 0);
}

TEST_CASE("Playlist find returns nullptr if not found") {
    Playlist p("P");
    p.addSong(Song("A", "B", 10));

    CHECK(p.findSong("Z") == nullptr);
}

TEST_CASE("Playlist clear resets to empty and reusable") {
    Playlist p("P");
    p.addSong(Song("A", "B", 10));

    p.clear();
    p.addSong(Song("X", "Y", 20));

    CHECK(p.getCount() == 1);
}

TEST_CASE("Playlist copy is deep (modifying copy does not affect original)") {
    Playlist p1("P1");
    p1.addSong(Song("A", "B", 10));

    Playlist p2 = p1;
    p2.addSong(Song("C", "D", 20));

    CHECK(p1.getCount() == 1);
    CHECK(p2.getCount() == 2);
}

TEST_CASE("Playlist self-assignment is safe") {
    Playlist p("P");
    p.addSong(Song("A", "B", 10));

    p = p;

    CHECK(p.getCount() == 1);
}

// ==================== MUSIC LIBRARY TESTS ====================

TEST_CASE("MusicLibrary default constructor initializes correctly") {
    MusicLibrary lib;
    CHECK(lib.findPlaylist("Any") == nullptr);
}

TEST_CASE("MusicLibrary addPlaylist increases count") {
    MusicLibrary lib;
    lib.createPlaylist("P");

    CHECK(lib.findPlaylist("P") != nullptr);
}

TEST_CASE("MusicLibrary resize triggers when capacity exceeded") {
    MusicLibrary lib;

    lib.createPlaylist("P1");
    lib.createPlaylist("P2");
    lib.createPlaylist("P3"); // should trigger resize if capacity=2

    CHECK(lib.findPlaylist("P3") != nullptr);
}

TEST_CASE("MusicLibrary removePlaylist invalid index") {
    MusicLibrary lib;

    CHECK(lib.removePlaylist(0) == false);
}

TEST_CASE("MusicLibrary removePlaylist shifts elements correctly") {
    MusicLibrary lib;

    lib.createPlaylist("A");
    lib.createPlaylist("B");
    lib.removePlaylist(0);

    CHECK(lib.findPlaylist("A") == nullptr);
    CHECK(lib.findPlaylist("B") != nullptr);
}

TEST_CASE("MusicLibrary total duration with empty library is zero") {
    MusicLibrary lib;

    CHECK(lib.getTotalDuration() == 0);
}

TEST_CASE("MusicLibrary total song count matches sum of playlists") {
    MusicLibrary lib;

    Playlist& p1 = lib.createPlaylist("P1");
    p1.addSong(Song("A", "B", 10));

    Playlist& p2 = lib.createPlaylist("P2");
    p2.addSong(Song("C", "D", 20));

    CHECK(lib.getTotalSongCount() == 2);
}

TEST_CASE("MusicLibrary copy constructor deep copies playlists") {
    MusicLibrary lib1;
    lib1.createPlaylist("P");

    MusicLibrary lib2 = lib1;

    CHECK(lib2.findPlaylist("P") != nullptr);
}

TEST_CASE("MusicLibrary move constructor leaves source empty") {
    MusicLibrary lib1;
    lib1.createPlaylist("P");

    MusicLibrary lib2 = std::move(lib1);

    CHECK(lib2.findPlaylist("P") != nullptr);
    CHECK(lib1.findPlaylist("P") == nullptr);
}

TEST_CASE("MusicLibrary clear removes all playlists") {
    MusicLibrary lib;
    lib.createPlaylist("A");
    lib.createPlaylist("B");

    lib.clear();

    CHECK(lib.findPlaylist("A") == nullptr);
    CHECK(lib.findPlaylist("B") == nullptr);
}