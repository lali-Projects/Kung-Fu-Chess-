#include "Board.h"
#include <iostream>
#include <Game.h>

int main() {
    // איטרציה1
    // Board board(std::cin);

    // std::cout << board;
   Game game(std::cin);

    std::string command;
    while (std::cin >> command) {
        if (command == "click") {
            int x, y;
            std::cin >> x >> y;
            game.handleClick(x, y);
        } 
        else if (command == "wait") {
            int ms;
            std::cin >> ms;
            game.advanceTime(ms);
        } 
        else if (command == "print") {
            std::string subCommand;
            std::cin >> subCommand; // קריאת המילה "board"
            if (subCommand == "board") {
                game.printBoard(std::cout);
            }
        }
    }
    return 0;
}