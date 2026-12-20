#include "NightShift.h"
#include "Art.h"
#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

// Creates 20 connected locations around Neon Bay using pointers
vector<Location*> createCityLocations() {
    vector<Location*> city;

    // 0: Home Base
    city.push_back(new Location("Food Truck Lot", "Your parked Sizzle & Grind van. Four roads lead out into Neon Bay.", "truck"));

    // 1 - 4: North District (Downtown -> Casino)
    city.push_back(new Location("Neon Main Street", "Bright billboards flicker over a busy avenue lined with late-night crowds.", "street"));
    city.push_back(new Location("Arcade Alleyway", "A tight alley pulsing with bass and glowing pink tubes from the arcade ahead.", "street"));
    city.push_back(new Location("Midnight Diner Corner", "Locals sip coffee outside a chrome 24-hour diner. Good place to hear gossip.", "diner"));
    city.push_back(new Location("Lucky Grill Arcade & Casino", "Ringing slot machines and rigged street dice tables fill the smoky room.", "casino"));

    // 5 - 9: East District (Back Alley -> Supply Shop)
    city.push_back(new Location("Dim Back Alley", "A narrow brick shortcut behind the truck lot. Steam rises from old vents.", "street"));
    city.push_back(new Location("Dumpster Bend", "A sharp turn by rattling dumpsters and a humming soda machine.", "dumpster"));
    city.push_back(new Location("Graffiti Tunnel", "An echoing concrete underpass covered in wild spray-painted food murals.", "street"));
    city.push_back(new Location("Rusty Overpass", "Beneath the highway ramp where night-shift mechanics park their vans.", "street"));
    city.push_back(new Location("Wrench & Grill Supply Shop", "Shelves of heavy-duty kitchen upgrades, steel spatulas, and turbo burners.", "shop"));

    // 10 - 14: South District (Boardwalk -> Harbor Pier)
    city.push_back(new Location("Boardwalk Entrance", "Salty ocean air hits you as wooden planks lead south toward the bay.", "street"));
    city.push_back(new Location("Bait & Tackle Stand", "A crooked wooden shack where an old fisherman mends his nets.", "bait"));
    city.push_back(new Location("Souvenir Strip", "Rows of shuttered tourist booths lit by swaying yellow bulbs.", "street"));
    city.push_back(new Location("Lantern Walkway", "Paper lanterns swing gently above dark rippling harbor water.", "street"));
    city.push_back(new Location("Neon Bay Harbor Pier", "The edge of the pier where the big Day 10 Harbor Food Festival will be held.", "pier"));

    // 15 - 19: West District (Industrial -> Permit Office & Night Bakery)
    city.push_back(new Location("Industrial Strip", "Quiet brick warehouses and buzzing transformers on the west side of town.", "street"));
    city.push_back(new Location("Old Train Tracks", "Rusted freight rails cutting past an abandoned brick depot.", "tracks"));
    city.push_back(new Location("Spice Market Lane", "Closed market stalls that still smell faintly of roasted garlic and chili.", "street"));
    city.push_back(new Location("Permit Office Plaza", "Big Sal's locked City Permit Office. A countdown poster hangs in the window.", "plaza"));
    city.push_back(new Location("Night Bakery", "Warm orange light and the smell of fresh bread pour out of a tiny side door.", "bakery"));

    // Connect Truck Lot (0) to the 4 districts
    city[0]->addExit(city[1]);
    city[0]->addExit(city[5]);
    city[0]->addExit(city[10]);
    city[0]->addExit(city[15]);

    // North District links
    city[1]->addExit(city[2]);
    city[1]->addExit(city[3]);
    city[1]->addExit(city[0]);

    city[2]->addExit(city[4]);
    city[2]->addExit(city[1]);

    city[3]->addExit(city[4]);
    city[3]->addExit(city[1]);

    city[4]->addExit(city[2]);
    city[4]->addExit(city[3]);
    city[4]->addExit(city[0]); // quick cab/walk back to truck

    // East District links
    city[5]->addExit(city[6]);
    city[5]->addExit(city[7]);
    city[5]->addExit(city[0]);

    city[6]->addExit(city[8]);
    city[6]->addExit(city[5]);

    city[7]->addExit(city[8]);
    city[7]->addExit(city[5]);

    city[8]->addExit(city[9]);
    city[8]->addExit(city[6]);
    city[8]->addExit(city[7]);

    city[9]->addExit(city[8]);
    city[9]->addExit(city[0]); // quick walk back to truck

    // South District links
    city[10]->addExit(city[11]);
    city[10]->addExit(city[12]);
    city[10]->addExit(city[0]);

    city[11]->addExit(city[13]);
    city[11]->addExit(city[10]);

    city[12]->addExit(city[13]);
    city[12]->addExit(city[10]);

    city[13]->addExit(city[14]);
    city[13]->addExit(city[11]);
    city[13]->addExit(city[12]);

    city[14]->addExit(city[13]);
    city[14]->addExit(city[0]); // quick walk back to truck

    // West District links
    city[15]->addExit(city[16]);
    city[15]->addExit(city[17]);
    city[15]->addExit(city[0]);

    city[16]->addExit(city[18]);
    city[16]->addExit(city[15]);

    city[17]->addExit(city[18]);
    city[17]->addExit(city[19]);
    city[17]->addExit(city[15]);

    city[18]->addExit(city[16]);
    city[18]->addExit(city[17]);

    city[19]->addExit(city[17]);
    city[19]->addExit(city[0]); // quick walk back to truck

    return city;
}

