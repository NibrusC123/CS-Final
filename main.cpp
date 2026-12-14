#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

#include "Player.h"
#include "Location.h"
#include "DayShift.h"
#include "NightShift.h"
#include "Art.h"
#include "Prologue.h"

using namespace std;
int main() {
    const int MAX_DAYS = 10;
    const int TARGET_MONEY = 5000;

    printTitleBanner();

    string playerName;
    cout << "Enter your chef's name: ";
    cin >> playerName;

    Player player(playerName);

    startPrologue(player);

    return 0;
}