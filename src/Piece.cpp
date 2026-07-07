#include "Piece.h"

Piece::Piece(Side s, std::string t) : side(s), type(std::move(t)) {}

Side Piece::getSide() const { return side; }
std::string Piece::getType() const { return type; }

std::string Piece::toCanonicalString() const {
    std::string result = "";
    result += (side == Side::WHITE) ? 'w' : 'b';
    result += type;
    return result;
}