#include "DayShift.h"
#include "Art.h"
#include <iostream>
#include <cstdlib>
/*
Used documentation to understand how <ctime> works to be able to implement a time limit
documentation: https://en.cppreference.com/cpp/chrono/c/time 
*/
#include <ctime>
#include <string>
#include <vector>

using namespace std;

vector<string> getMenuNames() {
    vector<string> names;
    names.push_back("Sizzle Burger");
    names.push_back("Street Taco");
    names.push_back("Loaded Fries");
    return names;
}

vector<string> getMenuSequences() {
    vector<string> sequences;
    // base sequences without the final 9
    sequences.push_back("213");
    sequences.push_back("617");
    sequences.push_back("453");
    return sequences;
}

vector<int> getMenuPayouts() {
    vector<int> payouts;
    payouts.push_back(45);
    payouts.push_back(40);
    payouts.push_back(35);
    return payouts;
}

void playMorningStory(Player& player) {
    int d = player.getPlayerDay();
    string goalStr = "$" + to_string(player.getTargetMoney());

    if (d == 1) {
        printText("[Terry]: Alright " + player.getPlayerName() + ", listen up. We're parked right in downtown Neon Bay.", 25, 800);
        printText("[Terry]: Big Sal from the City Permit Office gave us until Day 10 to pay off our " + goalStr + " truck lease.", 25, 900);
        printText("[Terry]: Day 10 is the Neon Bay Harbor Food Festival. Hit " + goalStr + " anytime before then and we are scott free.", 25, 900);
        printText("[Terry]: You're luck got a chill day, customers got patience. Just get the damn orders right.\n", 25, 800);
    } else if (d == 2) {
        printText("[Terry]: Good work yesterday. Word is already getting around Neon Bay.", 25, 800);
        if (player.getDifficulty() == "hard") {
            printText("[Terry]: Customers are getting excited, they will not want to be kept waiting.\n", 25, 800);
        } else {
            printText("[Terry]: Expect a few more picky eaters asking for extra sauce or spice today.\n", 25, 800);
        }
    } else if (d == 3) {
        printText("[Terry]: The lunch rush is picking quite a bit.", 25, 800);
        if (player.getDifficulty() == "medium") {
            printText("[Terry]: Customers are getting excited, they will not want to be kept waiting.", 25, 900);
        }
        printText("[Terry]: I know you have been going out in the city at night. Would not hurt to find some stuff for the truck, just sayin.\n", 25, 800);
    } else if (d == 4) {
        printText("[Terry]: Big Sal drove by this morning glaring at our bumper. Keep that cash stacking.", 25, 800);
        if (player.getDifficulty() == "easy") {
            printText("[Terry]: Customers are getting excited, they will not want to be kept waiting.\n", 25, 800);
        } else if (player.getDifficulty() == "hard") {
            printText("[Terry]: Customers are starting to ask for DOUBLE extras today. Better not disappoint.\n", 25, 800);
        } else {
            cout << endl;
        }
    } else if (d == 5) {
        printText("[Terry]: Halfway to the Day 10 Festival. You're at $" + to_string(player.getMoney()) + " out of " + goalStr + ".", 25, 900);
        printText("[Terry]: The city crowd is getting hungrier. Stay sharp on the grill.\n", 25, 800);
    } else if (d == 6) {
        printText("[Terry]: Watch out today people are ordering DOUBLE extras now and they want it fast.\n", 25, 800);
    } else if (d == 7) {
        printText("[Terry]: Some food bloggers posted about our Sizzle Burgers. Lines are longer than ever, social media eh?\n", 25, 800);
    } else if (d == 8) {
        printText("[Terry]: Only two days left after today. Big Sal already printed the tow papers just in case.", 25, 900);
        printText("[Terry]: Let's prove him wrong.\n", 25, 800);
    } else if (d == 9) {
        printText("[Terry]: Tomorrow is Day 10, the Neon Bay Harbor Food Festival.", 25, 900);
        printText("[Terry]: Tonight is your LAST night to explore Neon Bay, better make it count kid.\n", 25, 900);
    } else if (d == 10) {
        printText("[Terry]: End of the road kid, day 10 The Neon Bay Harbor Food Festival is upon us.", 25, 900);
        printText("[Terry]: Good thing though Pier is packed, every order pays DOUBLE today. Get us to " + goalStr + " or we are done-zo. I believe in ya kid.\n", 25, 1000);
    }
}

string buildExpectedSequence(string baseSeq, string extraCode, int speedLevel) {
    string result = baseSeq;

    // Speed upgrades code
    if (speedLevel >= 1 && result.length() > 1) {
        result = result.substr(1);
    }

    // Additives orderd by customer
    result = result + extraCode + "9";
    return result;
}

