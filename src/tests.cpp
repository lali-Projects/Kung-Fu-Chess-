#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.hpp"
#include "Position.hpp"
#include "Piece.hpp"
#include "Board.hpp"
#include "Game.hpp"
#include <sstream>

// ==========================================================================
// 1. בדיקות עבור מחלקת הכלי (Piece Class)
//    המטרה: לוודא שהכלי שומר נתונים נכון ומחזיר ייצוג טקסטואלי מדויק עבור ה-VPL.
// ==========================================================================
TEST_CASE("Testing Piece Class") {
    
    // אתחול: יוצרים שני כלים לבדיקה באמצעות המחלקות הפולימורפיות החדשות
    King whiteKing(Side::WHITE);
    Pawn blackPawn(Side::BLACK);

    // תת-בדיקה 1: בדיקת פונקציות הגישה (Getters) מול ה-enum class החדש
    SUBCASE("Getters should return correct values") {
        // מוודאים שהמלך הלבן אכן מחזיר שהוא שייך לצד הלבן ושהסוג שלו הוא PieceType::KING
        CHECK(whiteKing.getSide() == Side::WHITE);
        CHECK(whiteKing.getType() == PieceType::KING);
        
        // מוודאים שהחייל השחור אכן מחזיר שהוא שייך לצד השחור ושהסוג שלו הוא PieceType::PAWN
        CHECK(blackPawn.getSide() == Side::BLACK);
        CHECK(blackPawn.getType() == PieceType::PAWN);
    }

    // תת-בדיקה 2: בדיקת הפלט הקנוני (הייצוג הטקסטואלי של הכלי)
    SUBCASE("Canonical string conversion should be correct") {
        // ה-VPL מצפה לקבל סימון כמו wK (White King) או bP (Black Pawn).
        CHECK(whiteKing.toCanonicalString() == "wK");
        CHECK(blackPawn.toCanonicalString() == "bP");
    }
}

// ==========================================================================
// 2. בדיקות עבור אתחול הלוח (Board Initialization)
//    המטרה: לוודא שלוח חדש נבנה במימדים הנכונים ושהוא ריק לחלוטין מכלים.
// ==========================================================================
TEST_CASE("Testing Board Class Initialization") {
    
    // אתחול: מייצרים לוח סטנדרטי בגודל 8 על 8
    Board board(8, 8);

    // תת-בדיקה 1: בדיקת מימדי הלוח
    SUBCASE("Dimensions should be initialized correctly") {
        CHECK(board.getRows() == 8);
        CHECK(board.getCols() == 8);
    }

    // תת-בדיקה 2: בדיקה שהלוח ריק
    SUBCASE("New board should be completely empty (all nullptrs)") {
        for (int r = 0; r < board.getRows(); ++r) {
            for (int c = 0; c < board.getCols(); ++c) {
                CHECK(board.getPieceAt(r, c) == nullptr);
            }
        }
    }
}

// ==========================================================================
// 3. בדיקות מניפולציה (Piece Manipulation)
//    המטרה: לוודא שפעולות ההשמה, הקריאה וההסרה של כלים מהמטריצה עובדות.
// ==========================================================================
TEST_CASE("Testing Board Piece Manipulation (Set/Get/Remove)") {
    
    Board board(4, 4);
    // התאמה: יצירת פרש באמצעות המחלקה הנגזרת Knight
    auto knight = std::make_shared<Knight>(Side::WHITE);

    // תת-בדיקה 1: השמה וקריאה רגילה
    SUBCASE("Setting and getting a piece") {
        board.setPieceAt(1, 2, knight);
        CHECK(board.getPieceAt(1, 2) == knight);
        CHECK(board.getPieceAt(1, 3) == nullptr);
    }

    // תת-בדיקה 2: דריסת כלי (מכניקת "אכילה")
    SUBCASE("Overwriting a piece") {
        board.setPieceAt(1, 2, knight);
        
        // התאמה: יצירת מלכה באמצעות המחלקה הנגזרת Queen
        auto queen = std::make_shared<Queen>(Side::BLACK);
        
        board.setPieceAt(1, 2, queen);
        CHECK(board.getPieceAt(1, 2) == queen);
    }

    // תת-בדיקה 3: הסרת כלי מהלוח
    SUBCASE("Removing a piece by setting nullptr") {
        board.setPieceAt(1, 2, knight);
        CHECK(board.getPieceAt(1, 2) == knight);

        board.setPieceAt(1, 2, nullptr);
        CHECK(board.getPieceAt(1, 2) == nullptr);
    }
}

