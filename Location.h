#ifndef LOCATION_H
#define LOCATION_H

#include <string>
#include <vector>

using namespace std;

// Can make objects that represent one location in the game to store all info about it
class Location {
private:
    string name;
    string description;
    string type;
    bool visitedTonight;
    vector<Location*> exits;

public:
    Location(string locName, string locDesc, string locType);

    string getName();
    string getDescription();
    string getType();
    bool isVisited();
    void setVisited(bool val);

    void addExit(Location* nextLoc);
    vector<Location*> getExits();
};

#endif