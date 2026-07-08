#include "Game.hpp"

/**
 * @brief אתחול המשחק באמצעות העברת זרם הקלט ישירות לבנאי של Board.
 */
Game::Game(std::istream& is) : board(is) {}

/**
 * @brief איפוס הבחירה הנוכחית לערך ברירת מחדל לא תקף.
 */
void Game::resetSelection() {
    selectedRow = GameConfig::INVALID_COORDINATE;
    selectedCol = GameConfig::INVALID_COORDINATE;
}

/**
 * @brief SRP: בדיקה האם משבצת מסוימת מכילה כלי שכרגע נמצא באמצע תנועה ליעד אחר.
 * מונע מצב של לחיצה כפולה או תנועה נוספת של כלי שכבר יצא לדרך.
 */
bool Game::isPieceAnimating(int r, int c) const {
    for (const auto& move : pendingMoves) {
        if (move.fromRow == r && move.fromCol == c) {
            return true; // הכלי הזה כבר בתנועה
        }
    }
    return false;
}

/**
 * @brief SRP & DRY: סריקת וקטור המהלכים הממתינים וביצוע פיזי של אלו שהגיע זמן הגעתם.
 * זוהי הנקודה היחידה בכל האפליקציה שבה מתבצע שינוי פיזי על הלוח בעקבות זמן!
 */
void Game::processCompletedMoves() {
    auto it = pendingMoves.begin();
    while (it != pendingMoves.end()) {
        // אם שעון המשחק הכללי הגיע או עבר את זמן ההגעה המתוכנן של המהלך
        if (currentTimeMs >= it->arrivalTimeMs) {
            
            // שליפת הכלי ממשבצת המקור הפיזית
            auto piece = board.getPieceAt(it->fromRow, it->fromCol);
            
            // עדכון הלוח הפיזי: השמת הכלי ביעד, ופינוי משבצת המקור (כולל טיפול באכילה)
            board.setPieceAt(it->toRow, it->toCol, piece);
            board.setPieceAt(it->fromRow, it->fromCol, nullptr);

            // מחיקת המהלך מהוקטור בצורה בטוחה בזמן ריצה של לולאה
            it = pendingMoves.erase(it);
        } else {
            ++it; // המהלך עדיין בתנועה, נמשיך לבדוק את הבא בתור
        }
    }
}

/**
 * @brief טיפול באירוע לחיצה (click). מפענח קואורדינטות ומבצע וולידציה פולימורפית.
 */
void Game::handleClick(int x, int y) {
    // 1. פענוח קואורדינטות מסך לאינדקסים במטריצה
    int r = y / GameConfig::CELL_SIZE_PX;
    int c = x / GameConfig::CELL_SIZE_PX;

    // 2. בדיקת גבולות הלוח
    if (r < 0 || r >= board.getRows() || c < 0 || c >= board.getCols()) return;
    
    // 3. הגנה ארכיטקטונית: אם נלחץ כלי שכבר "באוויר", נתעלם מהלחיצה
    if (isPieceAnimating(r, c)) return;

    auto clickedPiece = board.getPieceAt(r, c);

    // === מצב א': אין כלי נבחר כרגע ===
    if (selectedRow == GameConfig::INVALID_COORDINATE) {
        if (clickedPiece != nullptr) {
            selectedRow = r;
            selectedCol = c;
        }
        return;
    }

    // === מצב ב': יש כלי נבחר כרגע ===
    auto selectedPiece = board.getPieceAt(selectedRow, selectedCol);
    
    // החלפת בחירה ידידותית (Friendly Replace) אם נלחץ כלי מאותו הצד
    if (clickedPiece != nullptr && clickedPiece->getSide() == selectedPiece->getSide()) {
        selectedRow = r;
        selectedCol = c;
        return;
    }

    // בדיקת חוקיות מהלך פולימורפית (עבור כל כלי בנפרד)
    bool isDestinationOccupied = (clickedPiece != nullptr);
    if (!selectedPiece->isValidMove(selectedRow, selectedCol, r, c, isDestinationOccupied)) {
        resetSelection();
        return;
    }

    // בדיקת חסימות בנתיב (פרש מדלג מעל כלים, שאר הכלים נחסמים)
    if (selectedPiece->getType() != PieceType::KNIGHT) {
        if (!board.isPathClear(selectedRow, selectedCol, r, c)) {
            resetSelection();
            return;
        }
    }

    // === שינוי מהותי של איטרציה 6 ===
    // המהלך חוקי לחלוטין! במקום לשנות את הלוח מיידית, אנו יוצרים מהלך ממתין (Pending Move)
    PendingMove newMove{
        selectedRow, 
        selectedCol, 
        r, 
        c, 
        currentTimeMs + GameConfig::DEFAULT_TRAVEL_TIME_MS // חישוב זמן הגעה עתידי
    };
    
    pendingMoves.push_back(newMove); // רישום המהלך בלוח הטיסות
    resetSelection();                // איפוס הבחירה למהלך הבא
}

/**
 * @brief קידום שעון המשחק ומעבר לעיבוד המהלכים (SRP).
 */
void Game::advanceTime(int ms) {
    currentTimeMs += ms;       // קידום השעון הכללי
    processCompletedMoves();   // בדיקה וביצוע של מהלכים שהגיעו ליעדם
}

/**
 * @brief הדפסת הלוח. ה-Game נשאר Encapsulated ומשתמש ב-operator<< הקיים של Board.
 */
void Game::printBoard(std::ostream& os) const {
    os << board; 
}