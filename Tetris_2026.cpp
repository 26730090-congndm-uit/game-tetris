#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include "tetris.h"
#include "board.h"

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

int main()
{
    srand(time(0));
    x = 5; y = 0; b = rand()%NUM_BLOCKS;
    initBoard();
    int tick = 0;
    while (1){
        boardDelBlock();
        if (kbhit()){
            char c = tolower(getch());
            if (c == KEY_ROTATE) rotateBlock();
            if (c == KEY_LEFT  && canMove(-1,0)) x--;
            if (c == KEY_RIGHT && canMove( 1,0)) x++;
            if (c == KEY_DOWN  && canMove( 0,1)) y++;
            if (c == KEY_PAUSE) {
                while (getch() != KEY_PAUSE) {}
            }
            if (c == KEY_QUIT) break;
        }
        if (++tick >= FALL_SPEED / 50){
            tick = 0;
            if (canMove(0,1)) y++;
            else{
                block2Board();
                removeLine();
                x = 5; y = 0; b = rand()%NUM_BLOCKS;
            }
        }
        block2Board();
        draw();
        _sleep(50);
    }
    return 0;
}
