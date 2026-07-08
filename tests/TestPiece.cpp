#include "../headers/doctest.hpp"
#include "Piece.hpp"

TEST_CASE("Piece Unit Tests") {
    SUBCASE("Piece Identification") {
        King king(Side::WHITE);
        CHECK(king.getType() == PieceType::KING);
        CHECK(king.toCanonicalString() == "wK");
    }

    SUBCASE("Movement Validation") {
        Knight knight(Side::WHITE);
        // בדיקת מהלך חוקי לפרש (L shape)
        CHECK(knight.isValidMove(0, 0, 1, 2, false) == true);
        // בדיקת מהלך לא חוקי
        CHECK(knight.isValidMove(0, 0, 0, 1, false) == false);
    }
}