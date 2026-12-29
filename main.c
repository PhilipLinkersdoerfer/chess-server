#include <stdio.h>

// 6 white 6 black 1 empty = 13 types of pieces a field can hold
enum Pieces {
    empty,
    Wpawn,
    Wrook,
    Wknight,
    Wbishop,
    Wqueen,
    Wking,
    Bpawn,
    Brook,
    Bknight,
    Bbishop,
    Bqueen,
    Bking
};

typedef enum Pieces piece;

int main(void) {
    piece board[8][8] = {
        {Brook, Bknight, Bbishop, Bqueen, Bking, Bbishop, Bknight, Brook},
        {empty, empty, empty, empty, empty, empty, empty, empty},
        {empty, empty, empty, empty, empty, empty, empty, empty},
        {empty, empty, empty, empty, empty, empty, empty, empty},
        {empty, empty, empty, empty, empty, empty, empty, empty},
        {empty, empty, empty, empty, empty, empty, empty, empty},
        {empty, empty, empty, empty, empty, empty, empty, empty},
        {Wrook, Wknight, Wbishop, Wqueen, Wking, Wbishop, Wknight, Wrook}};

    return 0;
}