void freeCityLocations(vector<Location*>& locations) {
    for (int i = 0; i < (int)locations.size(); i++) {
        delete locations[i];
    }
    locations.clear();
}

void resetCityEvents(vector<Location*>& locations) {
    for (int i = 0; i < (int)locations.size(); i++) {
        locations[i]->setVisited(false);
    }
}

void playDiceGame(Player& player) {
    if (player.getChips() <= 0) {
        cout << "\nYou don't have any chips! Buy some at the counter first.\n";
        return;
    }

    int bet;
    cout << "\n--- STREET DICE (Beat the Dealer) --- (Your Chips: " << player.getChips() << ")\n";
    cout << "House Rules: Max bet 20 chips. Beat the dealer's roll to win 2x. Dealer wins ALL ties!\n";
    cout << "How many chips do you want to bet? (0 to cancel): ";
    cin >> bet;

    if (cin.fail() || bet <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (bet > 20) {
        cout << "House limit is 20 chips per roll!\n";
        return;
    }
    if (!player.spendChips(bet)) {
        cout << "You don't have that many chips!\n";
        return;
    }

    // Rigged odds: Player rolls 1-6, Dealer uses a loaded die that rolls 2-6 and wins ties (~33% win chance)
    int playerRoll = 1 + rand() % 6;
    int dealerRoll = 2 + rand() % 5;

    cout << "\nYou roll a:    [ " << playerRoll << " ]\n";
    cout << "Dealer rolls:  [ " << dealerRoll << " ]\n";

    if (playerRoll > dealerRoll) {
        int winnings = bet * 2;
        cout << "YOU BEAT THE HOUSE! +" << winnings << " chips!\n";
        player.addChips(winnings);
    } else if (playerRoll == dealerRoll) {
        cout << "Tie! House rules say dealer takes ties. Lost " << bet << " chips.\n";
    } else {
        cout << "Dealer wins! You lost " << bet << " chips.\n";
    }
}

void playSlotsGame(Player& player) {
    if (player.getChips() <= 0) {
        cout << "\nYou don't have any chips! Buy some at the counter first.\n";
        return;
    }

    int bet;
    cout << "\n--- LUCKY 7 SLOTS --- (Your Chips: " << player.getChips() << ")\n";
    cout << "House Rules: Max bet 20 chips. [7 7 7]=8x | Any Triple=4x | Two 7s=2x | Two $s=Money Back\n";
    cout << "Bet how many chips? (0 to cancel): ";
    cin >> bet;

    if (cin.fail() || bet <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (bet > 20) {
        cout << "Machine limit is 20 chips per spin!\n";
        return;
    }
    if (!player.spendChips(bet)) {
        cout << "Not enough chips!\n";
        return;
    }

    // 5 symbols -> rigged house edge so you can't easily farm to the win goal
    string symbols[5] = {"7", "$", "*", "#", "@"};
    int s1 = rand() % 5;
    int s2 = rand() % 5;
    int s3 = rand() % 5;

    cout << "\nSpinning...\n";
    cout << "  [ " << symbols[s1] << " ]  [ " << symbols[s2] << " ]  [ " << symbols[s3] << " ]\n\n";

    int sevens = 0;
    int dollars = 0;
    if (s1 == 0) sevens++;
    if (s2 == 0) sevens++;
    if (s3 == 0) sevens++;
    if (s1 == 1) dollars++;
    if (s2 == 1) dollars++;
    if (s3 == 1) dollars++;

    if (sevens == 3) {
        int jackpot = bet * 8;
        cout << "MEGA JACKPOT 7-7-7!! You won " << jackpot << " chips!\n";
        player.addChips(jackpot);
    } else if (s1 == s2 && s2 == s3) {
        int win = bet * 4;
        cout << "TRIPLE MATCH! You won " << win << " chips!\n";
        player.addChips(win);
    } else if (sevens == 2) {
        int win = bet * 2;
        cout << "Double 7s! You won " << win << " chips!\n";
        player.addChips(win);
    } else if (dollars == 2) {
        cout << "Double $ - Break even! Got your " << bet << " chips back.\n";
        player.addChips(bet);
    } else {
        cout << "No luck! The machine eats your " << bet << " chips.\n";
    }
}

void visitCasino(Player& player) {
    printText("\nYou push through the glowing doors of the Lucky Grill Arcade & Casino.", 20, 400);

    int choice = 0;
    while (choice != 5) {
        cout << "\n=== LUCKY GRILL ARCADE & CASINO ===\n";
        cout << "Cash: $" << player.getMoney() << "  |  Chips: " << player.getChips() << "\n";
        cout << "(Buy: $10/chip | Cash Out: $9/chip after 10% house fee)\n";
        cout << "1. Buy Chips ($10 each)\n";
        cout << "2. Cash Out Chips ($9 each)\n";
        cout << "3. Play Street Dice\n";
        cout << "4. Play Lucky 7 Slots\n";
        cout << "5. Step Back Into Lobby\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1) {
            int qty;
            cout << "How many chips to buy? ($10 each): ";
            cin >> qty;
            if (!cin.fail() && qty > 0) {
                int cost = qty * 10;
                if (player.spendMoney(cost)) {
                    player.addChips(qty);
                    cout << "Bought " << qty << " chips for $" << cost << ".\n";
                } else {
                    cout << "You don't have enough cash for that.\n";
                }
            } else {
                cin.clear();
                cin.ignore(1000, '\n');
            }
        } else if (choice == 2) {
            int qty;
            cout << "How many chips to cash out? ($9 each): ";
            cin >> qty;
            if (!cin.fail() && qty > 0) {
                if (player.spendChips(qty)) {
                    int cash = qty * 9;
                    player.addMoney(cash);
                    cout << "Cashed out " << qty << " chips for $" << cash << "!\n";
                    if (player.getMoney() >= player.getTargetMoney()) {
                        printText("\nWHOA! That cash-out just pushed you over $" + to_string(player.getTargetMoney()) + "!", 25, 900);
                        return;
                    }
                } else {
                    cout << "You don't have that many chips.\n";
                }
            } else {
                cin.clear();
                cin.ignore(1000, '\n');
            }
        } else if (choice == 3) {
            playDiceGame(player);
        } else if (choice == 4) {
            playSlotsGame(player);
        } else if (choice == 5) {
            cout << "Stepping back out to the casino entrance...\n";
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void visitUpgradeShop(Player& player) {
    printText("\nYou step into Wrench & Grill Supply Shop. Smells like motor oil and stainless steel.", 20, 400);

    int choice = 0;
    while (choice != 5) {
        cout << "\n=== WRENCH & GRILL SUPPLY SHOP === (Cash: $" << player.getMoney() << ")\n";

        cout << "1. Turbo Grill         ($250) - Speed Upgrade: skips 1st prep step in recipes! ";
        if (player.hasItem("Turbo Grill")) cout << "[OWNED]";
        cout << "\n";

        cout << "2. Golden Spatula      ($350) - Adds +$25 tip bonus to every correct order! ";
        if (player.hasItem("Golden Spatula")) cout << "[OWNED]";
        cout << "\n";

        cout << "3. Infrared Heat Lamps ($200) - Adds +6 extra seconds to all timed orders! ";
        if (player.hasItem("Infrared Heat Lamps")) cout << "[OWNED]";
        cout << "\n";

        cout << "4. Neon Roof Sign      ($300) - +20 Reputation and +$15 tip bonus per order! ";
        if (player.hasItem("Neon Roof Sign")) cout << "[OWNED]";
        cout << "\n";

        cout << "5. Leave Shop\n";
        cout << "What do you want to buy? ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1) {
            if (player.hasItem("Turbo Grill")) {
                cout << "You already installed the Turbo Grill!\n";
            } else if (player.spendMoney(250)) {
                player.addItem("Turbo Grill");
                player.upgradeSpeed();
                cout << "Installed Turbo Grill! Remember Rule #3: you skip the 1st step on every recipe now!\n";
            } else {
                cout << "Not enough cash!\n";
            }
        } else if (choice == 2) {
            if (player.hasItem("Golden Spatula")) {
                cout << "You already own the Golden Spatula!\n";
            } else if (player.spendMoney(350)) {
                player.addItem("Golden Spatula");
                player.addTipBonus(25);
                cout << "Bought Golden Spatula! Every order pays +$25 extra!\n";
            } else {
                cout << "Not enough cash!\n";
            }
        } else if (choice == 3) {
            if (player.hasItem("Infrared Heat Lamps")) {
                cout << "You already own Infrared Heat Lamps!\n";
            } else if (player.spendMoney(200)) {
                player.addItem("Infrared Heat Lamps");
                player.addTimeBonus(6);
                cout << "Installed Heat Lamps! You now get +6 extra seconds on timed rushes!\n";
            } else {
                cout << "Not enough cash!\n";
            }
        } else if (choice == 4) {
            if (player.hasItem("Neon Roof Sign")) {
                cout << "You already have the Neon Roof Sign bolted to the roof!\n";
            } else if (player.spendMoney(300)) {
                player.addItem("Neon Roof Sign");
                player.changeReputation(20);
                player.addTipBonus(15);
                cout << "Mounted the Neon Roof Sign! +20 Reputation and +$15 per order!\n";
            } else {
                cout << "Not enough cash!\n";
            }
        } else if (choice == 5) {
            cout << "Leaving the supply shop...\n";
        } else {
            cout << "Invalid option.\n";
        }
    }
}

void visitHarborPier(Player& player, Location* loc) {
    if (loc->isVisited()) {
        cout << "\nThe pier is quiet now. You already walked around here tonight.\n";
        return;
    }

    loc->setVisited(true);
    printText("\nYou walk out to the end of Neon Bay Harbor Pier under the buzzing streetlamps...", 25, 600);

    int event = rand() % 4;
    if (event == 0) {
        printText("You spot a crumpled $50 bill wedged by a bench! Finder's keepers. (+$50)", 25, 600);
        player.addMoney(50);
    } else if (event == 1) {
        printText("A local food vlogger recognizes your apron and gives Sizzle & Grind a shoutout! (+10 Reputation)", 25, 600);
        player.changeReputation(10);
    } else if (event == 2) {
        printText("You find a small pouch with 8 arcade chips near the boardwalk railing! (+8 Chips)", 25, 600);
        player.addChips(8);
    } else {
        printText("You bump into Terry eating leftover fries on the dock.", 25, 600);
        printText("[Terry]: \"Don't burn yourself out, kid. We got this.\" (+5 Reputation)", 25, 600);
        player.changeReputation(5);
    }
}

void visitNightBakery(Player& player, Location* loc) {
    if (loc->isVisited()) {
        cout << "\nThe baker already packed up the rest of the trays for tonight.\n";
        return;
    }

    cout << "\n=== NIGHT BAKERY === (Cash: $" << player.getMoney() << ")\n";
    cout << "[Baker]: \"Late shift? Grab a box of brioche samples for your regulars tomorrow!\"\n";
    cout << "1. Buy Brioche Promo Box ($40) -> +8 Reputation\n";
    cout << "2. Just say thanks and leave\n";
    cout << "Choice: ";

    int choice;
    cin >> choice;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    if (choice == 1) {
        if (player.spendMoney(40)) {
            loc->setVisited(true);
            player.changeReputation(8);
            cout << "Bought fresh brioche samples! Customers are gonna love this. (+8 Reputation)\n";
        } else {
            cout << "Not enough cash for that.\n";
        }
    }
}

void handleSideLocationEvent(Player& player, Location* loc) {
    string t = loc->getType();

    if (t == "plaza") {
        int remaining = player.getTargetMoney() - player.getMoney();
        if (remaining < 0) remaining = 0;
        int daysLeft = 10 - player.getPlayerDay();
        cout << "\n--- BIG SAL'S PERMIT NOTICE ---\n";
        cout << "  Truck: SIZZLE & GRIND\n";
        cout << "  Balance Still Owed: $" << remaining << "\n";
        cout << "  Days Remaining Until Harbor Festival: " << daysLeft << "\n";
        cout << "  Status: TOW TRUCK ON STANDBY\n";
        cout << "-------------------------------\n";
        return;
    }

    if (loc->isVisited()) {
        cout << "\nNothing else going on here tonight.\n";
        return;
    }

    loc->setVisited(true);

    if (t == "diner") {
        int roll = rand() % 2;
        if (roll == 0) {
            printText("\nYou chat with a regular at the diner who swears by your Loaded Fries! (+4 Reputation)", 20, 500);
            player.changeReputation(4);
        } else {
            printText("\nA waiter whispers: \"Don't trust the dice dealer at Lucky Grill - his dice are weighted!\"", 20, 500);
        }
    } else if (t == "dumpster") {
        int roll = rand() % 3;
        if (roll == 0) {
            printText("\nYou check the coin return on the busted soda machine and find $20! (+$20)", 20, 500);
            player.addMoney(20);
        } else if (roll == 1) {
            printText("\nYou find 4 stray arcade chips sitting on a milk crate! (+4 Chips)", 20, 500);
            player.addChips(4);
        } else {
            printText("\nA massive raccoon hisses at you from the dumpster. Better keep moving.", 20, 500);
        }
    } else if (t == "bait") {
        int roll = rand() % 2;
        if (roll == 0) {
            printText("\nThe old fisherman tosses you a lucky $25 bill: \"Bring extra tacos to the Harbor Festival!\" (+$25)", 20, 500);
            player.addMoney(25);
        } else {
            printText("\nThe fisherman nods at you: \"Harbor Festival on Day 10 pays double. Save your energy!\"", 20, 500);
        }
    } else if (t == "tracks") {
        int roll = rand() % 2;
        if (roll == 0) {
            printText("\nYou spot 5 shiny arcade chips glinting next to the train rails! (+5 Chips)", 20, 500);
            player.addChips(5);
        } else {
            printText("\nA distant freight horn echoes down the empty rails. Quiet out here.", 20, 500);
        }
    }
}

void runNightShift(Player& player, vector<Location*>& locations) {
    printNightStart(player.getPlayerDay());
    printText("You lock up the Sizzle & Grind van and step out into Neon Bay.", 25, 600);
    resetCityEvents(locations);

    Location* current = locations[0]; // Start at Food Truck Lot

    while (true) {
        // Instant win check if player reached money goal during night shift
        if (player.getMoney() >= player.getTargetMoney()) {
            printText("\n[Terry]: Yo! You actually got the $" + to_string(player.getTargetMoney()) + "! Get back here, we're paying Big Sal off TONIGHT!\n", 25, 900);
            break;
        }

        string locType = current->getType();
        vector<Location*> exits = current->getExits();

        cout << "\n====================================================================\n";
        cout << "  LOCATION: " << current->getName() << "\n";
        cout << "  " << current->getDescription() << "\n";
        cout << "  Cash: $" << player.getMoney() << "/$" << player.getTargetMoney()
             << " | Chips: " << player.getChips()
             << " | Rep: " << player.getReputation() << "/100\n";
        cout << "====================================================================\n";

        int optionNum = 1;
        int specialOption = -1;

        // Show special interaction option if this location has one
        if (locType == "truck") {
            specialOption = optionNum;
            cout << optionNum++ << ". [ACTION] Sleep in the Van (End Night & Start Day " << (player.getPlayerDay() + 1) << ")\n";
        } else if (locType == "casino") {
            specialOption = optionNum;
            cout << optionNum++ << ". [ENTER] Play Games / Exchange Chips at Lucky Grill Casino\n";
        } else if (locType == "shop") {
            specialOption = optionNum;
            cout << optionNum++ << ". [SHOP] Browse Cooking Upgrades\n";
        } else if (locType == "pier") {
            specialOption = optionNum;
            cout << optionNum++ << ". [EXPLORE] Walk to the End of the Pier\n";
        } else if (locType == "bakery") {
            specialOption = optionNum;
            cout << optionNum++ << ". [VISIT] Talk to the Night Baker\n";
        } else if (locType == "plaza") {
            specialOption = optionNum;
            cout << optionNum++ << ". [CHECK] Read Big Sal's Permit Notice\n";
        } else if (locType == "diner" || locType == "dumpster" || locType == "bait" || locType == "tracks") {
            specialOption = optionNum;
            cout << optionNum++ << ". [LOOK AROUND] Check Out the Area\n";
        }

        int firstExitOption = optionNum;
        for (int i = 0; i < (int)exits.size(); i++) {
            cout << optionNum++ << ". Go to -> " << exits[i]->getName() << "\n";
        }

        int statsOption = optionNum;
        cout << optionNum++ << ". Check Chef Stats & Gear\n";

        cout << "Choose an option: ";
        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == specialOption) {
            if (locType == "truck") {
                printText("\nYou climb into the Sizzle & Grind van and crash for the night...\n", 25, 800);
                break;
            } else if (locType == "casino") {
                visitCasino(player);
            } else if (locType == "shop") {
                visitUpgradeShop(player);
            } else if (locType == "pier") {
                visitHarborPier(player, current);
            } else if (locType == "bakery") {
                visitNightBakery(player, current);
            } else {
                handleSideLocationEvent(player, current);
            }
        } else if (choice >= firstExitOption && choice < firstExitOption + (int)exits.size()) {
            current = exits[choice - firstExitOption];
        } else if (choice == statsOption) {
            player.displayStats();
        } else {
            cout << "Invalid choice, try again.\n";
        }
    }
}
