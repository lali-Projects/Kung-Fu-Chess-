#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include <iostream>

class Game {
private:
    Board board;          // המשחק מחזיק ומנהל את הלוח
    int gameClock = 0;    // שעון המשחק שייך למנהל המשחק
    
    // ניהול הבחירה הנוכחית
    int selectedRow = -1;
    int selectedCol = -1;

public:
    // בנאי שמאתחל את המשחק ישירות מזרם הקלט (בונה את הלוח פנימית)
    explicit Game(std::istream& is) : board(is) {}

    // פונקציות הניהול של המשחק
    void handleClick(int x, int y);
    void advanceTime(int ms) { gameClock += ms; }
    
    // הדפסת המשחק פשוט מדפיסה את הלוח שלו
    void printBoard(std::ostream& os) const { os << board; }
};

#endif