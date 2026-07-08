#include "Game.hpp"
#include "GameConfig.hpp"
#include <cmath> 



void Game::resetSelection() {
    selectedRow = -1;
    selectedCol = -1;
}

void Game::handleClick(int x, int y) {
    // 1. הגנה: אם מהלך כבר פעיל, התעלם מכל לחיצה נוספת
    if (currentMove != nullptr) return;

    int r = y / GameConfig::CELL_SIZE_PX;
    int c = x / GameConfig::CELL_SIZE_PX;

    // בדיקות גבולות (כפי שהיה לך)
    if (r < 0 || r >= board.getRows() || c < 0 || c >= board.getCols()) return;

    auto clickedPiece = board.getPieceAt(r, c);

    // מצב א': אין בחירה
    if (selectedRow == -1 || selectedCol == -1) {
        if (clickedPiece != nullptr) {
            selectedRow = r; selectedCol = c;
        }
        return;
    }

    // מצב ב': יש בחירה - בדיקת חוקיות
    auto selectedPiece = board.getPieceAt(selectedRow, selectedCol);
    if (clickedPiece != nullptr && clickedPiece->getSide() == selectedPiece->getSide()) {
        selectedRow = r; selectedCol = c; // החלפת בחירה
    } else {
        bool isOccupied = (clickedPiece != nullptr);
        if (!selectedPiece->isValidMove(selectedRow, selectedCol, r, c, isOccupied)) {
            resetSelection(); return;
        }
        if (selectedPiece->getType() != PieceType::KNIGHT && !board.isPathClear(selectedRow, selectedCol, r, c)) {
            resetSelection(); return;
        }

        // --- כאן השינוי: לא מוחקים מהלוח! ---
        currentMove = std::make_unique<ActiveMove>(ActiveMove{
            selectedRow, selectedCol, r, c, 
            gameClock + GameConfig::DEFAULT_TRAVEL_TIME_MS, 
            selectedPiece
        });
        resetSelection();
    }
}

void Game::advanceTime(int ms) {
    gameClock += ms;

    // שינוי ל-'>' כדי שההגעה תקרה רק אם הזמן עבר את זמן ההגעה המתוכנן
    if (currentMove != nullptr && gameClock > currentMove->arrivalTime) {
        board.setPieceAt(currentMove->fromR, currentMove->fromC, nullptr);
        board.setPieceAt(currentMove->toR, currentMove->toC, currentMove->piece);
        currentMove.reset(); 
    }
}







