#ifndef TETRIS_H
#define TETRIS_H

// Kích thước bàn chơi
const int H = 20;
const int W = 15;

// Mã phím điều khiển (W xoay - A trái - S xuống - D phải , Space tạm dừng / tiếp tục, C thoát)
const char KEY_ROTATE = 'w';
const char KEY_LEFT   = 'a';
const char KEY_DOWN   = 's';
const char KEY_RIGHT  = 'd';
const char KEY_PAUSE  = ' ';
const char KEY_QUIT   = 'c';
const char KEY_RESTART = 'r';  // choi lai

// Tốc độ rơi (ms)
const int FALL_SPEED  = 500;
const int CLEAR_DELAY = 200;

// Số lượng khối mẫu
const int NUM_BLOCKS  = 7;

// Các trạng thái chính của game
enum GameState {
    STATE_START,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAMEOVER
};

// Cấu trúc 1 khối đang rơi
struct Piece {
    int x;
    int y;
    char shape[4][4];
};

// Khai báo extern cho bàn chơi và mảng 7 khối mẫu
extern char board[H][W];
extern char blocks[NUM_BLOCKS][4][4];
extern int x, y, b;

#endif // TETRIS_H
