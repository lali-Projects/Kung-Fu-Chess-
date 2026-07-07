#include "Piece.h"
#include <cmath>

Piece::Piece(Side s, std::string t) : side(s), type(std::move(t)) {}

Side Piece::getSide() const { return side; }
std::string Piece::getType() const { return type; }

std::string Piece::toCanonicalString() const {
    std::string result = "";
    result += (side == Side::WHITE) ? 'w' : 'b';
    result += type;
    return result;
}

bool Piece::isValidMove(int fromR, int fromC, int toR, int toC) const {
    // אם השחקן לוחץ באותה משבצת בדיוק - המהלך לא חוקי
    if (fromR == toR && fromC == toC) {
        return false;
    }

    int deltaR = std::abs(toR - fromR);
    int deltaC = std::abs(toC - fromC);

    // 1. מלך (King)
    if (type == "K") {
        // מותר לו לזוז לכל היותר משבצת אחת לכל כיוון
        return (deltaR <= 1 && deltaC <= 1);
    }

    // 2. צריח (Rook)
    if (type == "R") {
        // זז רק באותו קו ישר (רק בשורה או רק בעמודה)
        return (fromR == toR || fromC == toC);
    }

    // 3. רץ (Bishop)
    if (type == "B") {
        // זז רק באלכסון (הפרש השורות שווה להפרש העמודות)
        return (deltaR == deltaC);
    }

    // 4. מלכה (Queen)
    if (type == "Q") {
        // שילוב של צריח ורץ (קו ישר או אלכסון)
        return (fromR == toR || fromC == toC || deltaR == deltaC);
    }

    // 5. פרש (Knight)
    if (type == "N") {
        // זז בצורת L: או (2,1) או (1,2)
        return (deltaR == 2 && deltaC == 1) || (deltaR == 1 && deltaC == 2);
    }
    //6.Pawn
    if (type == "P") {
    // קביעת כיוון התנועה המותר לפי הצבע
    // לבן עולה למעלה (מינוס בשורות), שחור יורד למטה (פלוס בשורות)
    int direction = (side == Side::WHITE) ? -1 : 1; 

    // בדיקה גיאומטרית 1: האם השורה משתנה בדיוק ב-1 ובכיוון הנכון קדימה?
    if (toR - fromR != direction) {
        return false; // חוסם תנועה של 2 משבצות, או תנועה אחורה
    }

    // בדיקה גיאומטרית 2: מותר לזוז או ישר באותה עמודה (0) או אלכסון אחד הצידה (1)
    return (deltaC == 0 || deltaC == 1);
   }
    // אם זה סוג כלי לא מוכר (או פיונת/רגלי שלא נדרש כרגע)
    return false;
}