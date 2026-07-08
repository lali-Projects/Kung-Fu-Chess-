#include "doctest.hpp"
#include "Piece.hpp"
#include "Board.hpp"

TEST_CASE("Piece move validation") {
    Rook r(Side::WHITE); 
    Board b(8, 8); // יצירת לוח תקין

    SUBCASE("Valid move") {
        CHECK(r.isValidMove(0, 0, 0, 5, false) == true);
    }
    
    SUBCASE("Invalid move - diagonal") {
        CHECK(r.isValidMove(0, 0, 1, 1, false) == false);
    }

    SUBCASE("Invalid move - out of bounds") {
        CHECK(r.isValidMove(0, 0, 99, 99, false) == false);
    }
}