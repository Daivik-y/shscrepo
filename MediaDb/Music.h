
#ifndef MUSIC_H
#define MUSIC_H

#include "Media.h"

class Music : public Media {
private:
    char artist[100];
    int duration;
    char publisher[100];

public:
    Music(const char t[], const char a[],
          int y, int dur, const char p[]);

    const char* getArtist();
    int getDuration();
    const char* getPublisher();

    void print();
};

#endif
