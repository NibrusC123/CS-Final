#include "Player.h"
#include "string"
#include <iostream>

Player::Player(string playerName, string diff) {
    name = playerName;
    day = 1;
    difficulty = diff;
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

    inventory.push_back("Rusty Spatula");
}

// All the get methods for the Player class so we can use it in other parts of the game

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