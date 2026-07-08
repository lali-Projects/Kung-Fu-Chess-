#include "../headers/doctest.hpp"
#include "Board.hpp"
#include <sstream>

TEST_CASE("Board Unit Tests") {
    SUBCASE("Initialization and Validation") {
        std::string input = "wR . .\n. . .\n. . .\n";
        std::stringstream ss(input);
        Board board(ss);
        CHECK(board.getRows() == 3);
        CHECK(board.getCols() == 3);
    }
    
    SUBCASE("Row Width Mismatch Validation") {
        std::string badInput = "wR .\n. . .\n";
        std::stringstream ss(badInput);
        CHECK_THROWS_AS(Board b(ss), std::runtime_error);
    }
}