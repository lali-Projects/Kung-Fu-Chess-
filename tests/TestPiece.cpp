#include "doctest.hpp"
#include "Piece.hpp"
TEST_CASE("Piece move validation") {
    // נניח Rook
    Rook r(Side::WHITE); 
    Board b; // לוח ריק לצורך הבדיקה

    SUBCASE("Valid move") {
        CHECK(r.isValidMove(0, 0, 0, 5, false) == true);
    }
    
    SUBCASE("Invalid move - diagonal") {
        // צריח לא יכול לזוז באלכסון
        CHECK(r.isValidMove(0, 0, 1, 1, false) == false);
    }

    SUBCASE("Invalid move - out of bounds") {
        CHECK(r.isValidMove(0, 0, 99, 99, false) == false);
    }
}