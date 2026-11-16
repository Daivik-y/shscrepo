#include "Music.h"
#include <iostream>
#include <cstring>
using namespace std;

// Constructor
Music::Music(const char t[], const char a[],
             int y, int dur, const char p[])
    : Media(t, y) {

    strncpy(artist, a, 99);
    artist[99] = '\0';

    duration = dur;

    strncpy(publisher, p, 99);
    publisher[99] = '\0';
}

// Getters
const char* Music::getArtist() {
    return artist;
}

int Music::getDuration() {
    return duration;
}

const char* Music::getPublisher() {
    return publisher;
}

// Print music info
void Music::print() {
    Media::print();

    cout << "Artist: " << artist << endl;
    cout << "Duration: " << duration << " minutes" << endl;
    cout << "Publisher: " << publisher << endl;
}
