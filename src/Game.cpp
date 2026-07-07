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
        // החלפת בחירה
        selectedRow = r;
        selectedCol = c;
    } else {
        if (!selectedPiece->isValidMove(selectedRow, selectedCol, r, c)) {
            // אם המהלך אינו חוקי לתבנית התנועה שלו, מאפסים את הבחירה ויוצאים מיד
            selectedRow = -1;
            selectedCol = -1;
            return; 
        }
        // ביצוע מהלך בלוח
        board.setPieceAt(r, c, selectedPiece);
        board.setPieceAt(selectedRow, selectedCol, nullptr);

        // איפוס בחירה
        selectedRow = -1;
        selectedCol = -1;
    }
}