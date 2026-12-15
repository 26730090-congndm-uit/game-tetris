#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include <windows.h>
#include "tetris.h"
#include "board.h"

// Cộng điểm theo số hàng xoá cùng lúc
inline void updateScore(int& score, int linesCleared) {
    int basePoints[] = {0, 100, 300, 500, 800};
    int idx = (linesCleared > 4) ? 4 : linesCleared;
    score += basePoints[idx];
}

// Mỗi hàng xoá được thì khối rơi nhanh hơn
inline void updateSpeed(int& speed, int linesCleared) {
    speed -= linesCleared * SPEED_STEP;
    if (speed < MIN_SPEED) speed = MIN_SPEED;
}

// Xoá các hàng đầy, dồn hàng trên xuống, rồi cập nhật điểm và tốc độ rơi
inline void removeLine(int& score, int& speed) {
    int linesCleared = 0;
    int writeRow = H - 2;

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
        } else {
            if (writeRow != i) {
                for (int j = 1; j <= W - 2; j++) {
                    board[writeRow][j] = board[i][j];
                }
            }
            writeRow--;
        }
    }

    // Điền trống các hàng trên cùng sau khi dồn xuống
    for (int i = writeRow; i >= 1; i--) {
        for (int j = 1; j <= W - 2; j++) {
            board[i][j] = ' ';
        }
    }

    if (linesCleared > 0) {
        draw();
        // Xoá nhiều dòng cùng lúc thì rút ngắn thời gian dừng để phản hồi nhanh hơn
        int delay = (linesCleared > 1) ? (CLEAR_DELAY / 2) : CLEAR_DELAY;
        Sleep(delay);
        updateScore(score, linesCleared);
        updateSpeed(speed, linesCleared);
    }
}

#endif // GAME_LOGIC_H
