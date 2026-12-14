#ifndef BOARD_H
#define BOARD_H

#include "tetris.h"

// Khởi tạo bàn chơi: viền là #, bên trong là ô trống
void initBoard();

// Vẽ lại toàn bộ bàn chơi (ghi đè từ góc trên-trái, không xoá màn hình)
void draw();

// Kiểm tra khối hiện tại có di chuyển được tới (x+dx, y+dy) không
bool canMove(int dx, int dy);

// Xoay khối hiện tại 90 độ nếu không va chạm
void rotateBlock();

// Ghi khối hiện tại vào bàn chơi
void block2Board();

// Xoá khối hiện tại khỏi bàn chơi trước khi di chuyển
void boardDelBlock();

#endif // BOARD_H
