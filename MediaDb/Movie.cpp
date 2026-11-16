
#include "Movie.h"
#include <iostream>
#include <cstring>
using namespace std;

// Constructor
Movie::Movie(const char t[], int y,
             const char d[], int dur, const char r[])
    : Media(t, y) {

    strncpy(director, d, 99);
    director[99] = '\0';

    duration = dur;

    strncpy(rating, r, 19);
    rating[19] = '\0';
}

// Getters
const char* Movie::getDirector() {
    return director;
}

int Movie::getDuration() {
    return duration;
}

const char* Movie::getRating() {
    return rating;
}

// Print movie info
void Movie::print() {
    Media::print();

    cout << "Director: " << director << endl;
    cout << "Duration: " << duration << " minutes" << endl;
    cout << "Rating: " << rating << endl;
}
