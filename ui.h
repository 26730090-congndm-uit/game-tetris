#ifndef UI_H
#define UI_H

#include "tetris.h"

// Ẩn con trỏ nhấp nháy trên console Windows
void hideCursor();

// Di chuyển con trỏ in tới tọa độ (col, row)
void gotoXY(int col, int row);

// Xóa sạch màn hình (chỉ gọi khi chuyển màn hình lớn để tránh giật)
void clearScreen();

// Màn hình chào lúc mới mở game (Start)
void drawStartScreen();

// Bảng thông số & hướng dẫn phím nằm bên phải bàn chơi
void drawSidePanel(GameState state, int score = 0, int level = 1, int lines = 0);

// Màn hình kết thúc (Game Over)
void drawGameOverScreen(int score = 0, int level = 1, int lines = 0);

#endif // UI_H
