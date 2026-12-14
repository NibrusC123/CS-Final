#include "Player.h"
#include "string"
#include <iostream>

Player::Player(string playerName) {
    name = playerName;
    day = 1;
}

string Player::getPlayerName() {
    return name;
}

int Player::getPlayerDay() {
    return day;
}