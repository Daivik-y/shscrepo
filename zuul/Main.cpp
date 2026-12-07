//Commands:
// GN,GS,GE,GW -> move north, south, east, west
// Take followed by item name
// Drop followed by item name
// inventory to list items
// QUIT to end the game
//Objective: take the orb
//fastest path: gw,gs,take orb


#include <iostream>
#include <cstring> //helps with caps
#include <cctype>
#include <vector>
#include "Room.h"
#include "Item.h"
using namespace std;

// changes the text to all caps
void toUpper(char* s) {
    for (int i = 0; s[i] != '\0'; i++) {
        s[i] = toupper(s[i]);
    }
}

int main() {
    vector<Room*> rooms;

    // create the rooms(same logic/rooms as python)
    Room* outside      = new Room("You are outside the main entrance of the university.");
    Room* mainoffice   = new Room("You are in the main office of the university.");
    Room* lowercommons = new Room("You are in the lower commons.");
    Room* computinglab = new Room("You are in the computing lab.");
    Room* cafeteria    = new Room("You are in the cafeteria.");
    Room* library      = new Room("You are in the library.");
    Room* uppercommons = new Room("You are in the upper commons. There's a mysterious locked door on the north face. Perhaps you should enter.");
    Room* gymnasium    = new Room("You are in the gymnasium. Basketball hoops hang overhead.");
    Room* artroom      = new Room("You are in the art room. Paint supplies are everywhere.");
    Room* musicroom    = new Room("You are in the music room. Instruments line the walls.");
    Room* sciencelab   = new Room("You are in the science lab. Beakers and test tubes fill the counters.");
    Room* mathroom     = new Room("You are in the math classroom. Equations cover the whiteboard.");
    Room* hallway1     = new Room("You are in a long hallway. Lockers line both sides.");
    Room* hallway2     = new Room("You are in another hallway. Posters for school events cover the walls.");
    Room* secretroom   = new Room("You are in a secret room behind the upper commons! This is where you can escape!");

    rooms.push_back(outside);
    rooms.push_back(mainoffice);
    rooms.push_back(lowercommons);
    rooms.push_back(computinglab);
    rooms.push_back(cafeteria);
    rooms.push_back(library);
    rooms.push_back(uppercommons);
    rooms.push_back(gymnasium);
    rooms.push_back(artroom);
    rooms.push_back(musicroom);
    rooms.push_back(sciencelab);
    rooms.push_back(mathroom);
    rooms.push_back(hallway1);
    rooms.push_back(hallway2);
    rooms.push_back(secretroom);

    //exits
    outside->setExit("SOUTH", mainoffice);
    outside->setExit("WEST", lowercommons);
    outside->setExit("NORTH", hallway1);

    hallway1->setExit("SOUTH", outside);
    hallway1->setExit("WEST", gymnasium);
    hallway1->setExit("EAST", hallway2);

    hallway2->setExit("WEST", hallway1);
    hallway2->setExit("NORTH", uppercommons);
    hallway2->setExit("SOUTH", mathroom);

    uppercommons->setExit("SOUTH", hallway2);
    uppercommons->setExit("WEST", musicroom);
    uppercommons->setExit("EAST", artroom);
    

    musicroom->setExit("EAST", uppercommons);
    artroom->setExit("WEST", uppercommons);
    mathroom->setExit("NORTH", hallway2);

    gymnasium->setExit("EAST", hallway1);
    gymnasium->setExit("SOUTH", sciencelab);
    sciencelab->setExit("NORTH", gymnasium);

    lowercommons->setExit("EAST", outside);
    lowercommons->setExit("SOUTH", computinglab);
    lowercommons->setExit("NORTH", library);
    library->setExit("SOUTH", lowercommons);

    mainoffice->setExit("NORTH", outside);
    mainoffice->setExit("WEST", cafeteria);
    cafeteria->setExit("EAST", mainoffice);
    cafeteria->setExit("WEST", computinglab);
    computinglab->setExit("EAST", cafeteria);
    computinglab->setExit("NORTH", lowercommons);

    //items and place them 
    Item key        = {"KEY", "A rusty old key that might open something"};
    Item mapItem    = {"MAP", "A hand-drawn map of the school"};
    Item flashlight = {"FLASHLIGHT", "A bright flashlight to see in dark places"};
    Item pizza      = {"PIZZA", "A cold slice of pepperoni pizza"};
    Item orb        = {"ORB", "A magical glowing orb that Mr. Galbraith gave you"};
    Item book       = {"BOOK", "An ancient book with mysterious symbols"};

    mainoffice->addItem(key);
    library->addItem(book);
    library->addItem(mapItem);
    cafeteria->addItem(pizza);
    gymnasium->addItem(flashlight);
    computinglab->addItem(orb);

    // loop
Room* current = outside;
vector<Item> inventory;
current->describe(); //describe current room
//split line into two words
char line[100];
bool playing = true;
cout << "\n ";  
while (playing && cin.getline(line, sizeof(line))){
  
    char empty[1] = "";
    char* command = strtok(line, " ");         // first word
    char* item = strtok(nullptr, " ");    // second word

    if (command == nullptr) {
        command = empty; 
    }
    toUpper(command);
    
    if (item == nullptr) {
        item = empty;
    }    
    toUpper(item);
    
    if (strcmp(command, "QUIT") == 0) {
        break;


    } else if (strcmp(command, "GN") == 0 || strcmp(command, "GS") == 0 ||
               strcmp(command, "GE") == 0 || strcmp(command, "GW") == 0) {
        // figure out which direction the player meant
        const char* fullDirection = "";
        if (strcmp(command, "GN") == 0) fullDirection = "NORTH";
        if (strcmp(command, "GS") == 0) fullDirection = "SOUTH";
        if (strcmp(command, "GE") == 0) fullDirection = "EAST";
        if (strcmp(command, "GW") == 0) fullDirection = "WEST";


	Room* next = current->getExit(fullDirection);
        if (next == nullptr) {
            cout << "can't go that way." << endl;
        } else {
	  current = next;//moving player
            current->describe();
	}
    }


    else if (strcmp(command, "TAKE") == 0) {
            if (item[0] == '\0') {
                cout << "Take what?" << endl;
            } else {
	      Item taken;//temp var
                if (current->removeItem(item, taken)) {
                    inventory.push_back(taken);
                    cout << "You picked up the " << taken.name << endl;
                    if (strcmp(taken.name, "ORB") == 0) {
                        cout << "CONGRATS! You win!" << endl;
                        break;                    // ends the loop
                    }
                } else {
                    cout << "That item is not her" << endl;
                }
            }
    } else if (strcmp(command, "INVENTORY") == 0) {//output stuff in inventory
            cout << "you are carrying:" << endl;
            for (size_t i = 0; i < inventory.size(); i++) {
                cout << inventory[i].name << endl;
            } 
        } else if (strcmp(command, "DROP") == 0) {
            bool found = false;
            for (size_t i = 0; i < inventory.size(); i++) {
                if (strcmp(inventory[i].name, item) == 0) {
                    current->addItem(inventory[i]);               // put it in room
                    inventory.erase(inventory.begin() + i);       // remove it from player
                    cout << "You dropped the " << item << endl;
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "you dont have that item." << endl;
            }

	    cout << "\n";
      }

    else {
        cout <<
	  "dont understand what you mean" << endl;
    }
}
    cout << "Ty for playing" << endl;
    //cleanup
    for (size_t i = 0; i < rooms.size(); i++) {
        delete rooms[i];
     }
    return 0;
}
