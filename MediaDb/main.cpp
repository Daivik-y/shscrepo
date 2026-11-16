#include <iostream>
#include <vector>
#include <cstring>
#include "Media.h"
#include "VideoGame.h"
#include "Movie.h"
#include "Music.h"
using namespace std;
//I want to go back to high level languages(c++ does not count)
//Thank god so many parts of this project were reusable. Otherwise I would have been cooked.

int main() {
    vector<Media*> database; // media
    int choice = 0;
    char title[100], a[100], b[100];

    
    while (choice != 4) {
        cout << "Enter 1 for ADD\n Enter 2 for SEARCH\n Enter 3 for DELETE\n Enter 4 for QUIT\n (the rest of the program follows the same system)\n";
        cout << "Choice: ";
        cin >> choice;
	if (cin.fail()) {
           cin.clear();
           cin.ignore(1000, '\n');
           choice = 4;
	}
        // Adding media
        if (choice == 1) {
            int type, year, duration;
            cout << "1 Game  2 Movie  3. Music: ";
            cin >> type;
            cin.ignore(1000, '\n');

            if (type >= 1 && type <= 3) {
                cout << "title: ";
                cin.getline(title, 100);
                cout << "year: ";
                cin >> year;
                cin.ignore(1000, '\n');

                if (type == 1) {
                    cout << "publisher: ";
                    cin.getline(a, 100);
                    cout << "rating: ";
                    cin.getline(b, 100);
                    database.push_back(new VideoGame(title, year, a, b));
                }
                else if (type == 2) {
                    cout << "Director: ";
                    cin.getline(a, 100);
                    cout << "Duration (minutes): ";
                    cin >> duration;
                    cin.ignore(1000, '\n');
                    cout << "Rating: ";
                    cin.getline(b, 100);
                    database.push_back(new Movie(title, year, a, duration, b));
                }
                else {
                    cout << "Artist: ";
                    cin.getline(a, 100);
                    cout << "Duration (minutes): ";
                    cin >> duration;
                    cin.ignore(1000, '\n');
                    cout << "Publisher: ";
                    cin.getline(b, 100);
                    database.push_back(new Music(title, a, year, duration, b));
                }
                cout << "Added!\n";
            }
            else {
                cout << "Invalid media type!\n";
            }
        }

        // Search or delete
        else if (choice == 2 || choice == 3) {
            int mode, year = 0;
            bool found = false;
            cout << "1. Title  2. Year: ";
            cin >> mode;
            cin.ignore(1000, '\n');

            if (mode == 1 || mode == 2) {
                if (mode == 1) {
                    cout << "Title: ";
                    cin.getline(title, 100);
                }
                else {
                    cout << "Year: ";
                    cin >> year;
                    cin.ignore(1000, '\n');
                }

                // Check  items
                for (int i = 0; i < database.size(); i++) {
                    if ((mode == 1 && strcmp(database[i]->getTitle(), title) == 0) ||
                        (mode == 2 && database[i]->getYear() == year)) {
                        found = true;
                        database[i]->print();

                        // Confirm delete
                        if (choice == 3) {
                            char confirm;
                            cout << "y/n: ";
                            cin >> confirm;
                            cin.ignore(1000, '\n');
                            if (confirm == 'y') {
                                delete database[i];
                                database.erase(database.begin() + i);
                                i--;
                            }
                        }
                    }
                }
                if (!found) cout << "No match";
            }
            else {
                cout << "Invalid search \n";
            }
        }
        else if (choice != 4) {
            cout << "invalid choice\n";
        }
    }

    for (int i = 0; i < database.size(); i++) {
        delete database[i];
    }

    return 0;
} 
