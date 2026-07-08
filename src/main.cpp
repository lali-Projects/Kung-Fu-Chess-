#include "Board.hpp"
#include <iostream>
#include "Game.hpp"

int main() {
    // איטרציה1
    // Board board(std::cin);

    // std::cout << board;
    //איטרציה 2
//    Game game(std::cin);

//     std::string command;
//     while (std::cin >> command) {
//         if (command == "click") {
//             int x, y;
//             std::cin >> x >> y;
//             game.handleClick(x, y);
//         } 
//         else if (command == "wait") {
//             int ms;
//             std::cin >> ms;
//             game.advanceTime(ms);
//         } 
//         else if (command == "print") {
//             std::string subCommand;
//             std::cin >> subCommand; // קריאת המילה "board"
//             if (subCommand == "board") {
//                 game.printBoard(std::cout);
//             }
//         }
//     }
//  איטרציה 3
//     Game game(std::cin);

//     std::string command;
//     // לולאה שקוראת פקודות טקסטואליות עד לסיום הקלט
//     while (std::cin >> command) {
//         if (command == "click") {
//             int x, y;
//             std::cin >> x >> y;
//             game.handleClick(x, y);
//         } 
//         else if (command == "wait") {
//             int ms;
//             std::cin >> ms;
//             game.advanceTime(ms);
//         } 
//         else if (command == "print") {
//             std::string subCommand;
//             std::cin >> subCommand; // קריאת המילה "board" שאחרי ה-print
//             if (subCommand == "board") {
//                 game.printBoard(std::cout);
//             }
//         }
//     }

Game game(std::cin);

    std::string command;
    // לולאה שקוראת פקודות טקסטואליות עד לסיום הקלט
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
            std::cin >> subCommand; // קריאת המילה "board" שאחרי ה-print
            if (subCommand == "board") {
                game.printBoard(std::cout);
            }
        }
    }
    return 0;
}