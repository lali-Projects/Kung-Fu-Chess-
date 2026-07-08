#include "../headers/doctest.hpp"
#include "Game.hpp"
#include <sstream>

TEST_CASE("Game Logic & Time Unit Tests") {
    std::string boardStr = "wR . .\n. . .\n. . .\n";
    std::stringstream ss(boardStr);
    Game game(ss);

    SUBCASE("Click validation (isPieceAnimating)") {
        game.handleClick(50, 50);  // בחר צריח
        game.handleClick(250, 50); // יעד
        
        // כאן הכלי "באוויר", לחיצה נוספת לא אמורה לשנות כלום
        game.handleClick(50, 50); 
        // בדיקה שהלוח עדיין לא השתנה
        std::stringstream out;
        game.printBoard(out);
        CHECK(out.str().find("wR") != std::string::npos);
    }

    SUBCASE("AdvanceTime and processCompletedMoves") {
        game.handleClick(50, 50);
        game.handleClick(250, 50);
        
        game.advanceTime(1000); // קידום זמן לסיום המהלך
        
        std::stringstream out;
        game.printBoard(out);
        CHECK(out.str() == ". . wR\n. . .\n. . .\n");
    }
}