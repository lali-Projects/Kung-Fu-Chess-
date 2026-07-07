#ifndef PIECE_H
#define PIECE_H

#include <string>

enum class Side {
    WHITE,
    BLACK
};

class Piece {
private:
    Side side;
    std::string type;

public:
    Piece(Side s, std::string t);
    
    Side getSide() const;
    std::string getType() const;
    std::string toCanonicalString() const;
    bool isValidMove(int fromR, int fromC, int toR, int toC) const;
};

#endif // PIECE_H