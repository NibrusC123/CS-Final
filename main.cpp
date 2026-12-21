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

// Easier to have a function that lowercases text, helps with comparison and stuff
string toLowerText(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

// Difficulty Selection Function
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

// Ending Function
void showEnding(Player& player, int maxDays) {
    int targetMoney = player.getTargetMoney();
    int finishDay = player.getPlayerDay();
    
    // If you finish on day 10 then this ensures it doesn't say finished on day 11
    // Better to not hardcode because you can finish earlier too
    if (finishDay > maxDays) {
        finishDay = maxDays;
    }

    cout << "\n================================================================================\n";
    cout << "                                 THE FINALE                                     \n";
    cout << "================================================================================\n\n";

    // First ending if reputation dips to 0
    if (player.getReputation() <= 0) {
        printText("[Terry]: Well... that's it. Reputation hit zero and the city pulled our license.", 30, 1000);
        printText("[Terry]: Looks like we're flipping burgers for someone else now...", 30, 1000);
        printText("\n>>> ENDING: SHUT DOWN BY THE CITY <<<\n", 30, 1000);
    } 
    // Second ending if you actully beat the game
    else if (player.getMoney() >= targetMoney) {
        printText("[Terry]: NO WAY! We actually did it, " + player.getPlayerName() + "!", 30, 1000);
        printText("[Terry]: By Day " + to_string(finishDay) + ", I slapped $" + to_string(targetMoney) + " right onto Big Sal's clipboard!", 30, 1000);
        printText("[Terry]: Sizzle & Grind is officially OURS - and I'm making you co-owner!", 30, 1000);
        printText("\n>>> GOOD ENDING: KINGS OF NEON BAY! <<<\n", 30, 1000);
    } 
    // Third ending if you couldn't reach the money amount
    else {
        printText("[Terry]: The Day " + to_string(maxDays) + " Harbor Festival is over...", 30, 1000);
        printText("[Terry]: We ended up with $" + to_string(player.getMoney()) + ", just short of the $" + to_string(targetMoney) + " lease.", 30, 1000);
        printText("[Terry]: Big Sal towed the truck, but hey - we made a name for ourselves. Next time, we're coming back bigger.", 30, 1000);
        printText("\n>>> ENDING: SO CLOSE, YET SO FAR <<<\n", 30, 1000);
    }

    // Final stats display & thank you ascii
    cout << "\n--- FINAL CAREER STATS ---\n";
    player.displayStats();
    printThanksForPlaying();
}

int main() {

    // Random seeding
    srand(time(0));

    const int MAX_DAYS = 10;

    // INTRO SECTION
    printTitleBanner();

    string playerName;
    cout << "Enter your chef's name: ";
    cin >> playerName;

    string difficulty = pickDifficulty();

    Player player(playerName, difficulty);
    vector<Location*> cityLocations = createCityLocations();

    startPrologue(player);

    // MAIN GAMEPLAY LOOP
    while (player.getPlayerDay() <= MAX_DAYS && player.getReputation() > 0 && player.getMoney() < player.getTargetMoney()) {
        runDayShift(player);

        // After each day check if player won or failed
        if (player.getReputation() <= 0 || player.getMoney() >= player.getTargetMoney()) {
            break;
        }

        // Go out into Neon Bay after every day except the final Day 10 finale
        if (player.getPlayerDay() < MAX_DAYS) {
            runNightShift(player, cityLocations);
        }

        // After each night check if player won or failed
        if (player.getMoney() >= player.getTargetMoney()) {
            break;
        }

        player.nextDay();
    }

    // Ends the game
    showEnding(player, MAX_DAYS);

    freeCityLocations(cityLocations);

    return 0;
}
