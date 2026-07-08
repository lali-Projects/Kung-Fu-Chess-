#ifndef GAME_H
#define GAME_H

#include "Board.hpp"
#include <iostream>

class Game {
private:
    Board board;          
    int gameClock = 0;    
    int selectedRow = -1;
    int selectedCol = -1;

    // פונקציית עזר פרטית למניעת כפילויות קוד (DRY)
    void resetSelection();

public:
   
    explicit Game(std::istream& is) : board(is) {}

    void handleClick(int x, int y);
    void advanceTime(int ms) { gameClock += ms; }
    
    void printBoard(std::ostream& os) const { os << board; }
};

#endif // GAME_H