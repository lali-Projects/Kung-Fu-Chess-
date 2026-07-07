#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Position.h"
#include "Piece.h"
#include "Board.h"
#include <Game.h>

// ==========================================================================
// 1. בדיקות עבור מחלקת הכלי (Piece Class)
//    המטרה: לוודא שהכלי שומר נתונים נכון ומחזיר ייצוג טקסטואלי מדויק עבור ה-VPL.
// ==========================================================================
TEST_CASE("Testing Piece Class") {
    
    // אתחול: יוצרים שני כלים לבדיקה - מלך לבן וחייל שחור
    Piece whiteKing(Side::WHITE, "K");
    Piece blackPawn(Side::BLACK, "P");

    // תת-בדיקה 1: בדיקת פונקציות הגישה (Getters)
    SUBCASE("Getters should return correct values") {
        // מוודאים שהמלך הלבן אכן מחזיר שהוא שייך לצד הלבן ושהסוג שלו הוא "K"
        CHECK(whiteKing.getSide() == Side::WHITE);
        CHECK(whiteKing.getType() == "K");
        
        // מוודאים שהחייל השחור אכן מחזיר שהוא שייך לצד השחור ושהסוג שלו הוא "P"
        CHECK(blackPawn.getSide() == Side::BLACK);
        CHECK(blackPawn.getType() == "P");
    }

    // תת-בדיקה 2: בדיקת הפלט הקנוני (הייצוג הטקסטואלי של הכלי)
    SUBCASE("Canonical string conversion should be correct") {
        // ה-VPL מצפה לקבל סימון כמו wK (White King) או bP (Black Pawn).
        // בדיקה זו מוודאת שאין שגיאות כתיב או באגים בשרשור הסטרינג של הפונקציה.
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
        // מוודאים שהלוח באמת שמר את המימדים 8x8 שהזנו לו בבנאי
        CHECK(board.getRows() == 8);
        CHECK(board.getCols() == 8);
    }

    // תת-בדיקה 2: בדיקה שהלוח ריק
    SUBCASE("New board should be completely empty (all nullptrs)") {
        // רצים בלולאה כפולה על כל משבצת ומשבצת בלוח (מ-0,0 עד 7,7)
        // ומוודאים שכולן מחזירות nullptr (כלומר, אין אף כלי על הלוח באתחול)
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
    
    // אתחול: מייצרים לוח קטן של 4x4 ומצביע חכם לפרש לבן (Knight)
    Board board(4, 4);
    auto knight = std::make_shared<Piece>(Side::WHITE, "N");

    // תת-בדיקה 1: השמה וקריאה רגילה
    SUBCASE("Setting and getting a piece") {
        // מציבים את הפרש במשבצת [1, 2]
        board.setPieceAt(1, 2, knight);
        
        // מוודאים שכשנבקש את משבצת [1, 2] נקבל בדיוק את אותו הפרש
        CHECK(board.getPieceAt(1, 2) == knight);
        // מוודאים שמשבצת סמוכה שלא נגענו בה ([1, 3]) נשארה ריקה
        CHECK(board.getPieceAt(1, 3) == nullptr);
    }

    // תת-בדיקה 2: דריסת כלי (מכניקת "אכילה")
    SUBCASE("Overwriting a piece") {
        // שמים את הפרש במשבצת [1, 2]
        board.setPieceAt(1, 2, knight);
        
        // מייצרים כלי חדש - מלכה שחורה (Queen)
        auto queen = std::make_shared<Piece>(Side::BLACK, "Q");
        
        // דורסים את המשבצת עם המלכה השחורה (כמו מהלך אכילה בשחמט)
        board.setPieceAt(1, 2, queen);
        
        // מוודאים שכעת המלכה היא זו שנמצאת שם, והפרש כבר לא שם
        CHECK(board.getPieceAt(1, 2) == queen);
    }

    // תת-בדיקה 3: הסרת כלי מהלוח
    SUBCASE("Removing a piece by setting nullptr") {
        // שמים את הפרש במשבצת [1, 2] ומוודאים שהוא שם
        board.setPieceAt(1, 2, knight);
        CHECK(board.getPieceAt(1, 2) == knight);

        // מציבים nullptr באותה משבצת (ההגדרה של פינוי משבצת במשחק שלנו)
        board.setPieceAt(1, 2, nullptr);
        
        // מוודאים שהמשבצת חזרה להיות ריקה לחלוטין
        CHECK(board.getPieceAt(1, 2) == nullptr);
    }
}

// ==========================================================================
// 4. בדיקת חוסן וגבולות הלוח (Boundaries & Robustness)
//    המטרה: לוודא שהקוד מוגן מפני חריגות מהמטריצה (מניעת קריסות מסוג Segfault).
// ==========================================================================
TEST_CASE("Testing Board Boundaries (Robustness)") {
    
    // אתחול: לוח קטן של 3x3 (אינדקסים חוקיים הם רק 0, 1, 2) וחייל לבן
    Board board(3, 3);
    auto pawn = std::make_shared<Piece>(Side::WHITE, "P");

    // תת-בדיקה 1: ניסיון קריאה מחוץ לגבולות
    SUBCASE("Getting outside boundaries should safely return nullptr") {
        // שולחים אינדקסים שליליים או גדולים מדי (באינדקס 3 הלוח כבר נגמר)
        // הקוד של getPieceAt אמור לזהות את זה ולהחזיר nullptr במקום לקרוס
        CHECK(board.getPieceAt(-1, 0) == nullptr);
        CHECK(board.getPieceAt(0, -1) == nullptr);
        CHECK(board.getPieceAt(3, 0) == nullptr); 
        CHECK(board.getPieceAt(0, 3) == nullptr);
    }

    // תת-בדיקה 2: ניסיון כתיבה מחוץ לגבולות
    SUBCASE("Setting outside boundaries should not crash the program") {
        // מנסים להציב כלי במיקומים לא חוקיים (-1 או 5 בלוח של 3x3)
        // פונקציית setPieceAt אמורה לעצור ב-if שלה, להתעלם מהבקשה ולא לקרוס
        board.setPieceAt(-1, 0, pawn);
        board.setPieceAt(5, 5, pawn);
        
        // מוודאים שהלוח עצמו לא השתבש או "התלכלך" במשבצת לגיטימית (כמו 0,0) בעקבות הפעולה
        CHECK(board.getPieceAt(0, 0) == nullptr);
    }
}

TEST_CASE("Testing Board initialization from input stream (Iteration 1)") {
    // 1. נכין מחרוזת טקסט שמדמה קלט של VPL (לוח בגודל 3x3)
    std::string mockInput = "wK . bP\n. wN .\n. . bK\n";
    std::stringstream ss(mockInput);

    // 2. נפעיל את הבנאי החדש שלנו באמצעות זרם המחרוזת
    Board board(ss);

    // 3. בדיקת המימדים שהוסקו (Infer Dimensions)
    CHECK(board.getRows() == 3);
    CHECK(board.getCols() == 3);

    // 4. בדיקה שהכלים נוצרו והונחו במקומות הנכונים
    CHECK(board.getPieceAt(0, 0) != nullptr); // יש כלי ב-0,0
    CHECK(board.getPieceAt(0, 0)->toCanonicalString() == "wK"); // והוא מלך לבן
    
    CHECK(board.getPieceAt(0, 1) == nullptr); // משבצת ריקה ב-0,1
    
    CHECK(board.getPieceAt(2, 2) != nullptr); // יש כלי ב-2,2
    CHECK(board.getPieceAt(2, 2)->toCanonicalString() == "bK"); // והוא מלך שחור

    // 5. בדיקת אופרטור ההדפסה הקנונית
    std::stringstream outputStream;
    outputStream << board; // נדפיס את הלוח לתוך זרם טקסט
    
    // נוודא שהפלט שהודפס זהה לחלוטין לקלט שקיבלנו
    CHECK(outputStream.str() == mockInput);
}

TEST_CASE("Testing Game Logic and Move Management (Iteration 2)") {
    
    // נכין לוח בסיסי בגודל 3x3 עם שני כלים לבנים בדומה לטסט 4 של ה-VPL
   std::string mockBoard = "wR . wK\n. . .\n. . .\n";
    
    SUBCASE("Test 1 & 4: Selection, Friendly Replace, and Movement") {
        std::stringstream ss(mockBoard);
        Game game(ss); // אתחול המשחק מהקלט המדומה

        // 1. לחיצה על (50, 50) -> משבצת (0,0) -> אמור לבחור את ה-wR
        game.handleClick(50, 50);

        // 2. לחיצה על (250, 50) -> משבצת (0,2) -> יש שם כלי ידידותי (wK)
        // לפי הדרישה: הבחירה אמורה להתחלף ל-wK (ולא לבצע תנועה!)
        game.handleClick(250, 50);

        // 3. לחיצה על (250, 150) -> משבצת (1,2) -> משבצת ריקה
        // ה-wK הנבחר אמור לזוז לשם, והבחירה אמורה להתאפס
        game.handleClick(250, 150);

        // נבדוק שהלוח המעודכן נראה בדיוק כפי שה-VPL מצפה בטסט 4
        std::stringstream output;
        game.printBoard(output);
        
        std::string expectedOutput = "wR . .\n. . wK\n. . .\n";
        CHECK(output.str() == expectedOutput);
    }

    SUBCASE("Test 2: Clicking empty cell does not select") {
        std::stringstream ss(mockBoard);
        Game game(ss);

        // לחיצה על משבצת ריקה (150, 150) -> משבצת (1,1) כשאין בחירה
        game.handleClick(150, 150);
        // לחיצה על עוד משבצת ריקה -> לא אמור לקרות כלום
        game.handleClick(250, 250);

        // הלוח אמור להישאר ללא שום שינוי
        std::stringstream output;
        game.printBoard(output);
        std::string expectedOutput = "wR . wK\n. . .\n. . .\n";
        CHECK(output.str() == expectedOutput);
    }

    SUBCASE("Test 3: Clicking outside board is ignored") {
        std::stringstream ss(mockBoard);
        Game game(ss);

        // נבחר את ה-wR ב-(0,0)
        game.handleClick(50, 50);

        // נלחץ מחוץ לגבולות הלוח (הלוח הוא 3x3, כלומר עד 300 פיקסלים)
        game.handleClick(350, 50);  // עמודה 3 (מחוץ ללוח)
        game.handleClick(-10, 50);  // קואורדינטה שלילית

        // הלוח אמור להישאר ללא שינוי (הכלי לא זז בגלל הלחיצות השגויות)
        std::stringstream output;
        game.printBoard(output);
        std::string expectedOutput = "wR . wK\n. . .\n. . .\n";
        CHECK(output.str() == expectedOutput);
    }
}

TEST_CASE("Testing Piece Movement Patterns (Iteration 3) - Clean Layouts") {

    SUBCASE("King Validation") {
        // מלך בודד במרכז הלוח
        std::string boardStr = ". . .\n. wK .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        // נבחר את המלך ב-(1,1) -> פיקסלים (150, 150)
        game.handleClick(150, 150);
        // מהלך חוקי: משבצת אחת ימינה ל-(1,2) -> פיקסלים (250, 150)
        game.handleClick(250, 150);

        std::stringstream out;
        game.printBoard(out);
        CHECK(out.str() == ". . .\n. . wK\n. . .\n");

        // נבחר אותו שוב במיקומו החדש (1,2) -> (250, 150)
        game.handleClick(250, 150);
        // מהלך לא חוקי: קפיצה של 2 משבצות שמאלה ל-(1,0) -> (50, 150)
        game.handleClick(50, 150);

        std::stringstream out2;
        game.printBoard(out2);
        // הלוח לא השתנה!
        CHECK(out2.str() == ". . .\n. . wK\n. . .\n");
    }

    SUBCASE("Rook Validation") {
        std::string boardStr = "wR . .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        // נבחר צריח ב-(0,0) -> (50, 50)
        game.handleClick(50, 50);
        // מהלך לא חוקי: אלכסון ל-(1,1) -> (150, 150)
        game.handleClick(150, 150);

        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wR . .\n. . .\n. . .\n");

        // נבחר צריח ב-(0,0) -> (50, 50)
        game.handleClick(50, 50);
        // מהלך חוקי: קו ישר למטה ל-(2,0) -> (50, 250)
        game.handleClick(50, 250);

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . .\nwR . .\n");
    }

    SUBCASE("Bishop Validation") {
        std::string boardStr = "wB . .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        // נבחר רץ ב-(0,0) -> (50, 50)
        game.handleClick(50, 50);
        // מהלך לא חוקי: קו ישר הצידה ל-(0,2) -> (250, 50)
        game.handleClick(250, 50);

        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wB . .\n. . .\n. . .\n");

        // נבחר רץ ב-(0,0) -> (50, 50)
        game.handleClick(50, 50);
        // מהלך חוקי: אלכסון ל-(2,2) -> (250, 250)
        game.handleClick(250, 250);

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . .\n. . wB\n");
    }

    SUBCASE("Knight Validation") {
        std::string boardStr = "wN . .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        // נבחר פרש ב-(0,0) -> (50, 50)
        game.handleClick(50, 50);
        // מהלך לא חוקי: צעד אחד באלכסון ל-(1,1) -> (150, 150)
        game.handleClick(150, 150);

        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wN . .\n. . .\n. . .\n");

        // נבחר פרש ב-(0,0) -> (50, 50)
        game.handleClick(50, 50);
        // מהלך חוקי: צעד L ל-(2,1) [שתי שורות למטה, עמודה אחת ימינה] -> (150, 250)
        game.handleClick(150, 250);

        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. . .\n. wN .\n");
    }
}

// ==========================================================================
// 8. חוסמים בדרך ואכילת כלי אויב (Iteration 4)
// ==========================================================================
TEST_CASE("Iteration 4: Blockers and Captures") {
    
    SUBCASE("Rook should be blocked by a piece in path") {
        std::string boardStr = "wR wP .\n. . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        game.handleClick(50, 50);   // בחירת צריח ב-(0,0)
        game.handleClick(250, 50);  // ניסיון לעבור ל-(0,2) דרך ה-wP החוסם -> אמור להיכשל
        
        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == "wR wP .\n. . .\n. . .\n"); // הלוח נשאר זהה
    }

    SUBCASE("Knight should jump over blockers and capture enemy") {
        // לוח 3x3 ייעודי לפרש:
        // שורה 0: wN .  .
        // שורה 1: bP bP .  (כלים חוסמים באמצע)
        // שורה 2: .  bB .  (הרץ השחור ב-2,1 נמצא בדיוק במרחק L חוקי של 2 שורות למטה, 1 ימינה)
        std::string knightBoardStr = "wN . .\nbP bP .\n. bB .\n";
        std::stringstream ssKnight(knightBoardStr);
        Game gameKnight(ssKnight);

        gameKnight.handleClick(50, 50);    // בחירת פרש ב-(0,0)
        gameKnight.handleClick(150, 250);  // מהלך L חוקי ל-(2,1) [שורה 2, עמודה 1] לקואורדינטת ה-bB
        
        std::stringstream out2;
        gameKnight.printBoard(out2);
        
        // הפרש דילג בהצלחה מעל ה-bP, ואכל את ה-bB
        std::string expected = ". . .\nbP bP .\n. wN .\n";
        CHECK(out2.str() == expected);
    }
}