bool serveCustomer(Player& player, int customerNum, int totalCustomers, int timeLimit, int& earnedToday) {
    vector<string> menuNames = getMenuNames();
    vector<string> menuSequences = getMenuSequences();
    vector<int> menuPayouts = getMenuPayouts();

    // Pick a random dish
    int dishIndex = rand() % menuNames.size();
    string dishName = menuNames[dishIndex];
    string dishBaseSeq = menuSequences[dishIndex];
    int dishPayout = menuPayouts[dishIndex];

    int day = player.getPlayerDay();
    string diff = player.getDifficulty();
    string extraText = "No extras";
    string extraCode = "";
    int extraPay = 0;

    // Double extras start Day 4 on hard and day 6 on easy/medium
    int doubleExtraStartDay = 6;
    if (diff == "hard") {
        doubleExtraStartDay = 4;
    }

    // Randomly decide if the customer wants extras based on day and difficulty
    int roll = rand() % 100;
    if (day == 1) {
        if (roll < 30) {
            if (rand() % 2 == 0) {
                extraText = "Extra Sauce";
                extraCode = "7";
            } else {
                extraText = "Extra Spice";
                extraCode = "8";
            }
            extraPay = 15;
        }
    } else if (day < doubleExtraStartDay) {
        if (roll < 55) {
            if (rand() % 2 == 0) {
                extraText = "Extra Sauce";
                extraCode = "7";
            } else {
                extraText = "Extra Spice";
                extraCode = "8";
            }
            extraPay = 15;
        }
    } else {
        if (roll < 35) {
            extraText = "Extra Sauce THEN Extra Spice";
            extraCode = "78";
            extraPay = 30;
        } else if (roll < 75) {
            if (rand() % 2 == 0) {
                extraText = "Extra Sauce";
                extraCode = "7";
            } else {
                extraText = "Extra Spice";
                extraCode = "8";
            }
            extraPay = 15;
        }
    }

    string expected = buildExpectedSequence(dishBaseSeq, extraCode, player.getSpeedLevel());

    // time_t is a variable that stores points in time of time(0) aka the amount of seconds since that one point
    time_t startTime = time(0);
    string input;

    // Loop until the player either enters a valid sequence or asks to see the cookbook
    while (true) {
        cout << "--------------------------------------------------------------------\n";
        cout << "  CUSTOMER #" << customerNum << " of " << totalCustomers << "\n";
        cout << "  \"Hey! Can I get a " << dishName;
        if (extraCode != "") {
            cout << " with " << extraText;
        }
        cout << "?\"\n";

        if (timeLimit > 0) {
            cout << "  Time Limit: " << timeLimit << " seconds";
        } else {
            cout << "  Time Limit: None (Relaxed Shift)";
        }
        if (player.getSpeedLevel() >= 1) {
            cout << "  |  [TURBO GRILL ACTIVE: Skip 1st step!]";
        }
        cout << "\n--------------------------------------------------------------------\n";
        cout << "Station: [1]Patty [2]Bun [3]Cheese [4]Fries [5]Fry [6]Tortilla [7]Sauce [8]Spice [9]Wrap\n";
        cout << "Enter sequence (no spaces) or type \"cookbook\": ";

        cin >> input;

        if (input == "cookbook" || input == "Cookbook") {
            printCookbook();
            continue;
        }
        break;
    }

    // Subtracting from startTime gives us the amount of time that passed so we check after the user inputted their sequence
    int elapsed = (int)(time(0) - startTime);

    int diffPayBonus = 0;
    int wrongCashPenalty = 15;
    int wrongRepPenalty = 10;

    if (diff == "easy") {
        diffPayBonus = 15;
        wrongCashPenalty = 10;
        wrongRepPenalty = 6;
    } else if (diff == "hard") {
        diffPayBonus = 0;
        wrongCashPenalty = 25;
        wrongRepPenalty = 15;
    }

    int pay = dishPayout + extraPay + player.getTipBonus() + diffPayBonus;
    if (day == 10) {
        pay = pay * 2; // Day 10 Festival pays double!
    }

    // Results of whatever the user inputs
    if (input == expected) {
        if (timeLimit > 0 && elapsed > timeLimit) {
            int halfPay = pay / 2;
            cout << "\n[Customer]: \"Finally! Took you " << elapsed << " seconds!\"\n";
            cout << ">> Too slow! Half pay (+$" << halfPay << ") and -5 Reputation.\n\n";
            player.addMoney(halfPay);
            player.changeReputation(-5);
            player.addServed();
            earnedToday += halfPay;
            return true;
        } 
        // Bonus money for speedy service
        else {
            int speedTip = 0;
            if (timeLimit > 0 && elapsed <= timeLimit / 2) {
                speedTip = 20;
                cout << "\n[Customer]: \"WHOA that was fast (" << elapsed << "s)! Keep the change!\"\n";
            } else {
                cout << "\n[Customer]: \"Awesome, smells amazing! Thanks!\"\n";
            }
            int totalPay = pay + speedTip;
            cout << ">> Order nailed! +$" << totalPay << " and +4 Reputation.\n\n";
            player.addMoney(totalPay);
            player.changeReputation(4);
            player.addServed();
            earnedToday += totalPay;
            return true;
        }
    } else {
        cout << "\n[Customer]: \"Ew, this isn't what I ordered at all.\"\n";
        cout << ">> Wrong sequence! Expected: " << expected << "\n";
        cout << ">> Penalty: -$" << wrongCashPenalty << " wasted ingredients and -" << wrongRepPenalty << " Reputation.\n\n";
        player.addMoney(-wrongCashPenalty);
        player.changeReputation(-wrongRepPenalty);
        player.addMistake();
        return false;
    }
}

