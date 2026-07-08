#include "doctest.hpp"
#include "Board.hpp"
#include "Piece.hpp" // חשוב להוסיף כדי להכיר את Rook

TEST_CASE("Board boundary conditions") {
    Board b(3, 3);

    SUBCASE("Accessing out of bounds") {
        CHECK(b.getPieceAt(10, 10) == nullptr);
    }

    SUBCASE("Setting piece out of bounds") {
        // יוצרים כלי קונקרטי - Rook
        auto somePiece = std::make_shared<Rook>(Side::WHITE); 
        CHECK_NOTHROW(b.setPieceAt(10, 10, somePiece)); 
    }
}