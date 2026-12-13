#ifndef BOARD_H
#define BOARD_H

#include "tetris.h"

void initBoard();
void draw();
void block2Board();
void boardDelBlock();
void removeLine(int& score, int& level, int& lines);

#endif // BOARD_H
