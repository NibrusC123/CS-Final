#include "Art.h"
#include <iostream>
#include <chrono>
#include <thread>

using namespace std;

void printText(string text, int charDelay, int endDelay) {
    for (char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(charDelay));
    }
    cout << endl;
    this_thread::sleep_for(chrono::milliseconds(endDelay));
}

void printTitleBanner() {
    cout << R"(
           (  )   (   )  )              (  )   (   )
            ) (   )  (  (                ) (   )  (
           ( )  (   ) )                 ( )  (   )
      ____  ___  _____  _____  _      _____        ___
     / ___||_ _||__  / |__  / | |    | ____|      ( _ )
     \___ \ | |   / /    / /  | |    |  _|        / _ \/\
      ___) || |  / /_   / /_  | |___ | |___      | (_>  <
     |____/|___|/____| /____| |_____||_____|      \___/\/

          ____  ____   ___  _   _  ____
         / ___||  _ \ |_ _|| \ | ||  _ \
        | |  _ | |_) | | | |  \| || | | |
        | |_| ||  _ <  | | | |\  || |_| |
         \____||_| \_\|___||_| \_||____/
    =======================================================
              ~ STREET FOOD BY DAY. HUSTLE BY NIGHT. ~
    =======================================================
)" << "\n";
}

void printCookbook() {
    cout << R"(
      _____________________________________________________
     /                                                     \
    |    ~ SIZZLE & GRIND: TRUCK COOKBOOK & RULES ~         |
    |=======================================================|
    |  [1] Grill Patty   [2] Toast Bun    [3] Add Cheese    |
    |  [4] Chop Fries    [5] Deep Fry     [6] Tortilla      |
    |  [7] Put Sauce     [8] Extra Spice  [9] Wrap & Serve  |
    |-------------------------------------------------------|
    |  RECIPES:                                             |
    |   * Sizzle Burger  : 2 -> 1 -> 3 -> 9                 |
    |   * Street Taco    : 6 -> 1 -> 7 -> 9                 |
    |   * Loaded Fries   : 4 -> 5 -> 3 -> 9                 |
    |-------------------------------------------------------|
    |  GOLDEN RULES:                                        |
    |   1. Always Wrap & Serve (9) DEAD LAST.               |
    |   2. Any extra additives requested go on right        |
    |      BEFORE wrapping (e.g., 2 -> 1 -> 3 -> [7] -> 9). |
    |   3. Speed upgrades skip the first prep step!         |
     \_____________________________________________________/
)" << "\n";
}

void printDayStart(int day) {
    cout << R"(
                   |                                       |
                  /_\             _                       /_\          _
           _     |   |    _      | |       _       _     |   |   _    | |
          | |    |   |   | |     | |      | |     | |    |   |  | |   | |   _
       _  | |  _ |   | _ | |  _  | |  _   | |  _  | |  _ |   |  | | _ | |  | |
   _  | |_| |_| ||   || || |_| | | |_| |  | |_| | | |_| ||   |__| || || |__| |_
  | | |  _   _  ||  _|| ||  _  | |  _  |  |  _  | |  _  ||  _    _|| ||  _   _ |
  | |_| |_| |_| || |_|| || |_| |_| |_| |__| |_| |_| |_| || |_|  |_|| || |_| |_||
================================================================================)" << "\n";
    cout << "                                     DAY " << day << "                                      \n";
    cout << "================================================================================\n\n";
}