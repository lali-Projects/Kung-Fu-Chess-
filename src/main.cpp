#include <iostream>
#include <string>
#include <sstream>
#include "Game.hpp" // ודא שכל הקבצים כלולים נכון

int main() {
    // 1. יצירת המשחק מהקלט (הלוח הראשוני)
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
            game.advanceTime(ms); // כאן הקסם של איטרציה 6 קורה
        } 
        else if (command == "print") {
            std::string sub;
            std::cin >> sub; // קורא את ה-"board"
            if (sub == "board") {
                game.printBoard(std::cout);
            }
        }
    }
    return 0;
}