#ifndef UI_H
#define UI_H

#include "tetris.h"

// Cố định kích thước cửa sổ & bộ đệm console để tránh vỡ khung
void setupConsole(int cols = 80, int rows = 30);

// Ẩn con trỏ nhấp nháy trên console Windows
void hideCursor();

// Di chuyển con trỏ in tới tọa độ (col, row)
void gotoXY(int col, int row);

// Xóa sạch màn hình (chỉ gọi khi chuyển màn hình lớn để tránh giật)
void clearScreen();

// Màn hình chào lúc mới mở game (Start)
void drawStartScreen();

// Bảng thông số & hướng dẫn phím nằm bên phải bàn chơi
void drawSidePanel(GameState state, int score, int speed, Blocks* nextBlock);

// Hiệu ứng dừng màn hình và thông báo thua ngay trên bàn chơi trước khi chuyển sang Game Over
void playGameOverEffect();

// Màn hình kết thúc (Game Over)
void drawGameOverScreen(int score = 0);

#endif // UI_H
