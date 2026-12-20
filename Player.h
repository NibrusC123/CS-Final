#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>
using namespace std;

class Player {
private:
    string name;
    int day;
    string difficulty;
    int money;
    int targetMoney;
    int reputation;
    int chips;
    int speedLevel;
    int tipBonus;
    int timeBonus;
    int totalServed;
    int totalMistakes;
    vector<string> inventory;

public:
    Player(string playerName, string diff = "medium");
    string getPlayerName();
    int getPlayerDay();
    string getDifficulty();
    int getMoney();
    int getTargetMoney();
    int getReputation();
    int getChips();
    int getSpeedLevel();
    int getTipBonus();
    int getTimeBonus();
    int getTotalServed();
    int getTotalMistakes();
};

#endif