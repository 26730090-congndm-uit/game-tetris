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
void resetGame(int& tick, int& score, int& speed) {
    initBoard();
    x = 5;
    y = 1;
    b = rand() % NUM_BLOCKS;
    tick = 0;
    score = 0;
    speed = FALL_SPEED;
    clearScreen();
}

int main() {
    srand(time(0));
    hideCursor();

    GameState state = STATE_START;
    int tick = 0;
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
                resetGame(tick, score, speed);
                state = STATE_PLAYING;
            }
        }
        else if (state == STATE_PLAYING) {
            boardDelBlock();

            if (_kbhit()) {
                char c = tolower(_getch());
                if (c == KEY_ROTATE) rotateBlock();
                if (c == KEY_LEFT  && canMove(-1, 0)) x--;
                if (c == KEY_RIGHT && canMove( 1, 0)) x++;
                if (c == KEY_DOWN  && canMove( 0, 1)) y++;
                if (c == KEY_PAUSE) {
                    block2Board();
                    state = STATE_PAUSED;
                    draw();
                    drawSidePanel(state, score, speed);
                    continue;
                }
                if (c == KEY_RESTART) {
                    resetGame(tick, score, speed);
                    continue;
                }
                if (c == KEY_QUIT) {
                    running = false;
                    break;
                }
            }

            if (++tick >= speed / 50) {
                tick = 0;
                if (canMove(0, 1)) {
                    y++;
                } else {
                    block2Board();
                    removeLine(score, speed);

                    // Sinh khối mới ở đỉnh bàn chơi
                    x = 5;
                    y = 1;
                    b = rand() % NUM_BLOCKS;

                    // Kiểm tra Game Over: khối mới không thể đặt vào bảng
                    if (!canMove(0, 0)) {
                        state = STATE_GAMEOVER;
                        drawGameOverScreen(score);
                        continue;
                    }
                }
            }

            block2Board();
            draw();
            drawSidePanel(state, score, speed);
            Sleep(50);
        }
        else if (state == STATE_PAUSED) {
            char c = tolower(_getch());
            if (c == KEY_PAUSE) {
                state = STATE_PLAYING;
            } else if (c == KEY_RESTART) {
                resetGame(tick, score, speed);
                state = STATE_PLAYING;
            } else if (c == KEY_QUIT) {
                running = false;
            }
        }
        else if (state == STATE_GAMEOVER) {
            char c = tolower(_getch());
            if (c == KEY_RESTART) {
                resetGame(tick, score, speed);
                state = STATE_PLAYING;
            } else if (c == KEY_QUIT) {
                running = false;
            }
        }
    }

    clearScreen();
    cout << "Cam on ban da choi Tetris 2026!" << endl;
    return 0;
}
