#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;
#define H 20
#define W 15
const int BASE_FALL_DELAY = 500;
const int MIN_FALL_DELAY = 100;
char board[H][W] = {};

int x, y, b;
char blocks[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
};
// Kiểm tra khối hiện tại có di chuyển được tới (x+dx, y+dy) không
bool canMove(int dx, int dy){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W-1 || yt < 0 || yt >= H-1 ) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
// Ghi khối hiện tại vào bàn chơi
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
// Xoá khối hiện tại khỏi bàn chơi trước khi di chuyển
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = ' ';
}
// Khởi tạo bàn chơi: viền là #, bên trong là ô trống
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
int clearFullLines(){
    int cleared = 0;
    for (int i = H - 2; i >= 1; i--){
        bool full = true;
        for (int j = 1; j < W - 1; j++){
            if (board[i][j] == ' '){
                full = false;
                break;
            }
        }
        if (full){
            for (int row = i; row > 1; row--)
                for (int col = 1; col < W - 1; col++)
                    board[row][col] = board[row - 1][col];
            for (int col = 1; col < W - 1; col++)
                board[1][col] = ' ';
            cleared++;
            i++;
        }
    }
    return cleared;
}

void draw(int score, int lines, int level, int fallDelay, const string& status){
    system("cls");

    string panel[H];
    panel[0] = "SCORE";
    panel[1] = to_string(score);
    panel[3] = "LINES";
    panel[4] = to_string(lines);
    panel[6] = "LEVEL";
    panel[7] = to_string(level);
    panel[9] = "FALL SPEED";
    panel[10] = to_string(fallDelay) + " ms / row";
    panel[12] = "STATUS";
    panel[13] = status;
    panel[15] = "CONTROLS";
    panel[16] = "A / D  Move";
    panel[17] = "X      Drop";
    panel[18] = "Q      Quit";
    panel[19] = "R      Restart";

    cout << "TETRIS - SQUARE CELL VIEW\n";
    for (int i = 0; i < H; i++){
        for (int j = 0; j < W; j++){
            char cell = board[i][j];
            if (cell == '#') cout << "##";
            else if (cell == ' ') cout << "  ";
            else cout << cell << cell;
        }
        cout << "  | " << left << setw(22) << panel[i] << right << '\n';
    }
}

int main()
{
    srand(time(0));
    x = 5; y = 0; b = rand()%7;
    initBoard();
    int score = 0;
    int lines = 0;
    int level = 1;
    bool gameOver = false;
    string status = "Playing";

    while (true){
        int fallDelay = BASE_FALL_DELAY - (level - 1) * 40;
        if (fallDelay < MIN_FALL_DELAY) fallDelay = MIN_FALL_DELAY;

        if (gameOver){
            draw(score, lines, level, fallDelay, status);
            Sleep(100);
            if (kbhit()){
                char c = getch();
                if (c == 'q') break;
                if (c == 'r' || c == 'R'){
                    initBoard();
                    x = 5; y = 0; b = rand()%7;
                    score = 0; lines = 0; level = 1;
                    status = "Playing";
                    gameOver = false;
                }
            }
            continue;
        }

        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'q') break;
            if ((c == 'r' || c == 'R')){
                initBoard();
                x = 5; y = 0; b = rand()%7;
                score = 0; lines = 0; level = 1;
                status = "Playing";
            }
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            int cleared = clearFullLines();
            if (cleared > 0){
                const int points[] = {0, 100, 300, 500, 800};
                int pointsIndex = cleared > 4 ? 4 : cleared;
                score += points[pointsIndex] * level;
                lines += cleared;
                level = 1 + lines / 10;
                status = "Cleared " + to_string(cleared) + " line(s)";
            } else {
                status = "Piece locked";
            }
            x = 5; y = 0; b = rand()%7;
            if (!canMove(0,0)){
                gameOver = true;
                status = "Game over - R restart";
                draw(score, lines, level, fallDelay, status);
                continue;
            }
        }
        block2Board();
        draw(score, lines, level, fallDelay, status);
        Sleep(fallDelay);
    }
    return 0;
}
