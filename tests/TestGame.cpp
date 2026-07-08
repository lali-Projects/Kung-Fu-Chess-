#include <sstream>
#include "doctest.hpp"
#include "Game.hpp"

TEST_CASE("Game state transitions") {
    std::stringstream ss("wR . .\n. . .\n. . .");
    Game game(ss);

    SUBCASE("Clicking empty square when no piece selected") {
        game.handleClick(50, 50); 
        CHECK(game.getSelectedRow() == -1); 
    }

    SUBCASE("Illegal move prevents currentMove creation") {
        game.handleClick(50, 50); // בוחר wR
        game.handleClick(150, 150); // מהלך לא חוקי
        
        game.advanceTime(1000);
        // כאן תוסיף בדיקה שהצריח נשאר במקום אם יש לך getter ללוח
    }
}