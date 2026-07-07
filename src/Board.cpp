#include "Board.h"
#include <sstream>
#include <iostream>

Board::Board(int r, int c) : rows(r), cols(c) {
    grid.resize(rows, std::vector<std::shared_ptr<Piece>>(cols, nullptr));
}

Board::Board(std::istream& is) {
    // 1. קריאת השורות הרלוונטיות בלבד
    auto lines = readRawLines(is);
    if (lines.empty()) return;

    // 2. ולידציה של אחידות השורות
    validateRowWidths(lines);

    // 3. הקצאת המטריצה
    this->grid.assign(this->rows, std::vector<std::shared_ptr<Piece>>(this->cols, nullptr));

    // 4. אכלוס הלוח
    for (int r = 0; r < this->rows; ++r) {
        std::stringstream ss(lines[r]);
        std::string token;
        int c = 0;

        while (ss >> token && c < this->cols) {
            if (token != ".") {
                if (!isValidToken(token)) {
                    std::cout << "ERROR UNKNOWN_TOKEN\n";
                    exit(0);
                }
                Side side = (token[0] == 'w') ? Side::WHITE : Side::BLACK;
                this->setPieceAt(r, c, std::make_shared<Piece>(side, token.substr(1)));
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

bool Board::isPathClear(int fromR, int fromC, int toR, int toC) const {
    // אם זזים רק משבצת אחת, אין "משבצות בדרך" ולכן המסלול תמיד פנוי
    if (std::abs(toR - fromR) <= 1 && std::abs(toC - fromC) <= 1) {
        return true;
    }

    // קביעת כיוון הצעד (1, 0, או 1-)
    int stepR = (toR > fromR) ? 1 : ((toR < fromR) ? -1 : 0);
    int stepC = (toC > fromC) ? 1 : ((toC < fromC) ? -1 : 0);

    int currR = fromR + stepR;
    int currC = fromC + stepC;

    // סריקת המסלול צעד אחר צעד עד שמגיעים למשבצת היעד
    while (currR != toR || currC != toC) {
        if (getPieceAt(currR, currC) != nullptr) {
            return false; // נמצא חוסם בדרך!
        }
        currR += stepR;
        currC += stepC;
    }

    return true; // המסלול פנוי מחוסמים
}

//פונקציות עזר
std::vector<std::string> Board::readRawLines(std::istream& is) {
    std::string line;
    std::vector<std::string> lines;
    
    while (std::getline(is, line)) {
        // 1. אם השורה ריקה, נדלג
        if (line.empty()) continue;

        // 2. בדיקה קריטית: האם הגענו לחלק של הפקודות? 
        // אם המילה Commands קיימת בשורה, עוצרים מיד (break) ולא מכניסים אותה לוקטור!
        if (line.find("Commands:") != std::string::npos) {
            break;
        }

        // 3. דילוג על כותרת הלוח
        if (line.find("Board:") != std::string::npos) {
            continue;
        }

        // 4. רק שורות לוח אמיתיות נכנסות לכאן
        lines.push_back(std::move(line));
    }
    
    return lines;
}

// פונקציה 2: בודקת ומחשבת מימדים, זורקת שגיאה אם יש חוסר התאמה
void Board::validateRowWidths(const std::vector<std::string>& lines) {
    if (lines.empty()) return;

    // חובה לאפס את המשתנים לפני החישוב!
    this->rows = lines.size();
    this->cols = 0; 
    
    // חישוב עמודות לפי שורה ראשונה
    std::stringstream first(lines[0]);
    std::string dummy;
    while (first >> dummy) this->cols++;

    // בדיקה מול שאר השורות
    for (size_t r = 1; r < lines.size(); ++r) {
        std::stringstream ss(lines[r]);
        int current_cols = 0;
        while (ss >> dummy) current_cols++;
        
        // אם השורה ריקה מתוכן ממשי (current_cols == 0), נדלג עליה
        if (current_cols == 0) continue; 

        if (current_cols != this->cols) {
            std::cout << "ERROR ROW_WIDTH_MISMATCH\n";
            exit(0);
        }
    }
}

// פונקציה 3: בודקת אם הטוקן חוקי בשחמט
bool Board::isValidToken(const std::string& token) const {
    if (token.length() != 2) return false;
    if (token[0] != 'w' && token[0] != 'b') return false;
    
    char type = token[1];
    return (type == 'K' || type == 'Q' || type == 'R' || 
            type == 'B' || type == 'N' || type == 'P');
}

