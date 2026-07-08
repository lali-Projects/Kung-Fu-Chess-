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
    
    // ברירת מחדל: אם זה לוח נקי (כמו בטסטים), נרצה להתחיל לקרוא מיד
    bool readingBoard = true; 

    // === שלב 1: אבחון סוג הקלט (VPL מול טסטים) ===
    // נדלג על שורות ריקות ראשוניות כדי למצוא את השורה האמיתית הראשונה בקלט
    while (std::getline(is, line)) {
        if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue; 
        }
        
        // מצאנו את השורה הראשונה! 
        // אם היא מכילה "Board:", סימן שאנחנו בפורמט הרשמי של ה-VPL ולכן נכבה את הקריאה
        if (line.find("Board:") != std::string::npos) {
            readingBoard = false;
        } else {
            // אם היא לא כותרת, היא כבר שורת לוח אמיתית של טסטים – נכניס אותה מיד למערך
            lines.push_back(line);
        }
        break; // יוצאים מלולאת האבחון הראשונית
    }

    // === שלב 2: לולאת איסוף הנתונים הרגילה ===
    while (std::getline(is, line)) {
        // ניקוי שורות ריקות או רווחים לבנים נסתרים
        if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        // זיהוי תחילת הלוח בפורמט VPL
        if (line.find("Board:") != std::string::npos) {
            readingBoard = true;
            continue;
        }
        
        // זיהוי הפקודות ב-VPL - עצירה קריטית כדי לא לבלוע את ה-Commands
        if (line.find("Commands:") != std::string::npos) {
            break; 
        }

        // איסוף השורה במידה ואנחנו במצב קריאה מאושר
        if (readingBoard) {
            lines.push_back(line);
        }
    }
    
    return lines;
}

void Board::validateRowWidths(const std::vector<std::string>& lines) {
    // 1. הגנה מפני קלט ריק לחלוטין (מונע קריסת זיכרון ומאפס משתנים)
    if (lines.empty()) {
        this->rows = 0;
        this->cols = 0;
        throw std::runtime_error("ROW_WIDTH_MISMATCH");
    }

    this->rows = lines.size();
    this->cols = 0; 
    
    // 2. קביעת מספר העמודות המצופה לפי השורה הראשונה
    std::stringstream first(lines[0]);
    std::string dummy;
    while (first >> dummy) this->cols++;

    // 3. וידוא שכל שאר השורות מחזיקות בדיוק באותו אורך עמודות
    for (size_t r = 1; r < lines.size(); ++r) {
        std::stringstream ss(lines[r]);
        int current_cols = 0;
        while (ss >> dummy) current_cols++;
        
        // אם השורה קצרה מדי, ארוכה מדי או ריקה (current_cols != cols) - זו שגיאה!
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