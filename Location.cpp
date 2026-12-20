#include "Location.h"
#include <iostream>

using namespace std;

Location::Location(string locName, string locDesc, string locType) {
    name = locName;
    description = locDesc;
    type = locType;
    visitedTonight = false;
}

string Location::getName() {
    return name;
}

string Location::getDescription() {
    return description;
}

string Location::getType() {
    return type;
}

bool Location::isVisited() {
    return visitedTonight;
}

void Location::setVisited(bool val) {
    visitedTonight = val;
}

void Location::addExit(Location* nextLoc) {
    exits.push_back(nextLoc);
}

vector<Location*> Location::getExits() {
    return exits;
}