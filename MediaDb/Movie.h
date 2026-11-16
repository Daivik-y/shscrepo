
#ifndef MOVIE_H
#define MOVIE_H

#include "Media.h"

class Movie : public Media {
private:
    char director[100];
    int duration;
    char rating[20];

public:
    Movie(const char t[], int y,
          const char d[], int dur, const char r[]);

    const char* getDirector();
    int getDuration();
    const char* getRating();

    void print();
};

#endif
