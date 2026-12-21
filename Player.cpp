#include "Player.h"
#include <string>
#include <iostream>

using namespace std;

Player::Player(string playerName, string diff) {
    name = playerName;
    difficulty = diff;
    day = 1;
    speedLevel = 0;
    tipBonus = 0;
    timeBonus = 0;
    totalServed = 0;
    totalMistakes = 0;

    if (difficulty == "easy") {
        money = 150;
        targetMoney = 3000;
        reputation = 60;
        chips = 15;
    } else if (difficulty == "hard") {
        money = 50;
        targetMoney = 7000;
        reputation = 40;
        chips = 5;
    } else {
        difficulty = "medium";
        money = 100;
        targetMoney = 5000;
        reputation = 50;
        chips = 10;
    }
    // Everyone starts with this
    inventory.push_back("Rusty Spatula");
}

// Fetching all the info on the player
string Player::getPlayerName() {
    return name;
}

string Player::getDifficulty() {
    return difficulty;
}

int Player::getPlayerDay() {
    return day;
}

int Player::getMoney() {
    return money;
}

int Player::getTargetMoney() {
    return targetMoney;
}

int Player::getReputation() {
    return reputation;
}

int Player::getChips() {
    return chips;
}

int Player::getSpeedLevel() {
    return speedLevel;
}

int Player::getTipBonus() {
    return tipBonus;
}

int Player::getTimeBonus() {
    return timeBonus;
}

int Player::getTotalServed() {
    return totalServed;
}

int Player::getTotalMistakes() {
    return totalMistakes;
}

void Player::nextDay() {
    day++;
}

// Functions to update things about hte player
void Player::addMoney(int amount) {
    money += amount;
    if (money < 0) {
        money = 0;
    }
}

bool Player::spendMoney(int amount) {
    if (money >= amount) {
        money -= amount;
        return true;
    }
    return false;
}

void Player::changeReputation(int amount) {
    reputation += amount;
    if (reputation > 100) {
        reputation = 100;
    }
    if (reputation < 0) {
        reputation = 0;
    }
}

void Player::addChips(int amount) {
    chips += amount;
    if (chips < 0) {
        chips = 0;
    }
}

bool Player::spendChips(int amount) {
    if (chips >= amount) {
        chips -= amount;
        return true;
    }
    return false;
}

void Player::upgradeSpeed() {
    speedLevel++;
}

void Player::addTipBonus(int amount) {
    tipBonus += amount;
}

void Player::addTimeBonus(int amount) {
    timeBonus += amount;
}

void Player::addServed() {
    totalServed++;
}

void Player::addMistake() {
    totalMistakes++;
}

void Player::addItem(string item) {
    inventory.push_back(item);
}

bool Player::hasItem(string item) {
    for (int i = 0; i < (int)inventory.size(); i++) {
        if (inventory[i] == item) {
            return true;
        }
    }
    return false;
}

void Player::printInventory() {
    cout << "Gear & Upgrades: ";
    for (int i = 0; i < (int)inventory.size(); i++) {
        cout << inventory[i];
        if (i < (int)inventory.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

void Player::displayStats() {
    cout << "\n+------------------------------------------+\n";
    cout << "  CHEF: " << name << "  |  DAY " << day << " (" << difficulty << ")\n";
    cout << "  Cash: $" << money << " / $" << targetMoney << "  |  Chips: " << chips << "\n";
    cout << "  Reputation: " << reputation << "/100\n";
    cout << "  Orders Served: " << totalServed << "  |  Mistakes: " << totalMistakes << "\n";
    cout << "  ";
    printInventory();
    cout << "+------------------------------------------+\n";
}