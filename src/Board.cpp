#include "Board.hpp"
#include <sstream>
#include <stdexcept>

Board::Board(int r, int c) : rows(r), cols(c) {
    grid.resize(rows, std::vector<std::shared_ptr<Piece>>(cols, nullptr));
}

Board::Board(std::istream& is) {
    auto lines = readRawLines(is);
    if (lines.empty()) return;

    validateRowWidths(lines);

    this->grid.assign(this->rows, std::vector<std::shared_ptr<Piece>>(this->cols, nullptr));

    for (int r = 0; r < this->rows; ++r) {
        std::stringstream ss(lines[r]);
        std::string token;
        int c = 0;

        while (ss >> token && c < this->cols) {
            if (token != ".") {
                if (!isValidToken(token)) {
                   throw std::runtime_error("UNKNOWN_TOKEN");
                }
                Side side = (token[0] == 'w') ? Side::WHITE : Side::BLACK;
                char pieceChar = token[1];
                std::shared_ptr<Piece> newPiece = nullptr;

                // דפוס פולימורפי ליצירת האובייקטים (Factory)
                switch (pieceChar) {
                    case 'K': newPiece = std::make_shared<King>(side); break;
                    case 'Q': newPiece = std::make_shared<Queen>(side); break;
                    case 'R': newPiece = std::make_shared<Rook>(side); break;
                    case 'B': newPiece = std::make_shared<Bishop>(side); break;
                    case 'N': newPiece = std::make_shared<Knight>(side); break;
                    case 'P': newPiece = std::make_shared<Pawn>(side); break;
                    default:  throw std::runtime_error("UNKNOWN_TOKEN");
                }
                
                this->setPieceAt(r, c, newPiece);
            }
            c++;
        }
    }
}

int Board::getRows() const { return rows; }
int Board::getCols() const { return cols; }

std::shared_ptr<Piece> Board::getPieceAt(int r, int c) const {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return nullptr;
    return grid[r][c];
}

void Board::setPieceAt(int r, int c, std::shared_ptr<Piece> piece) {
    if (r >= 0 && r < rows && c >= 0 && c < cols) {
        grid[r][c] = piece;
    }
}

bool Board::isValidToken(const std::string& token) const {
    if (token.length() != 2) return false;
    if (token[0] != 'w' && token[0] != 'b') return false;
    return isValidPieceChar(token[1]);
}

bool Board::isPathClear(int fromR, int fromC, int toR, int toC) const {
    int deltaR = toR - fromR;
    int deltaC = toC - fromC;
    
    int stepR = (deltaR == 0) ? 0 : (deltaR > 0 ? 1 : -1);
    int stepC = (deltaC == 0) ? 0 : (deltaC > 0 ? 1 : -1);
    
    int currR = fromR + stepR;
    int currC = fromC + stepC;
    
    while (currR != toR || currC != toC) {
        if (getPieceAt(currR, currC) != nullptr) {
            return false;
        }
        currR += stepR;
        currC += stepC;
    }
    return true;
}

std::vector<std::string> Board::readRawLines(std::istream& is) {
    std::vector<std::string> lines;
    std::string line;
    
    // נתחיל ב-false כברירת מחדל עבור פורמט ה-VPL
    bool readingBoard = false; 

    while (std::getline(is, line)) {
        // 1. ניקוי שורות ריקות או רווחים לבנים
        if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        // 2. זיהוי כותרות וניהול מצבי קריאה
        if (line.find("Board:") != std::string::npos) {
            readingBoard = true;
            continue; // מדלגים על שורת הכותרת עצמה
        }
        
        if (line.find("Commands:") != std::string::npos) {
            break; // עצירה קריטית עבור ה-VPL כדי לא לבלוע את הפקודות
        }

        // 3. הגנת חוסן (Robustness) עבור הטסטים המקומיים:
        // אם מצאנו שורה עם תוכן, ואנחנו לא במצב קריאה, ועדיין לא אספנו כלום -
        // זה אומר שהקלט הוא לוח נקי ללא כותרת "Board:" (כמו בטסט 5)
        if (!readingBoard && lines.empty()) {
            readingBoard = true;
        }

        // 4. איסוף השורה במידה ואנחנו במצב קריאה
        if (readingBoard) {
            lines.push_back(line);
        }
    }
    
    return lines;
}

void Board::validateRowWidths(const std::vector<std::string>& lines) {
    if (lines.empty()) 
   {
    this->rows = 0;
        this->cols = 0;
        throw std::runtime_error("ROW_WIDTH_MISMATCH");
   }

    this->rows = lines.size();
    this->cols = 0; 
    
    std::stringstream first(lines[0]);
    std::string dummy;
    while (first >> dummy) this->cols++;

    for (size_t r = 1; r < lines.size(); ++r) {
        std::stringstream ss(lines[r]);
        int current_cols = 0;
        while (ss >> dummy) current_cols++;
        
        if (current_cols == 0) continue;
        
        if (current_cols != this->cols) {
            throw std::runtime_error("ROW_WIDTH_MISMATCH");
        }
    }
}

  std::ostream& operator<<(std::ostream& os, const Board& board) {
    for (int r = 0; r < board.rows; ++r) {
        for (int c = 0; c < board.cols; ++c) {
            if (board.grid[r][c] == nullptr) {
                os << ".";
            } else {
                os << board.grid[r][c]->toCanonicalString();
            }
            if (c < board.cols - 1) os << " ";
        }
        os << "\n";
    }
    return os;
}