void printDayReport(Player& player, int servedToday, int mistakesToday, int earnedToday, int repBonus) {
    cout << "\n====================================================================\n";
    cout << "                     END OF DAY " << player.getPlayerDay() << " REPORT\n";
    cout << "====================================================================\n";
    cout << "  Orders Completed : " << servedToday << "\n";
    cout << "  Mistakes Made    : " << mistakesToday << "\n";
    cout << "  Order Earnings   : $" << earnedToday << "\n";
    cout << "  Tip Jar Bonus    : $" << repBonus << " (based on Reputation)\n";
    cout << "  ----------------------------------------------------------------\n";
    cout << "  Total Cash       : $" << player.getMoney() << " / $" << player.getTargetMoney() << " Goal\n";
    cout << "  Reputation       : " << player.getReputation() << "/100\n";
    cout << "  Arcade Chips     : " << player.getChips() << "\n";
    cout << "====================================================================\n\n";
}

void runDayShift(Player& player) {
    int day = player.getPlayerDay();
    string diff = player.getDifficulty();

    printDayStart(day);
    playMorningStory(player);

    // Pick random number of customers and timer based on day + difficulty
    int numCustomers;
    int timeLimit = 0;


    // Random amounts of customers
    if (day == 1) {
        numCustomers = 2 + rand() % 2; // 2 to 3
    } else if (day == 2) {
        numCustomers = 3 + rand() % 2; // 3 to 4
    } else if (day <= 5) {
        numCustomers = 4 + rand() % 2; // 4 to 5
    } else if (day <= 8) {
        numCustomers = 5 + rand() % 2; // 5 to 6
    } else if (day == 9) {
        numCustomers = 6;
    } else {
        numCustomers = 7;
    }

    if (diff == "hard") {
        numCustomers++; // extra customer every day on hard
    }

    // Decide when timers turn on
    int timerStartDay = 3;
    if (diff == "easy") {
        timerStartDay = 4;
    } else if (diff == "hard") {
        timerStartDay = 2;
    }

    // Set time limit based on day and difficulty
    if (day >= timerStartDay) {
        if (day <= 5) {
            timeLimit = 24;
        } else if (day <= 8) {
            timeLimit = 18;
        } else {
            timeLimit = 15;
        }

        if (diff == "easy") {
            timeLimit += 8;
        } else if (diff == "hard") {
            timeLimit -= 4;
            if (timeLimit < 10) {
                timeLimit = 10;
            }
        }
        timeLimit += player.getTimeBonus();
    }

    int servedToday = 0;
    int mistakesToday = 0;
    int earnedToday = 0;

    // Iterate through all customers for a day
    for (int i = 1; i <= numCustomers; i++) {
        bool success = serveCustomer(player, i, numCustomers, timeLimit, earnedToday);
        if (success) {
            servedToday++;
        } else {
            mistakesToday++;
        }

        // Instant win if we hit the money target mid-shift
        if (player.getMoney() >= player.getTargetMoney()) {
            printText("[Terry]: HOLD EVERYTHING! Count that register - we just hit $" + to_string(player.getTargetMoney()) + "!", 25, 1000);
            printText("[Terry]: Slam the window shut early, kid! We saved the truck!\n", 25, 1000);
            break;
        }

        // If reputation drops to 0, truck gets shut down immediately
        if (player.getReputation() <= 0) {
            printText("[Terry]: Too many angry customers! The health inspector just shut our window! What have you been doing kid!?", 25, 1000);
            break;
        }
    }

    // Rep calculations
    int repBonus = 0;
    if (player.getReputation() > 0 && player.getMoney() < player.getTargetMoney()) {
        repBonus = player.getReputation() * 2;
        player.addMoney(repBonus);
    }

    printDayReport(player, servedToday, mistakesToday, earnedToday, repBonus);

    // Early ending if player has enough
    if (player.getMoney() >= player.getTargetMoney()) {
        printText("[Terry]: With the tip jar counted, we officially have enough to pay off Big Sal, you really did it kid.\n", 25, 1000);
        return;
    }

    cout << "Press Enter to close up the truck...";
}