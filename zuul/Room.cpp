#include "Room.h"
#include <iostream>
using namespace std;

Room::Room(const char* desc) {
    strcpy(description, desc);
}

void Room::setExit(const char* direction, Room* neighbor) {
    exits[direction] = neighbor;
}

Room* Room::getExit(const char* direction) const {
    if (exits.count(direction) == 0) {
        return 0;
    }
    return exits.at(direction);
}

void Room::addItem(const Item& item) {
    items.push_back(item);
}

bool Room::removeItem(const char* itemName, Item& out) {
    return false;  // placeholder
}

void Room::describe() const {
    cout << description << endl;
}
