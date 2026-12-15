#include "blocks.h"

void Blocks::rotate() {
    char tmp[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            tmp[j][3 - i] = shape[i][j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            shape[i][j] = tmp[i][j];
}

static void setShape(char dst[4][4], const char src[4][4]) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            dst[i][j] = src[i][j];
}

BlockI::BlockI() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {'I','I','I','I'},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}

BlockO::BlockO() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {' ','O','O',' '},
        {' ','O','O',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}
void BlockO::rotate() { /* khoi O luon vuong, khong doi hinh khi xoay */ }

BlockT::BlockT() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {' ','T',' ',' '},
        {'T','T','T',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}

BlockS::BlockS() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {' ','S','S',' '},
        {'S','S',' ',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}

BlockZ::BlockZ() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {'Z','Z',' ',' '},
        {' ','Z','Z',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}

BlockJ::BlockJ() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {'J',' ',' ',' '},
        {'J','J','J',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}

BlockL::BlockL() {
    char s[4][4] = {
        {' ',' ',' ',' '},
        {' ',' ','L',' '},
        {'L','L','L',' '},
        {' ',' ',' ',' '}};
    setShape(shape, s);
}

Blocks* createBlock(int type) {
    switch (type) {
        case 0: return new BlockI();
        case 1: return new BlockO();
        case 2: return new BlockT();
        case 3: return new BlockS();
        case 4: return new BlockZ();
        case 5: return new BlockJ();
        case 6: return new BlockL();
    }
    return new BlockI(); // phong truong hop type sai, khong de tra ve NULL
}
