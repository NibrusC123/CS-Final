#ifndef NIGHTSHIFT_H
#define NIGHTSHIFT_H

#include <vector>
#include "Player.h"
#include "Location.h"

using namespace std;

vector<Location*> createCityLocations();
void freeCityLocations(vector<Location*>& locations);
void resetCityEvents(vector<Location*>& locations);
void playDiceGame(Player& player);
void playSlotsGame(Player& player);
void visitCasino(Player& player);
void visitUpgradeShop(Player& player);
void visitHarborPier(Player& player, Location* loc);
void visitNightBakery(Player& player, Location* loc);
void handleSideLocationEvent(Player& player, Location* loc);
void runNightShift(Player& player, vector<Location*>& locations);

#endif
