#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>
#include "ui.h"

using namespace std;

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
