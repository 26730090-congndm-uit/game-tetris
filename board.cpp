#include <iostream>
#include <string>
#include "tetris.h"
#include "board.h"
#include "ui.h"

using namespace std;

char board[H][W] = {};
int x, y;
Blocks* currentBlock = nullptr;
Blocks* nextBlock = nullptr;

bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->shape[i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt >= H-1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

void rotateBlock(){
    char tmp[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            tmp[i][j] = currentBlock->shape[i][j];

    currentBlock->rotate(); // đa hình: BlockO sẽ không đổi gì, các khối khác xoay bình thường

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->shape[i][j] != ' ') {
                int xt = x + j;
                int yt = y + i;
                if (xt < 1 || xt >= W-1 || yt < 1 || yt >= H-1 || board[yt][xt] != ' ') {
                    // xoay không hợp lệ: khôi phục hình cũ rồi thoát
                    for (int ii = 0; ii < 4; ii++)
                        for (int jj = 0; jj < 4; jj++)
                            currentBlock->shape[ii][jj] = tmp[ii][jj];
                    return;
                }
            }
}

void block2Board(){
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->shape[i][j] != ' ')
                board[y+i][x+j] = currentBlock->shape[i][j];
}

void boardDelBlock(){
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->shape[i][j] != ' ')
                board[y+i][x+j] = ' ';
}

void initBoard(){
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H-1 || j == 0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw(){
    std::string out;
    for (int i = 0; i < H; i++){
        for (int j = 0; j < W; j++){
            if (board[i][j] == '#') out += "##";
            else if (board[i][j] == ' ') out += "  ";
            else out += "[]";
        }
        out += '\n';
    }
    gotoXY(0, 0);
    cout << out;
}
