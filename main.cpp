#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <cctype>

#include "Player.h"
#include "Location.h"
#include "DayShift.h"
#include "NightShift.h"
#include "Art.h"
#include "Prologue.h"

using namespace std;

string toLowerText(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

string pickDifficulty() {
    string diff;
    cout << "\nChoose your difficulty (easy, medium, hard):\n";
    cout << "  - easy   : $3,000 goal, extra time on orders, softer penalties\n";
    cout << "  - medium : $5,000 goal, standard Neon Bay hustle\n";
    cout << "  - hard   : $7,000 goal, tight timers starting Day 2, harsh penalties\n";
    cout << "Type easy, medium, or hard: ";
    cin >> diff;
    diff = toLowerText(diff);

    while (diff != "easy" && diff != "medium" && diff != "hard") {
        cout << "Invalid choice. Please type easy, medium, or hard: ";
        cin >> diff;
        diff = toLowerText(diff);
    }
    return diff;
}

int main() {
    srand(time(0));

    const int MAX_DAYS = 10;

    printTitleBanner();

    string playerName;
    cout << "Enter your chef's name: ";
    cin >> playerName;

    string difficulty = pickDifficulty();

    Player player(playerName, difficulty);

    startPrologue(player);

    // Main Day & Night game loop (wins automatically whenever cash >= targetMoney!)
    while (player.getPlayerDay() <= MAX_DAYS && player.getReputation() > 0 && player.getMoney() < player.getTargetMoney()) {
        runDayShift(player);

        if (player.getReputation() <= 0 || player.getMoney() >= player.getTargetMoney()) {
            break;
        }

        // Go out into Neon Bay after every day except the final Day 10 finale
        if (player.getPlayerDay() < MAX_DAYS) {
            runNightShift(Player& player, vector<Location*>& locations);
        }

        if (player.getMoney() >= player.getTargetMoney()) {
            break;
        }

        player.nextDay();
    }

    return 0;
}