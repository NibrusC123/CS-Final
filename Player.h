#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

using namespace std;

class Player {
private:
    string name;
    string difficulty;
    int day;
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
    string getDifficulty();
    int getPlayerDay();
    int getMoney();
    int getTargetMoney();
    int getReputation();
    int getChips();
    int getSpeedLevel();
    int getTipBonus();
    int getTimeBonus();
    int getTotalServed();
    int getTotalMistakes();

    void nextDay();
    void addMoney(int amount);
    bool spendMoney(int amount);
    void changeReputation(int amount);
    void addChips(int amount);
    bool spendChips(int amount);
    void upgradeSpeed();
    void addTipBonus(int amount);
    void addTimeBonus(int amount);
    void addServed();
    void addMistake();

    void addItem(string item);
    bool hasItem(string item);
    void printInventory();
    void displayStats();
};

#endif