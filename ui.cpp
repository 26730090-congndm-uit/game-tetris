#include <iostream>
#include <cstdlib>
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

void drawSidePanel(GameState state, int score) {
    int col = W + 3; // Vẽ cách mép phải bàn chơi 3 khoảng trắng

    const char* statusText = "PLAYING";
    if (state == STATE_PAUSED)   statusText = "PAUSED ";
    if (state == STATE_GAMEOVER) statusText = "OVER   ";

    gotoXY(col, 0);  cout << "+-----------------------+";
    gotoXY(col, 1);  cout << "|      TETRIS 2026      |";
    gotoXY(col, 2);  cout << "+-----------------------+";
    gotoXY(col, 3);  cout << "| Trang thai : " << statusText << "  |";
    gotoXY(col, 4);  cout << "| Diem (Score): " << score << "      ";
    gotoXY(col, 5);  cout << "+-----------------------+";
    gotoXY(col, 6);  cout << "|      DIEU KHIEN       |";
    gotoXY(col, 7);  cout << "|  W     : Xoay khoi    |";
    gotoXY(col, 8);  cout << "|  A / D : Trai / Phai  |";
    gotoXY(col, 9);  cout << "|  S     : Roi nhanh    |";
    gotoXY(col, 10); cout << "|  Space : Tam dung     |";
    gotoXY(col, 11); cout << "|  R     : Choi lai     |";
    gotoXY(col, 12); cout << "|  C     : Thoat game   |";
    gotoXY(col, 13); cout << "+-----------------------+";

    // Hiện khung thông báo nổi bật khi đang Pause
    if (state == STATE_PAUSED) {
        gotoXY(col, 15); cout << ">>>  GAME DANG TAM DUNG  <<<";
        gotoXY(col, 16); cout << "[Space] Tiep tuc | [R] Choi lai";
    } else {
        gotoXY(col, 15); cout << "                            ";
        gotoXY(col, 16); cout << "                               ";
    }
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