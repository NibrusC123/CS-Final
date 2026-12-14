#include "Prologue.h"
#include <iostream>
#include "Art.h"
#include <string>
#include <chrono>
#include <thread>

using namespace std;
void startPrologue(Player& player) {
    int userInput;
    printText("\n[Terry]: Can you get up?", 40, 1000);
    printText("[Terry]: You do this every time.", 40, 1000);
    printText("[Terry]: I know you're lazy but that food truck doesn't pay itself.\n", 40, 1000);

    printText("What do want to do? (Type 1 or 2)\n", 25, 500);
    printText("1. Get up", 25, 250);
    printText("2. Sleep in\n", 25, 250);

    cin >> userInput;

    if (userInput == 1) {
        printText("\n[" + player.getPlayerName() + "]: Yes, yes I'm getting up.", 25, 1000);
        printText("[Terry]: You better or else you're not getting paid.", 25, 1000);
    } else if (userInput == 2) {
        printText("\n[" + player.getPlayerName() + "]: Can I sleep in juuuust a littttle longer...", 25, 1000);
        startPrologue(player); // Restart the prologue if the player chooses to sleep in
    } else {
        printText("\nInvalid choice. Please choose 1 or 2.\n", 40, 1000);
    }

    printText("[Terry]: You look like a mess, you want me to show you the ropes again?\n", 25, 1000);
    printText("What do want to do?\n", 25, 500);
    printText("1. Show Tutorial", 25, 250);
    printText("2. Skip Tutorial\n", 25, 250);

    cin >> userInput;

    if (userInput == 1) {
        runTutorial(player);
    } else if (userInput == 2) {
        printText("\n[" + player.getPlayerName() + "]: No thanks, I got this.", 25, 1000);
        printText("[Terry]: Alright, but don't come crying to me when you mess up.\n", 25, 1000);
    } else {
        printText("\nInvalid choice. Please choose 1 or 2.\n", 40, 1000);
    }

}

void runTutorial(Player& player) {
    int numInput;
    string textInput;
    printText("\n[Terry]: Alright, let's go over the basics one more time.", 40, 1000);
    printText("[Terry]: Imagine I'm a customer.", 40, 1000);
    printText("[Terry]: \"Hey can I get a Sizzle Burger?\"\n", 40, 1000);
    printText("[Cooking Station]: [1] Grill Patty [2] Toast Bun [3] Add Cheese [4] Chop Fries [5] Deep Fry", 25, 1000);
    printText("[6] Tortilla [7] Put Sauce [8] Extra Spice [9] Wrap & Serve\n", 25, 1000);
    printText("[Terry]: Remember you have to do the EXACT sequence to make our burgers. Nothing but the best. (Type numbers in order one after the other with no spaces)", 40, 1000);
    printText("[Terry]: If you forget the sequence of any of our items you can always consult our cookbook. (Type \"cookbook\")\n", 40, 1000);
    
    cin >> textInput;

    while (textInput != "cookbook") {
        printText("\n[Terry]: You should really give that cookbook a look. (Type \"cookbook\" to see the recipes.)\n", 40, 1000);
        cin >> textInput;
    }
    printCookbook();
    this_thread::sleep_for(chrono::milliseconds(2000));

    printText("\n[Terry]: Now let's try making a Sizzle Burger. (Type the sequence of numbers for the Sizzle Burger.)\n", 40, 1000);
    printText("[Cooking Station]: [1] Grill Patty [2] Toast Bun [3] Add Cheese [4] Chop Fries [5] Deep Fry", 25, 1000);
    printText("[6] Tortilla [7] Put Sauce [8] Extra Spice [9] Wrap & Serve\n", 25, 1000);

    cin >> numInput;

    while (numInput != 2139) {
        printText("\n[Terry]: That's not right. Maybe consult the cookbook again. (Type the sequence of numbers for the Sizzle Burger.)\n", 40, 1000);
        cin >> numInput;
    }

    printText("\n[Terry]: Looks like you're not a complete waste of space.", 40, 1000);
    printText("[Terry]: Now let's go we got customers to serve!\n", 40, 1000);

}