// ==========================================================================
// 4. בדיקת חוסן וגבולות הלוח (Boundaries & Robustness)
//    המטרה: לוודא שהקוד מוגן מפני חריגות מהמטריצה.
// ==========================================================================
TEST_CASE("Testing Board Boundaries (Robustness)") {
    
    Board board(3, 3);
    // התאמה: יצירת רגלי באמצעות המחלקה הנגזרת Pawn
    auto pawn = std::make_shared<Pawn>(Side::WHITE);

    // תת-בדיקה 1: ניסיון קריאה מחוץ לגבולות
    SUBCASE("Getting outside boundaries should safely return nullptr") {
        CHECK(board.getPieceAt(-1, 0) == nullptr);
        CHECK(board.getPieceAt(0, -1) == nullptr);
        CHECK(board.getPieceAt(3, 0) == nullptr); 
        CHECK(board.getPieceAt(0, 3) == nullptr);
    }

    // תת-בדיקה 2: ניסיון כתיבה מחוץ לגבולות
    SUBCASE("Setting outside boundaries should not crash the program") {
        board.setPieceAt(-1, 0, pawn);
        board.setPieceAt(5, 5, pawn);
        CHECK(board.getPieceAt(0, 0) == nullptr);
    }
}

// ==========================================================================
// 5. בדיקת אתחול מזרם קלט (שחזור הלוח מטקסט)
// ==========================================================================
TEST_CASE("Testing Board initialization from input stream (Iteration 1)") {
    std::string mockInput = "wK . bP\n. wN .\n. . bK\n";
    std::stringstream ss(mockInput);

    Board board(ss);

    CHECK(board.getRows() == 3);
    CHECK(board.getCols() == 3);

    CHECK(board.getPieceAt(0, 0) != nullptr); 
    CHECK(board.getPieceAt(0, 0)->toCanonicalString() == "wK"); 
    CHECK(board.getPieceAt(0, 1) == nullptr); 
    CHECK(board.getPieceAt(2, 2) != nullptr); 
    CHECK(board.getPieceAt(2, 2)->toCanonicalString() == "bK"); 

    std::stringstream outputStream;
    outputStream << board; 
    CHECK(outputStream.str() == mockInput);
}

// ==========================================================================
// 6. בדיקת לוגיקת המשחק וניהול מהלכים (לחיצות והחלפות)
// ==========================================================================
TEST_CASE("Testing Game Logic and Move Management (Iteration 2)") {
    std::string mockBoard = "wR . wK\n. . .\n. . .\n";
    
    SUBCASE("Test 1 & 4: Selection, Friendly Replace, and Movement") {
        std::stringstream ss(mockBoard);
        Game game(ss); 

        game.handleClick(50, 50);   // בחירת wR ב-(0,0)
        game.handleClick(250, 50);  // Friendly Replace ל-wK ב-(0,2)
        game.handleClick(250, 150); // תנועה של ה-wK ל-(1,2)

        std::stringstream output;
        game.printBoard(output);
        
        std::string expectedOutput = "wR . .\n. . wK\n. . .\n";
        CHECK(output.str() == expectedOutput);
    }

    SUBCASE("Test 2: Clicking empty cell does not select") {
        std::stringstream ss(mockBoard);
        Game game(ss);

        game.handleClick(150, 150);
        game.handleClick(250, 250);

        std::stringstream output;
        game.printBoard(output);
        std::string expectedOutput = "wR . wK\n. . .\n. . .\n";
        CHECK(output.str() == expectedOutput);
    }

    SUBCASE("Test 3: Clicking outside board is ignored") {
        std::stringstream ss(mockBoard);
        Game game(ss);

        game.handleClick(50, 50); // בחירת wR
        game.handleClick(350, 50);  
        game.handleClick(-10, 50);  

        std::stringstream output;
        game.printBoard(output);
        std::string expectedOutput = "wR . wK\n. . .\n. . .\n";
        CHECK(output.str() == expectedOutput);
    }
}

