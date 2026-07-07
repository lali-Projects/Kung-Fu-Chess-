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
};

#endif // PIECE_H