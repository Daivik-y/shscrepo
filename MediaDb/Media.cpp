#include "Media.h"
#include <cstring>
#include <iostream>
using namespace std;

// Constructor
Media::Media(const char t[], int y) {
    strncpy(title, t, sizeof(title) - 1);
    title[sizeof(title) - 1] = '\0';
    year = y;
}

// Getter for title
const char* Media::getTitle() {
    return title;
}

// Getter for year
int Media::getYear() {
    return year;
}

void Media::print() {
  cout << "Title: " << title << endl;
  cout << "Year: " << year << endl;
  
}
Media::~Media() {
}
