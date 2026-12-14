#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <windows.h>
#include "tetris.h"
#include "board.h"

inline void updateScoreAndLevel(int& score, int& level, int& lines, int linesCleared) {
    if (linesCleared <= 0) return;
    lines += linesCleared;
    int basePoints[] = {0, 100, 300, 500, 800};
    int idx = (linesCleared > 4) ? 4 : linesCleared;
    score += basePoints[idx] * level;
    level = 1 + (lines / 10);
}

inline void removeLineAndScore(int& score, int& level, int& lines) {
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

    updateScoreAndLevel(score, level, lines, linesCleared);
}

inline bool isGameOver() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (blocks[b][i][j] != ' ') {
                int xt = x + j;
                int yt = y + i;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1) return true;
                if (board[yt][xt] != ' ') return true;
            }
        }
    }
    return false;
}

#endif // GAME_LOGIC_H
