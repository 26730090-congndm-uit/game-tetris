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

void removeLine(int& score, int& level, int& lines) {
    int linesCleared = 0;

    for (int i = H - 2; i >= 1; i--) {
        bool isFull = true;
        for (int j = 1; j <= W - 2; j++) {
            if (board[i][j] == ' ') {
                isFull = false;
                break;
            }
        }
        if (isFull) {
            linesCleared++;
            for (int ii = i; ii > 1; ii--) {
                for (int jj = 1; jj <= W - 2; jj++) {
                    board[ii][jj] = board[ii - 1][jj];
                }
            }
            for (int jj = 1; jj <= W - 2; jj++) {
                board[1][jj] = ' ';
            }
            i++;
            draw();
            _sleep(CLEAR_DELAY);
        }
    }

    if (linesCleared > 0) {
        lines += linesCleared;
        int basePoints[] = {0, 100, 300, 500, 800};
        score += basePoints[linesCleared] * level;
        level = 1 + (lines / 10);
    }
}
