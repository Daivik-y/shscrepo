#ifndef VIDEOGAME_H
#define VIDEOGAME_H

#include "Media.h"

class VideoGame : public Media {
private:
    char publisher[100];
    char rating[20];

public:
    VideoGame(const char t[], int y,
              const char p[], const char r[]);

    const char* getPublisher();
    const char* getRating();

    void print();
};

#endif

