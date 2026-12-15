#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include "tetris.h"
#include "board.h"
#include "game_logic.h"
#include "ui.h"

using namespace std;

// Hàm tiện ích khởi tạo / chơi lại ván mới:
void resetGame(ULONGLONG& lastFall, int& score, int& speed) {
    initBoard();
    x = 5;
    y = 1;
    delete currentBlock;
    delete nextBlock;
    currentBlock = createBlock(rand() % NUM_BLOCKS);
    nextBlock = createBlock(rand() % NUM_BLOCKS);
    lastFall = GetTickCount64();
    score = 0;
    speed = FALL_SPEED;
    clearScreen();
}

int main() {
    srand(time(0));
    setupConsole();
    hideCursor();

    GameState state = STATE_START;
    ULONGLONG lastFall = GetTickCount64();
    int score = 0;
    int speed = FALL_SPEED;
    bool running = true;

    drawStartScreen();

    while (running) {
        if (state == STATE_START) {
            char c = tolower(_getch());
            if (c == KEY_QUIT) {
                running = false;
            } else {
                resetGame(lastFall, score, speed);
                state = STATE_PLAYING;
            }
        }
        else if (state == STATE_PLAYING) {
            boardDelBlock();

            bool stateChanged = false;
            while (_kbhit()) {
                char c = tolower(_getch());
                if (c == KEY_ROTATE) rotateBlock();
                if (c == KEY_LEFT  && canMove(-1, 0)) x--;
                if (c == KEY_RIGHT && canMove( 1, 0)) x++;
                if (c == KEY_DOWN) {
                    for (int step = 0; step < SOFT_DROP_STEP && canMove(0, 1); step++) {
                        y++;
                    }
                }
                if (c == KEY_PAUSE) {
                    block2Board();
                    state = STATE_PAUSED;
                    draw();
                    drawSidePanel(state, score, speed, nextBlock);
                    stateChanged = true;
                    break;
                }
                if (c == KEY_RESTART) {
                    resetGame(lastFall, score, speed);
                    stateChanged = true;
                    break;
                }
                if (c == KEY_QUIT) {
                    running = false;
                    stateChanged = true;
                    break;
                }
            }
            if (stateChanged) continue;

            ULONGLONG now = GetTickCount64();
            if (now - lastFall >= (ULONGLONG)speed) {
                lastFall = now;
                if (canMove(0, 1)) {
                    y++;
                } else {
                    block2Board();
                    removeLine(score, speed);

                    // Sinh khối mới ở đỉnh bàn chơi
                    x = 5;
                    y = 1;
                    delete currentBlock;
                    currentBlock = nextBlock;
                    nextBlock = createBlock(rand() % NUM_BLOCKS);

                    // Kiểm tra Game Over: khối mới không thể đặt vào bảng
                    if (!canMove(0, 0)) {
                        state = STATE_GAMEOVER;
                        draw();
                        drawSidePanel(state, score, speed, nextBlock);
                        playGameOverEffect();
                        while (_kbhit()) _getch(); // xoá phím bấm thừa trong lúc chạy hiệu ứng
                        drawGameOverScreen(score);
                        continue;
                    }
                    lastFall = GetTickCount64();
                }
            }

            block2Board();
            draw();
            drawSidePanel(state, score, speed, nextBlock);
            Sleep(FRAME_DELAY);
        }
        else if (state == STATE_PAUSED) {
            char c = tolower(_getch());
            if (c == KEY_PAUSE) {
                lastFall = GetTickCount64();
                state = STATE_PLAYING;
            } else if (c == KEY_RESTART) {
                resetGame(lastFall, score, speed);
                state = STATE_PLAYING;
            } else if (c == KEY_QUIT) {
                running = false;
            }
        }
        else if (state == STATE_GAMEOVER) {
            char c = tolower(_getch());
            if (c == KEY_RESTART) {
                resetGame(lastFall, score, speed);
                state = STATE_PLAYING;
            } else if (c == KEY_QUIT) {
                running = false;
            }
        }
    }

    clearScreen();
    cout << "Cam on ban da choi Tetris 2026!" << endl;

    delete currentBlock;
    delete nextBlock;
    return 0;
}
