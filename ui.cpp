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
    system("cls");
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

void drawSidePanel(GameState state, int score, int level, int lines) {
    int col = W + 3; // Vẽ cách mép phải bàn chơi 3 khoảng trắng

    const char* statusText = "PLAYING";
    if (state == STATE_PAUSED)   statusText = "PAUSED ";
    if (state == STATE_GAMEOVER) statusText = "OVER   ";

    gotoXY(col, 0);  cout << "+-----------------------+";
    gotoXY(col, 1);  cout << "|      TETRIS 2026      |";
    gotoXY(col, 2);  cout << "+-----------------------+";
    gotoXY(col, 3);  cout << "| Trang thai : " << statusText << "  |";
    gotoXY(col, 4);  cout << "| Diem (Score): " << score << "      ";
    gotoXY(col, 5);  cout << "| Cap do (Lv) : " << level << "      ";
    gotoXY(col, 6);  cout << "| Hang da xoa : " << lines << "      ";
    gotoXY(col, 7);  cout << "+-----------------------+";
    gotoXY(col, 8);  cout << "|      DIEU KHIEN       |";
    gotoXY(col, 9);  cout << "|  W     : Xoay khoi    |";
    gotoXY(col, 10); cout << "|  A / D : Trai / Phai  |";
    gotoXY(col, 11); cout << "|  S     : Roi nhanh    |";
    gotoXY(col, 12); cout << "|  Space : Tam dung     |";
    gotoXY(col, 13); cout << "|  R     : Choi lai     |";
    gotoXY(col, 14); cout << "|  C     : Thoat game   |";
    gotoXY(col, 15); cout << "+-----------------------+";

    // Hiện khung thông báo nổi bật khi đang Pause
    if (state == STATE_PAUSED) {
        gotoXY(col, 17); cout << ">>>  GAME DANG TAM DUNG  <<<";
        gotoXY(col, 18); cout << "[Space] Tiep tuc | [R] Choi lai";
    } else {
        gotoXY(col, 17); cout << "                            ";
        gotoXY(col, 18); cout << "                               ";
    }
}

void drawGameOverScreen(int score, int level, int lines) {
    clearScreen();
    cout << "============================================" << endl;
    cout << "                                            " << endl;
    cout << "             G A M E   O V E R              " << endl;
    cout << "                                            " << endl;
    cout << "============================================" << endl;
    cout << endl;
    cout << "  KET QUA VAN CHOI:" << endl;
    cout << "    - Diem so (Score) : " << score << endl;
    cout << "    - Cap do (Level)  : " << level << endl;
    cout << "    - Hang da xoa     : " << lines << endl;
    cout << endl;
    cout << "--------------------------------------------" << endl;
    cout << "    [R] : Choi lai tu dau (Restart)" << endl;
    cout << "    [C] : Thoat game" << endl;
    cout << "--------------------------------------------" << endl;
}
