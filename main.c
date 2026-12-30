#include <stdbool.h>
#include <stdio.h>
#include <string.h>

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

const char *visual[13] = {".", "P", "R", "N", "B", "Q", "K", "p", "r", "n", "b", "q", "k"};

typedef enum Pieces piece;

void printBoard(piece board[8][8]) {

    // nested for loop to print the visual representation of each piece currently on that field
    for (int i = 0; i < 8; i++) {
        printf("%d ", 8 - i); // row numeration with numbers 8 to 1
        for (int j = 0; j < 8; j++) {
            printf(" %s ", visual[board[i][j]]);
        }
        printf("\n");
    }

    // column numeration with letters a to h
    printf("  "); // 2 whitespaces to fill the bottom left blank space of between the row and column numeration
    for (char c = 'a'; c <= 'h'; c++) {
        printf(" %c ", c);
    }

    // visual seperation
    printf("\n");
    printf("--");
    for (int i = 0; i < 8; i++) {
        printf("---");
    }
    printf("\n");
}

void initBoard(piece board[8][8]) {
    piece start[8][8] = {{Brook, Bknight, Bbishop, Bqueen, Bking, Bbishop, Bknight, Brook},
                         {Bpawn, Bpawn, Bpawn, Bpawn, Bpawn, Bpawn, Bpawn, Bpawn},
                         {empty, empty, empty, empty, empty, empty, empty, empty},
                         {empty, empty, empty, empty, empty, empty, empty, empty},
                         {empty, empty, empty, empty, empty, empty, empty, empty},
                         {empty, empty, empty, empty, empty, empty, empty, empty},
                         {Wpawn, Wpawn, Wpawn, Wpawn, Wpawn, Wpawn, Wpawn, Wpawn},
                         {Wrook, Wknight, Wbishop, Wqueen, Wking, Wbishop, Wknight, Wrook}};

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = start[i][j];
        }
    }
}

bool isOnBoard(int row_from, int column_from, int row_to, int column_to) {
    if (row_from < 0 || row_from > 7)
        return false;
    if (column_from < 0 || column_from > 7)
        return false;
    if (row_to < 0 || row_to > 7)
        return false;
    if (column_to < 0 || column_to > 7)
        return false;
    return true;
}

bool isEmpty(piece board[8][8], int row, int column) {
    return (board[row][column] == empty);
}

bool isMoveValid(piece board[8][8], int row_from, int column_from, int row_to, int column_to) {
    if (!isOnBoard(row_from, column_from, row_to, column_to))
        return false;
    if (isEmpty(board, row_from, column_from))
        return false;
    return true;
}

bool movePiece(piece board[8][8], const char *from, const char *to) {
    // conversion from chess notation into array indices: ['8' - row][column - 'a']
    int row_from = '8' - from[1];
    int column_from = from[0] - 'a';
    int row_to = '8' - to[1];
    int column_to = to[0] - 'a';

    if (!isMoveValid(board, row_from, column_from, row_to, column_to))
        return false;

    piece movingPiece = board[row_from][column_from];

    board[row_from][column_from] = empty;
    board[row_to][column_to] = movingPiece;
    return true;
}

int main(void) {
    piece board[8][8];
    initBoard(board);
    printBoard(board);

    // game loop
    for (;;) {
        printf("Please enter a move: ");
        char from[3], to[3];
        int scanReturn = scanf("%2s %2s", from, to);
        if (scanReturn != 2 || !strcmp(from, "00") || !strcmp(to, "00"))
            break;
        if (!movePiece(board, from, to)) {
            printf("Invalid move!\n");
            continue;
        }
        printBoard(board);
    }

    return 0;
}
