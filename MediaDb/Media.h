#ifndef MEDIA_H
#define MEDIA_H

class Media {
private:
    char title[100];
    int year;

public:
    Media(const char t[], int y);

    const char* getTitle();
    int getYear();

    virtual void print();
    virtual ~Media();
};

#endif