// ==========================================================================
// 7. בדיקת תבניות תנועה נקיות (גאומטריה פולימורפית)
// ==========================================================================
TEST_CASE("Testing Piece Movement Patterns (Iteration 3) - Clean Layouts") {

    SUBCASE("King Validation") {
        std::string boardStr = ". . .\n. wK .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(150, 150); // בחירת מלך
        game.handleClick(250, 150); // מהלך חוקי של 1 הצידה

        std::stringstream out;
        game.printBoard(out);
        CHECK(out.str() == ". . .\n. . wK\n. . .\n");

        game.handleClick(250, 150); 
        game.handleClick(50, 150);  // לא חוקי (קפיצה של 2 משבצות)

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . wK\n. . .\n");
    }

    SUBCASE("Rook Validation") {
        std::string boardStr = "wR . .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(50, 50);
        game.handleClick(150, 150); // אלכסון - לא חוקי לצריח

        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wR . .\n. . .\n. . .\n");

        game.handleClick(50, 50);
        game.handleClick(50, 250); // קו ישר - חוקי

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . .\nwR . .\n");
    }

    SUBCASE("Bishop Validation") {
        std::string boardStr = "wB . .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(50, 50);
        game.handleClick(250, 50); // קו ישר - לא חוקי לרץ

        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wB . .\n. . .\n. . .\n");

        game.handleClick(50, 50);
        game.handleClick(250, 250); // אלכסון - חוקי

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . .\n. . wB\n");
    }

    SUBCASE("Knight Validation") {
        std::string boardStr = "wN . .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(50, 50);
        game.handleClick(150, 150); // אלכסון - לא חוקי לפרש

        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wN . .\n. . .\n. . .\n");

        game.handleClick(50, 50);
        game.handleClick(150, 250); // מהלך L - חוקי

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . .\n. wN .\n");
    }
}

// ==========================================================================
// 8. חוסמים בדרך ואכילת כלי אויב (התנהגות הלוח והפרש)
// ==========================================================================
TEST_CASE("Iteration 4: Blockers and Captures") {
    
    SUBCASE("Rook should be blocked by a piece in path") {
        std::string boardStr = "wR wP .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(50, 50);   
        game.handleClick(250, 50);  // ניסיון לחצות את כלי הלבן החוסם
        
        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wR wP .\n. . .\n. . .\n"); 
    }

    SUBCASE("Knight should jump over blockers and capture enemy") {
        std::string knightBoardStr = "wN . .\nbP bP .\n. bB .\n";
        std::stringstream ssKnight(knightBoardStr);
        Game gameKnight(ssKnight);

        gameKnight.handleClick(50, 50);    
        gameKnight.handleClick(150, 250);  // מהלך L מעל החוסמים
        
        std::stringstream out2;
        gameKnight.printBoard(out2);
        
        std::string expected = ". . .\nbP bP .\n. wN .\n";
        CHECK(out2.str() == expected);
    }
}

// ==========================================================================
// 9. חוקי התנועה והאכילה של הרגלי (העברת הלוגיקה הדינמית בהצלחה)
// ==========================================================================
TEST_CASE("Iteration 5: Pawn Movement and Capture Rules") {

    SUBCASE("White Pawn movement and blocking forward") {
        std::string boardStr = ". . .\n. bR .\n. wP .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(150, 250); // בחירת wP
        game.handleClick(150, 150); // צעד קדימה לחסום -> נחסם פולימורפית דרך destOccupied
        
        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == ". . .\n. bR .\n. wP .\n"); 

        game.handleClick(150, 250); 
        game.handleClick(150, 50);  // ניסיון קפיצה של 2 משבצות
        
        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. bR .\n. wP .\n"); 
    }

    SUBCASE("Black Pawn movement and diagonal capture") {
        std::string boardStr = ". bP .\nwR . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(150, 50);  // בחירת bP
        game.handleClick(250, 150); // אלכסון ריק -> לא חוקי
        
        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == ". bP .\nwR . .\n. . .\n"); 

        game.handleClick(150, 50);  
        game.handleClick(150, 150); // צעד ישר למשבצת ריקה -> חוקי
        
        std::stringstream out2;
        game.printBoard(out2);
        std::string expectedForward = ". . .\nwR bP .\n. . .\n";
        CHECK(out2.str() == expectedForward);

        // אתחול מחדש לבדיקת אכילה אלכסונית
        std::stringstream ss2(boardStr);
        Game gameCapture(ss2);

        gameCapture.handleClick(150, 50); // בחירת bP
        gameCapture.handleClick(50, 150);  // אכילה באלכסון של wR תפוס -> חוקי ומצליח
        
        std::stringstream out3;
        gameCapture.printBoard(out3);
        std::string expectedCapture = ". . .\nbP . .\n. . .\n"; 
        CHECK(out3.str() == expectedCapture);
    }
}