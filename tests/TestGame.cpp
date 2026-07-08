#include <sstream>
#include "doctest.hpp"
#include "Game.hpp"

TEST_CASE("Game state transitions") {
    std::stringstream ss("wR . .\n. . .\n. . .");
    Game game(ss);

    SUBCASE("Clicking empty square when no piece selected") {
        game.handleClick(50, 50); // ריק
        // בדיקה: האם selectedRow נשאר -1? (דורש גישה ל-getter ב-Game)
        CHECK(game.getSelectedRow() == -1); 
    }

    SUBCASE("Illegal move prevents currentMove creation") {
        game.handleClick(50, 50); // בוחר wR
        game.handleClick(150, 150); // מהלך לא חוקי (אלכסון לצריח)
        
        // בדיקה: האם המהלך לא התחיל? 
        // ב-advanceTime לא אמור לקרות כלום
        game.advanceTime(1000);
        // בדוק שהצריח עדיין ב-0,0
    }
}