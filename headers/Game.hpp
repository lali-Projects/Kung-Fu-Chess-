#pragma once

#include "Board.hpp"
#include "GameConfig.hpp"
#include <vector>
#include <iostream>

/**
 * @class Game
 * @brief מחלקה המנהלת את מחזור החיים של המשחק, הלחיצות וניהול הזמן.
 */
class Game {
private:
    /**
     * @struct PendingMove
     * @brief מבנה נתונים פנימי (Encapsulated) המייצג מהלך שנמצא כרגע בתנועה ("באוויר").
     */
    struct PendingMove {
        int fromRow;        // שורת המקור של הכלי
        int fromCol;        // עמודת המקור של הכלי
        int toRow;          // שורת היעד של הכלי
        int toCol;          // עמודת היעד של הכלי
        int arrivalTimeMs;  // זמן המשחק (השעון הכללי) שבו המהלך אמור להסתיים
    };

    Board board;            // אובייקט הלוח הפיזי (המטריצה)
    
    // מיקומי הבחירה הנוכחית של הכלי
    int selectedRow = GameConfig::INVALID_COORDINATE;
    int selectedCol = GameConfig::INVALID_COORDINATE;
    
    int currentTimeMs = GameConfig::INITIAL_TIME_MS;       // שעון המשחק הכללי (במילישניות)
    std::vector<PendingMove> pendingMoves;                // רשימת המהלכים שנמצאים כרגע באנימציה/בתנועה

    // פונקציות עזר פרטיות (עקרון ה-SRP - כל פונקציה עושה דבר אחד ממוקד)
    void resetSelection();
    bool isPieceAnimating(int r, int c) const;
    void processCompletedMoves();

public:
    /**
     * @brief בנאי המשחק המקבל זרם קלט לבניית הלוח.
     */
    Game(std::istream& is);

    /**
     * @brief טיפול בלחיצת עכבר בקואורדינטות מסך (x, y).
     */
    void handleClick(int x, int y);

    /**
     * @brief קידום שעון המשחק הכללי במילישניות ועיבוד המהלכים שהסתיימו.
     */
    void advanceTime(int ms);

    /**
     * @brief הדפסת הלוח כפי שהוא נראה במצבו הנוכחי (סטטי).
     */
    void printBoard(std::ostream& os) const;
};