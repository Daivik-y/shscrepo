#include "VideoGame.h"
#include <cstring>
#include <iostream>
using namespace std;

// Constructor
VideoGame::VideoGame(const char t[], int y,
                     const char p[], const char r[])
    : Media(t, y) {

    strncpy(publisher, p, 99);
    publisher[99] = '\0';

    strncpy(rating, r, 19);
    rating[19] = '\0';
}
    

const char* VideoGame::getPublisher() {
    return publisher;
}

const char* VideoGame::getRating() {
    return rating;
}



void VideoGame::print() {
    Media::print();

    cout << "Publisher: " << publisher << endl;
    cout << "Rating: " << rating << endl;
}



