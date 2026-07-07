#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include "Piece.h"

class Board {
private:
    int rows;
    int cols;
    std::vector<std::vector<std::shared_ptr<Piece>>> grid;

public:
    Board(int r, int c);
   explicit Board(std::istream& is);


    int getRows() const;
    int getCols() const;

    std::shared_ptr<Piece> getPieceAt(int r, int c) const;
    void setPieceAt(int r, int c, std::shared_ptr<Piece> piece);

   friend std::ostream& operator<<(std::ostream& os, const Board& board);
};

#endif // BOARD_H