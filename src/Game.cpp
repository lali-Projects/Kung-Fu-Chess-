#include "Game.hpp"
#include <cmath> 

// הסרת מספרי קסם
constexpr int CELL_SIZE_PX = 100;

void Game::resetSelection() {
    selectedRow = -1;
    selectedCol = -1;
}

void Game::handleClick(int x, int y) {
    int r = y / CELL_SIZE_PX;
    int c = x / CELL_SIZE_PX;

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
        // החלפת בחירה (Friendly Replace)
        selectedRow = r;
        selectedCol = c;
    } else {
        bool isDestinationOccupied = (clickedPiece != nullptr);

        // 1. בדיקת חוקיות התנועה הכללית (פולימורפיזם)
        if (!selectedPiece->isValidMove(selectedRow, selectedCol, r, c, isDestinationOccupied)) {
            resetSelection();
            return;
        }

        // 2. בדיקת חסימות - פרש מדלג מעל כלים
        if (selectedPiece->getType() != PieceType::KNIGHT) {
            if (!board.isPathClear(selectedRow, selectedCol, r, c)) {
                resetSelection();
                return;
            }
        }

        // 3. ביצוע המהלך בפועל
        board.setPieceAt(r, c, selectedPiece);
        board.setPieceAt(selectedRow, selectedCol, nullptr);
        
        resetSelection();
    }
}