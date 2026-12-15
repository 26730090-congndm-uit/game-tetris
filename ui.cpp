#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>
#include "ui.h"

using namespace std;

void setupConsole(int cols, int rows) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;

    COORD maxSize = GetLargestConsoleWindowSize(hOut);
    if (maxSize.X > 0 && cols > maxSize.X) cols = maxSize.X;
    if (maxSize.Y > 0 && rows > maxSize.Y) rows = maxSize.Y;

    // Đảm bảo buffer đủ lớn trước khi chỉnh kích thước cửa sổ
    COORD tmpBuf;
    tmpBuf.X = (csbi.dwSize.X > cols) ? csbi.dwSize.X : (SHORT)cols;
    tmpBuf.Y = (csbi.dwSize.Y > rows) ? csbi.dwSize.Y : (SHORT)rows;
    SetConsoleScreenBufferSize(hOut, tmpBuf);

    // Đặt kích thước cửa sổ vừa khớp khung game
    SMALL_RECT winRect = {0, 0, (SHORT)(cols - 1), (SHORT)(rows - 1)};
    SetConsoleWindowInfo(hOut, TRUE, &winRect);

    // Thu gọn buffer khớp đúng kích thước cửa sổ để không bị cuộn lệch khung
    COORD finalBuf = {(SHORT)cols, (SHORT)rows};
    SetConsoleScreenBufferSize(hOut, finalBuf);
}

void hideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

void gotoXY(int col, int row) {
    COORD pos;
    pos.X = (SHORT)col;
    pos.Y = (SHORT)row;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void clearScreen() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (!GetConsoleScreenBufferInfo(h, &csbi)) return;
    DWORD cells = csbi.dwSize.X * csbi.dwSize.Y;
    DWORD written;
    COORD home = {0, 0};
    FillConsoleOutputCharacterA(h, ' ', cells, home, &written);
    SetConsoleCursorPosition(h, home);
}

void drawStartScreen() {
    clearScreen();
    cout << "============================================" << endl;
    cout << "                                            " << endl;
    cout << "           T E T R I S   2 0 2 6            " << endl;
    cout << "         Do an mon hoc KNNN - Nhom 3        " << endl;
    cout << "                                            " << endl;
    cout << "============================================" << endl;
    cout << endl;
    cout << "  HUONG DAN DIEU KHIEN:" << endl;
    cout << "    [W]     : Xoay khoi 90 do" << endl;
    cout << "    [A]     : Di chuyen sang trai" << endl;
    cout << "    [D]     : Di chuyen sang phai" << endl;
    cout << "    [S]     : Roi nhanh (Soft Drop)" << endl;
    cout << "    [Space] : Tam dung / Tiep tuc (Pause)" << endl;
    cout << "    [R]     : Choi lai tu dau (Restart)" << endl;
    cout << "    [C]     : Thoat game" << endl;
    cout << endl;
    cout << "--------------------------------------------" << endl;
    cout << "  >>> Nhan phim bat ky de BAT DAU choi! <<<" << endl;
    cout << "  >>> Nhan [C] de thoat                 <<<" << endl;
    cout << "--------------------------------------------" << endl;
}

void drawSidePanel(GameState state, int score, int speed, Blocks* nextBlock) {
    const int col = W * 2 + 3;
    const char* border = "+-----------------------------+";
    const char* statusText = "PLAYING";
    if (state == STATE_PAUSED) statusText = "PAUSED";
    else if (state == STATE_GAMEOVER) statusText = "GAME OVER";

    auto drawLine = [col](int row, const string& text) {
        gotoXY(col, row);
        cout << "| " << left << setw(27) << text << " |";
    };

    gotoXY(col, 0); cout << border;
    drawLine(1, "TETRIS 2026");
    gotoXY(col, 2); cout << border;
    drawLine(3, string("Status: ") + statusText);
    drawLine(4, "Score: " + to_string(score));
    drawLine(5, "Fall speed: " + to_string(speed) + " ms");
    gotoXY(col, 6); cout << border;
    drawLine(7, "CONTROLS");
    drawLine(8, "W       Rotate");
    drawLine(9, "A / D   Left / Right");
    drawLine(10, "S       Soft drop");
    drawLine(11, "Space   Pause / Resume");
    drawLine(12, "R       Restart");
    drawLine(13, "C       Quit");
    gotoXY(col, 14); cout << border;
    gotoXY(col, 15); cout << border;

    if (state == STATE_PAUSED) {
        drawLine(16, "GAME PAUSED");
        drawLine(17, "Space: Resume | R: Restart");
    } else if (state == STATE_GAMEOVER) {
        drawLine(16, "GAME OVER!");
        drawLine(17, "Dang chuyen ket qua...");
    } else {
        drawLine(16, "");
        drawLine(17, "");
    }
    gotoXY(col, 18); cout << border;

    // Ô NEXT: luôn vẽ đủ 4 hàng của mẫu 4x4 để ghi đè sạch hình khối trước
    gotoXY(col, 19); cout << border;
    drawLine(20, "NEXT:");
    for (int i = 0; i < 4; i++) {
        string row = "  ";
        for (int j = 0; j < 4; j++) row += (nextBlock->shape[i][j] != ' ') ? "[]" : "  ";
        drawLine(21 + i, row);
    }
    gotoXY(col, 25); cout << border;
}

void playGameOverEffect() {
    const int innerWidth = (W - 2) * 2;
    const string fillRow(innerWidth, '#');

    // Dừng màn hình một lúc để người chơi thấy vị trí thua
    Sleep(450);

    // Hiệu ứng lấp đầy bàn chơi từ dưới lên trên
    for (int row = H - 2; row >= 1; row--) {
        gotoXY(2, row);
        cout << fillRow << flush;
        Sleep(35);
    }

    // Nhấp nháy chữ GAME OVER ở giữa bàn chơi
    const int midRow = H / 2;
    const string banner = "   GAME OVER   ";
    const int bannerCol = 2 + (innerWidth - (int)banner.size()) / 2;
    const string maskBanner(banner.size(), '#');

    for (int k = 0; k < 3; k++) {
        gotoXY(bannerCol, midRow);
        cout << banner << flush;
        Sleep(250);
        gotoXY(bannerCol, midRow);
        cout << maskBanner << flush;
        Sleep(150);
    }

    gotoXY(bannerCol, midRow);
    cout << banner << flush;
    Sleep(500);
}

void drawGameOverScreen(int score) {
    clearScreen();
    cout << "============================================" << endl;
    cout << "                                            " << endl;
    cout << "             G A M E   O V E R              " << endl;
    cout << "                                            " << endl;
    cout << "============================================" << endl;
    cout << endl;
    cout << "  KET QUA VAN CHOI:" << endl;
    cout << "    - Diem so (Score) : " << score << endl;
    cout << endl;
    cout << "--------------------------------------------" << endl;
    cout << "    [R] : Choi lai tu dau (Restart)" << endl;
    cout << "    [C] : Thoat game" << endl;
    cout << "--------------------------------------------" << endl;
}
