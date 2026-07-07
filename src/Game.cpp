#include "Game.h"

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
        // 1. בדיקת חוקיות התנועה הבסיסית של הכלי (מאיטרציה 3)
        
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

        // 3. ביצוע המהלך / אכילה (אם הגענו לכאן, המסלול פנוי ומשבצת היעד ריקה או עם כלי יריב)
        board.setPieceAt(r, c, selectedPiece);
        board.setPieceAt(selectedRow, selectedCol, nullptr);

        // איפוס בחירה
        selectedRow = -1;
        selectedCol = -1;
    }
}