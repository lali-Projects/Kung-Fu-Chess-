#ifndef PIECE_H
#define PIECE_H

#include <string>
#include <cmath>

enum class Side {
    WHITE,
    BLACK
};

enum class PieceType {
    KING, QUEEN, ROOK, BISHOP, KNIGHT, PAWN
};

// פונקציית עזר להמרת טיפוס הכלי למחרוזת
inline std::string typeToString(PieceType type) {
    switch (type) {
        case PieceType::KING:   return "K";
        case PieceType::QUEEN:  return "Q";
        case PieceType::ROOK:   return "R";
        case PieceType::BISHOP: return "B";
        case PieceType::KNIGHT: return "N";
        case PieceType::PAWN:   return "P";
    }
    return "";
}

// פונקציית עזר לוודא אם תו מסוים מייצג כלי שחמט חוקי
inline bool isValidPieceChar(char c) {
    return c == 'K' || c == 'Q' || c == 'R' || c == 'B' || c == 'N' || c == 'P';
}

// מחלקת בסיס מופשטת
class Piece {
protected:
    Side side;
    PieceType type;

public:
    Piece(Side s, PieceType t) : side(s), type(t) {}
    virtual ~Piece() = default;
    
    Side getSide() const { return side; }
    PieceType getType() const { return type; }
    
    std::string toCanonicalString() const {
        return ((side == Side::WHITE) ? "w" : "b") + typeToString(type);
    }

    // פונקציה וירטואלית טהורה - מקבלת גם פרמטר האם היעד תפוס
    virtual bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const = 0;
};

// =========================================================================
// מחלקות הכלים הספציפיות
// =========================================================================

class King : public Piece {
public:
    King(Side s) : Piece(s, PieceType::KING) {}
    bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const override {
        if (fromR == toR && fromC == toC) return false;
        return (std::abs(toR - fromR) <= 1 && std::abs(toC - fromC) <= 1);
    }
};

class Queen : public Piece {
public:
    Queen(Side s) : Piece(s, PieceType::QUEEN) {}
    bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const override {
        if (fromR == toR && fromC == toC) return false;
        int deltaR = std::abs(toR - fromR);
        int deltaC = std::abs(toC - fromC);
        return (fromR == toR || fromC == toC || deltaR == deltaC);
    }
};

class Rook : public Piece {
public:
    Rook(Side s) : Piece(s, PieceType::ROOK) {}
    bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const override {
        if (fromR == toR && fromC == toC) return false;
        return (fromR == toR || fromC == toC);
    }
};

class Bishop : public Piece {
public:
    Bishop(Side s) : Piece(s, PieceType::BISHOP) {}
    bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const override {
        if (fromR == toR && fromC == toC) return false;
        return (std::abs(toR - fromR) == std::abs(toC - fromC));
    }
};

class Knight : public Piece {
public:
    Knight(Side s) : Piece(s, PieceType::KNIGHT) {}
    bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const override {
        if (fromR == toR && fromC == toC) return false;
        int deltaR = std::abs(toR - fromR);
        int deltaC = std::abs(toC - fromC);
        return (deltaR == 2 && deltaC == 1) || (deltaR == 1 && deltaC == 2);
    }
};

class Pawn : public Piece {
public:
    Pawn(Side s) : Piece(s, PieceType::PAWN) {}
    bool isValidMove(int fromR, int fromC, int toR, int toC, bool destOccupied) const override {
        if (fromR == toR && fromC == toC) return false;
        
        int direction = (side == Side::WHITE) ? -1 : 1; 
        int deltaR = toR - fromR;
        int deltaC = std::abs(toC - fromC);

        if (deltaR != direction) return false; 

        if (deltaC == 0) {
            return !destOccupied; 
        } else if (deltaC == 1) {
            return destOccupied;  
        }
        return false;
    }
};

#endif // PIECE_H