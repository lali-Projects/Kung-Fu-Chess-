#include "Board.h"
#include <sstream>

Board::Board(int r, int c) : rows(r), cols(c) {
    grid.resize(rows, std::vector<std::shared_ptr<Piece>>(cols, nullptr));
}

Board::Board(std::istream& is) {
    std::string line;
    std::vector<std::string> lines;

    // שלב 1: קריאת השורות הגולמיות מהקלט
    while (std::getline(is, line)) {
        if (line.empty()) continue; // דילוג על שורות ריקות
        lines.push_back(std::move(line)); // std::move מונע העתקה כבדה של המחרוזת
    }

    if (lines.empty()) return;

    // שלב 2: הסקת המימדים (Infer Dimensions)
    this->rows = lines.size();
    
    // ספירת העמודות לפי השורה הראשונה
    std::stringstream firstLineStream(lines[0]);
    std::string dummyToken;
    this->cols = 0;
    while (firstLineStream >> dummyToken) {
        this->cols++;
    }

    // שלב 3: הקצאת המטריצה הסופית בדיוק בגודל שהתגלה
    // נניח שאתה משתמש ב-shared_ptr או unique_ptr, הקוד מקצה את המקומות ומאפס אותם
    this->grid.resize(this->rows);
    for (int r = 0; r < this->rows; ++r) {
        this->grid[r] = std::vector<std::shared_ptr<Piece>>(this->cols, nullptr);
    }

    // שלב 4: פענוח ויצירת הכלים ישירות לתוך המטריצה
    for (int r = 0; r < this->rows; ++r) {
        std::stringstream ss(lines[r]);
        std::string token;
        int c = 0;

        while (ss >> token && c < this->cols) {
            if (token != ".") {
                // פירוק לצבע וסוג הכלי
                Side side = (token[0] == 'w') ? Side::WHITE : Side::BLACK;
                std::string type = token.substr(1);
                
                // יצירת הכלי והשמתו ישירות בלוח
                this->setPieceAt(r, c, std::make_shared<Piece>(side, std::move(type)));
            }
            c++;
        }
    }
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

std::ostream& operator<<(std::ostream& os, const Board& board) {
    for (int r = 0; r < board.getRows(); ++r) {
        for (int c = 0; c < board.getCols(); ++c) {
            auto piece = board.getPieceAt(r, c);
            
            if (piece == nullptr) {
                os << "."; 
            } else {
                os << piece->toCanonicalString(); 
            }

           
            if (c < board.getCols() - 1) {
                os << " ";
            }
        }
        os << "\n"; 
    }
    return os;
}