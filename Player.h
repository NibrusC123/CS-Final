#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>
using namespace std;

class Player {
private:
    string name;
    int day;
    vector<string> inventory;

public:
    Player(string playerName);
    string getPlayerName();
    int getPlayerDay();
};

#endif