#ifndef DAYSHIFT_H
#define DAYSHIFT_H

#include <string>
#include <vector>
#include "Player.h"

using namespace std;

vector<string> getMenuNames();
vector<string> getMenuSequences();
vector<int> getMenuPayouts();
void playMorningStory(Player& player);
string buildExpectedSequence(string baseSeq, string extraCode, int speedLevel);
bool serveCustomer(Player& player, int customerNum, int totalCustomers, int timeLimit, int& earnedToday);
void printDayReport(Player& player, int servedToday, int mistakesToday, int earnedToday, int repBonus);
void runDayShift(Player& player);

#endif