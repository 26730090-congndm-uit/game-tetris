#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include "tetris.h"
#include "board.h"
#include "ui.h"

using namespace std;
char board[H][W] = {};

int x, y, b;
char blocks[7][4][4] = {
    // I
    {{' ',' ',' ',' '},
     {'I','I','I','I'},
     {' ',' ',' ',' '},
     {' ',' ',' ',' '}},
    // O
    {{' ',' ',' ',' '},
     {' ','O','O',' '},
     {' ','O','O',' '},
     {' ',' ',' ',' '}},
    // T
    {{' ',' ',' ',' '},
     {' ','T',' ',' '},
     {'T','T','T',' '},
     {' ',' ',' ',' '}},
    // S
    {{' ',' ',' ',' '},
     {' ','S','S',' '},
     {'S','S',' ',' '},
     {' ',' ',' ',' '}},
    // Z
    {{' ',' ',' ',' '},
     {'Z','Z',' ',' '},
     {' ','Z','Z',' '},
     {' ',' ',' ',' '}},
    // J
    {{' ',' ',' ',' '},
     {'J',' ',' ',' '},
     {'J','J','J',' '},
     {' ',' ',' ',' '}},
    // L
    {{' ',' ',' ',' '},
     {' ',' ','L',' '},
     {'L','L','L',' '},
     {' ',' ',' ',' '}}
};

bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

void rotateBlock(){
    char tmp[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            tmp[j][3 - i] = blocks[b][i][j];

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (tmp[i][j] != ' ') {
                int xt = x + j;
                int yt = y + i;
                if (xt < 1 || xt >= W-1 || yt < 1 || yt >= H-1) return;
                if (board[yt][xt] != ' ') return;
            }

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            blocks[b][i][j] = tmp[i][j];
}

// Hàm tiện ích khởi tạo / chơi lại ván mới:
void resetGame(int& tick, int& score, int& level, int& lines) {
    initBoard();
    x = 5;
    y = 1;
    b = rand() % NUM_BLOCKS;
    tick = 0;
    score = 0;
    level = 1;
    lines = 0;
    clearScreen();
}

int main() {
    srand(time(0));
    hideCursor();

    GameState state = STATE_START;
    int tick = 0;
    int score = 0, level = 1, lines = 0;
    bool running = true;

    drawStartScreen();

    while (running) {
        if (state == STATE_START) {
            char c = tolower(getch());
            if (c == KEY_QUIT) {
                running = false;
            } else {
                resetGame(tick, score, level, lines);
                state = STATE_PLAYING;
            }
        }
        else if (state == STATE_PLAYING) {
            boardDelBlock();

            if (kbhit()) {
                char c = tolower(getch());
                if (c == KEY_ROTATE) rotateBlock();
                if (c == KEY_LEFT  && canMove(-1, 0)) x--;
                if (c == KEY_RIGHT && canMove( 1, 0)) x++;
                if (c == KEY_DOWN  && canMove( 0, 1)) {
                    y++;
                    score += 1;
                }
                if (c == KEY_PAUSE) {
                    block2Board();
                    state = STATE_PAUSED;
                    draw();
                    drawSidePanel(state, score, level, lines);
                    continue;
                }
                if (c == KEY_RESTART) {
                    resetGame(tick, score, level, lines);
                    continue;
                }
                if (c == KEY_QUIT) {
                    running = false;
                    break;
                }
            }

            int currentSpeed = (FALL_SPEED - (level - 1) * 40 > 100) ? (FALL_SPEED - (level - 1) * 40) : 100;
            if (++tick >= currentSpeed / 50) {
                tick = 0;
                if (canMove(0, 1)) {
                    y++;
                } else {
                    block2Board();
                    removeLine(score, level, lines);

                    // Sinh khối mới ở đỉnh bàn chơi
                    x = 5;
                    y = 1;
                    b = rand() % NUM_BLOCKS;

                    // Kiểm tra Game Over: khối mới không thể đặt vào bảng
                    if (!canMove(0, 0)) {
                        state = STATE_GAMEOVER;
                        drawGameOverScreen(score, level, lines);
                        continue;
                    }
                }
            }

            block2Board();
            draw();
            drawSidePanel(state, score, level, lines);
            _sleep(50);
        }
        else if (state == STATE_PAUSED) {
            char c = tolower(getch());
            if (c == KEY_PAUSE) {
                state = STATE_PLAYING;
            } else if (c == KEY_RESTART) {
                resetGame(tick, score, level, lines);
                state = STATE_PLAYING;
            } else if (c == KEY_QUIT) {
                running = false;
            }
        }
        else if (state == STATE_GAMEOVER) {
            char c = tolower(getch());
            if (c == KEY_RESTART) {
                resetGame(tick, score, level, lines);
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
