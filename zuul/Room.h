#ifndef ROOM_H
#define ROOM_H
#include <cstring>
#include <map> //cpp version of python dict
#include <vector>
#include "Item.h"
using namespace std;

struct StrCmp{
  bool operator()(const char* a, const char* b) const{ //matching direction
    return strcmp(a, b) < 0;
  }

};

class Room {
 public: //shows room info(exits, items, etc)
    Room(const char* description);
    void setExit(const char* direction, Room* neighbor);
    Room* getExit(const char* direction) const;
    void addItem(const Item& item);
    bool removeItem(const char* itemName, Item& out);
    void describe() const;

 private: //stores room description(you are in xyz room)
    char description[200];
    map<const char*, Room*, StrCmp> exits;
    vector<Item> items;
};
#endif


