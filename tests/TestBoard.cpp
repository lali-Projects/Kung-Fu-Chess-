#include "doctest.hpp"
#include "Board.hpp"
TEST_CASE("Board boundary conditions") {
    Board b(3, 3);

    SUBCASE("Accessing out of bounds") {
        // בודק שהפונקציה לא קורסת (Throw exception או מחזירה nullptr)
        CHECK(b.getPieceAt(10, 10) == nullptr);
    }

    SUBCASE("Setting piece out of bounds") {
        // בודק שהקוד מתעלם או מטפל בשגיאה
        auto somePiece = std::make_shared<Piece>(Side::WHITE); // וודא שאתה יוצר אותו נכון לפי הקונסטרקטור שלך
        CHECK_NOTHROW(b.setPieceAt(10, 10, somePiece)); 
    }
}