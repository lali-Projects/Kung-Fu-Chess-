#include "Game.h"
#include <cmath> // נדרש עבור std::abs

void Game::handleClick(int x, int y) {
    int r = y / 100;
    int c = x / 100;

    // בדיקת גבולות מול הלוח
    if (r < 0 || r >= board.getRows() || c < 0 || c >= board.getCols()) {
        return;
    }

    auto clickedPiece = board.getPieceAt(r, c);

    // מצב א': אין בחירה
    if (selectedRow == -1 || selectedCol == -1) {
        if (clickedPiece != nullptr) {
            selectedRow = r;
            selectedCol = c;
        }
        return;
    }

    // מצב ב': יש בחירה
    auto selectedPiece = board.getPieceAt(selectedRow, selectedCol);

    if (clickedPiece != nullptr && clickedPiece->getSide() == selectedPiece->getSide()) {
        // החלפת בחירה ( Friendly Replace )
        selectedRow = r;
        selectedCol = c;
    } else {
        // 1. בדיקת חוקיות התנועה הבסיסית של הכלי (מאיטרציה 3 והגיאומטריה של הרגלי מאיטרציה 5)
        if (!selectedPiece->isValidMove(selectedRow, selectedCol, r, c)) {
            selectedRow = -1;
            selectedCol = -1;
            return;
        }

        // 2. בדיקת חוסמים בדרך (איטרציה 4) - פרש (N) מדלג מעל חוסמים ולכן לא נבדק
        if (selectedPiece->getType() != "N") {
            if (!board.isPathClear(selectedRow, selectedCol, r, c)) {
                // יש חוסם בדרך! המהלך מבוטל
                selectedRow = -1;
                selectedCol = -1;
                return;
            }
        }

        // =============================================================
        // --- התוספת החדשה לאיטרציה 5: חוקי הלוח הדינמיים של הרגלי ---
        // =============================================================
        if (selectedPiece->getType() == "P") {
            int deltaC = std::abs(c - selectedCol);

            if (deltaC == 0) {
                // א) צעד ישר קדימה -> חוקי אך ורק אם משבצת היעד ריקה לחלוטין!
                if (clickedPiece != nullptr) {
                    selectedRow = -1;
                    selectedCol = -1;
                    return; // חסום! (אסור לאכול קדימה או לצעוד על כלי קיים)
                }
            } 
            else if (deltaC == 1) {
                // ב) צעד באלכסון -> חוקי אך ורק אם יש שם כלי אויב לאכילה!
                if (clickedPiece == nullptr) {
                    selectedRow = -1;
                    selectedCol = -1;
                    return; // מהלך לא חוקי (אסור לרגלי לצעוד באלכסון לאוויר ריק)
                }
            }
        }
        // =============================================================

        // 3. ביצוע המהלך / אכילה (אם הגענו לכאן, המהלך עבר את כל סינוני הולידציה)
        board.setPieceAt(r, c, selectedPiece);
        board.setPieceAt(selectedRow, selectedCol, nullptr);

        // איפוס בחירה
        selectedRow = -1;
        selectedCol = -1;
    }
}