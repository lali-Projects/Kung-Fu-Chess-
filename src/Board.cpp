#include "Board.h"

Board::Board(int r, int c) : rows(r), cols(c) {
    grid.resize(rows, std::vector<std::shared_ptr<Piece>>(cols, nullptr));
}

int Board::getRows() const { return rows; }
int Board::getCols() const { return cols; }

std::shared_ptr<Piece> Board::getPieceAt(int r, int c) const 
{
    if (r < 0 || r >= rows || c < 0 || c >= cols)
    {
     return nullptr;
     }
    return grid[r][c];
}

void Board::setPieceAt(int r, int c, std::shared_ptr<Piece> piece) 
{
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        grid[r][c] = piece;
    }
}