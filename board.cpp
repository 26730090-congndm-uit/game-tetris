#include <iostream>
#include <cstdlib>
#include <windows.h>
#include "board.h"

using namespace std;

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw() {
    COORD pos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

    for (int i = 0; i < H; i++, cout << endl)
        for (int j = 0; j < W; j++) cout << board[i][j];
}

void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
                board[y + i][x + j] = blocks[b][i][j];
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[b][i][j] != ' ')
                board[y + i][x + j] = ' ';
}

void removeLine() {
    int i, j;
    for (i = H - 2; i > 0; i--) {
        for (j = 0; j < W; j++)
            if (board[i][j] == ' ') break;
        if (j == W) {
            for (int ii = i; ii > 0; ii--)
                for (int jj = 0; jj < W; jj++)
                    board[ii][jj] = board[ii - 1][jj];
            i++;
            draw();
            _sleep(CLEAR_DELAY);
        }
    }
}