// ==========================================================================
// 9. חוקי התנועה והאכילה של הרגלי (Iteration 5)
// ==========================================================================
TEST_CASE("Iteration 5: Pawn Movement and Capture Rules") {

    SUBCASE("White Pawn movement and blocking forward") {
        // לוח 3x3:
        // שורה 0: .  .  .
        // שורה 1: .  bR .   (צריח שחור חוסם ישירות את הרגלי הלבן מלצעוד קדימה)
        // שורה 2: .  wP .   (רגלי לבן ב-2,1)
        std::string boardStr = ". . .\n. bR .\n. wP .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        // טסט 1: רגלי לבן מנסה לצעוד קדימה (למעלה) אל משבצת תפוסה (1,1) -> אמור להיחסם!
        game.handleClick(150, 250); // בחירת wP ב-(2,1)
        game.handleClick(150, 150); // ניסיון לצעוד ל-(1,1) שבו נמצא bR
        
        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == ". . .\n. bR .\n. wP .\n"); // הלוח לא השתנה

        // טסט 2: רגלי לבן מנסה לקפוץ 2 משבצות קדימה ל-(0,1) -> אמור להיחסם! (לפי דרישות האיטרציה)
        game.handleClick(150, 250); // בחירת wP ב-(2,1)
        game.handleClick(150, 50);  // ניסיון לקפוץ ל-(0,1)
        
        std::stringstream out2;
        game.printBoard(out2);
        CHECK(out2.str() == ". . .\n. bR .\n. wP .\n"); // הלוח לא השתנה
    }

    SUBCASE("Black Pawn movement and diagonal capture") {
        // לוח 3x3:
        // שורה 0: .  bP .   (רגלי שחור ב-0,1)
        // שורה 1: wR .  .   (צריח לבן ב-1,0 - נמצא באלכסון מהרגלי השחור)
        // שורה 2: .  .  .
        std::string boardStr = ". bP .\nwR . .\n. . .\n";
        std::stringstream ss(boardStr);
        Game game(ss);

        // טסט 3: רגלי שחור מנסה לצעוד באלכסון למשבצת ריקה (1,2) -> אמור להיחסם!
        game.handleClick(150, 50);  // בחירת bP ב-(0,1)
        game.handleClick(250, 150); // ניסיון לזוז לאלכסון ריק ב-(1,2)
        
        std::stringstream out1;
        game.printBoard(out1);
        CHECK(out1.str() == ". bP .\nwR . .\n. . .\n"); // הלוח לא השתנה

        // טסט 4: רגלי שחור מצעד צעד חוקי קדימה (למטה) למשבצת ריקה (1,1) -> אמור להצליח!
        game.handleClick(150, 50);  // בחירת bP ב-(0,1)
        game.handleClick(150, 150); // צעד ישר למטה ל-(1,1)
        
        std::stringstream out2;
        game.printBoard(out2);
        std::string expectedForward = ". . .\nwR bP .\n. . .\n";
        CHECK(out2.str() == expectedForward);

        // טסט 5: רגלי שחור (שנמצא עכשיו ב-1,1) מנסה לאכול באלכסון את ה-wR שנמצא ב-(1,0) -> לא חוקי (אותה שורה)
        // בוא נבדוק אכילה אלכסונית תקנית מהמצב המקורי. נאתחל מחדש לשם הנוחות:
        std::stringstream ss2(boardStr);
        Game gameCapture(ss2);

        gameCapture.handleClick(150, 50); // בחירת bP ב-(0,1)
        gameCapture.handleClick(50, 150);  // אכילה באלכסון קדימה (למטה ושמאלה) אל (1,0) שבו נמצא wR
        
        std::stringstream out3;
        gameCapture.printBoard(out3);
        std::string expectedCapture = ". . .\nbP . .\n. . .\n"; // ה-wR נאכל והוחלף ב-bP
        CHECK(out3.str() == expectedCapture);
    }
}