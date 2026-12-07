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
  if (exits.count(direction) == 0) { //look for exits
        return 0;
    }
    return exits.at(direction);
}

void Room::addItem(const Item& item) {
    items.push_back(item);
}

bool Room::removeItem(const char* itemName, Item& out) {
    for (size_t i = 0; i < items.size(); i++) {
        if (strcmp(items[i].name, itemName) == 0) {   // found the item
            out = items[i];                           
            items.erase(items.begin() + i);     
            return true;
        }
    }
    return false;                                     //no match
}

void Room::describe() const {
    cout << description << endl;

      cout << "There are exits:" << endl;
      // if exit has a pointer... output exit
      if (getExit("NORTH") != nullptr) cout << "NORTH ";
      if (getExit("SOUTH") != nullptr) cout << "SOUTH ";
      if (getExit("EAST") != nullptr) cout << "EAST ";
      if (getExit("WEST") != nullptr) cout << "WEST ";
      cout << endl;

      
      if (items.empty()) {
          cout << "There are no items in the room." << endl;
      } 
      //print out items in room
      for (size_t i = 0; i < items.size(); i++) {
     cout << "There is a " << items[i].name << " here" << endl;
 }
}

