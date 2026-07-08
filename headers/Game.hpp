#pragma once

#include "Board.hpp" 
#include "GameConfig.hpp"
#include <iostream>
#include <memory> // חשוב מאוד עבור unique_ptr

class Game {
private:
    Board board;          
    int gameClock = 0;    
    int selectedRow = -1;
    int selectedCol = -1;

    // --- הוסף את המבנה והמשתנה כאן ---
    struct ActiveMove {
        int fromR, fromC, toR, toC;
        int arrivalTime;
        std::shared_ptr<Piece> piece;
    };

    std::unique_ptr<ActiveMove> currentMove; 
    // --------------------------------

    void resetSelection();

public:
    explicit Game(std::istream& is) : board(is) {}
    int getSelectedRow() const { return selectedRow; }
    void handleClick(int x, int y);
    void advanceTime(int ms); // עדיף להעביר את המימוש ל-cpp
    
    void printBoard(std::ostream& os) const { os << board; }
};