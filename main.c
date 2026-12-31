#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

// user feedback options after an move input
enum MoveResults {
    moveOk,
    notOnBoard,
    fromIsEmpty,
    wrongTurn,
    capturingOwnPiece,
    violatesPieceRules,
    leavingKingInCheck
};

typedef enum MoveResults moveResult;

void printMoveError(moveResult error, const char *from, const char *to) {
    printf("The move %s %s is illegal! ", from, to);
    switch (error) {
    case notOnBoard:
        printf("It contains a space that is not on the board!");
        break;
    case fromIsEmpty:
        printf("The square %s is empty!", from);
        break;
    case wrongTurn:
        printf("The moved piece's color does not match the turn!");
        break;
    case capturingOwnPiece:
        printf("It is capturing an allied piece on %s!", to);
        break;
    case violatesPieceRules:
        printf("It is violating the pieces moving rules!");
        break;
    case leavingKingInCheck:
        printf("It is leaving the king in a check!");
        break;
    default:
        break;
    }
    printf("\n");
}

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

bool readLine(char *line, int size) {
    if (fgets(line, size, stdin) == NULL)
        return false;
    if (!isatty(STDIN_FILENO))
        printf("%s", line);
    return true;
}

void initBoard(piece board[8][8]) {
    // initialize standard chess starting position
    piece startPosition[8][8] = {{Brook, Bknight, Bbishop, Bqueen, Bking, Bbishop, Bknight, Brook},
                                 {Bpawn, Bpawn, Bpawn, Bpawn, Bpawn, Bpawn, Bpawn, Bpawn},
                                 {empty, empty, empty, empty, empty, empty, empty, empty},
                                 {empty, empty, empty, empty, empty, empty, empty, empty},
                                 {empty, empty, empty, empty, empty, empty, empty, empty},
                                 {empty, empty, empty, empty, empty, empty, empty, empty},
                                 {Wpawn, Wpawn, Wpawn, Wpawn, Wpawn, Wpawn, Wpawn, Wpawn},
                                 {Wrook, Wknight, Wbishop, Wqueen, Wking, Wbishop, Wknight, Wrook}};

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = startPosition[i][j];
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

// check wether the referenced piece belongs to white
bool isWhite(piece p) {
    return (Wpawn <= p && p <= Wking);
}

bool isWhitesTurn(int moveCounter) {
    return (moveCounter % 2 == 0);
}

bool isCorrectTurn(piece board[8][8], int row_from, int column_from, int moveCounter) {
    bool whitesTurn = isWhitesTurn(moveCounter);
    return (whitesTurn == isWhite(board[row_from][column_from]));
}

bool isCapturingOwnPiece(piece board[8][8], int row_from, int column_from, int row_to, int column_to) {
    return (isWhite(board[row_from][column_from]) == isWhite(board[row_to][column_to]) && !isEmpty(board, row_to, column_to));
}

bool isRookMoveValid(int row_from, int column_from, int row_to, int column_to) {
    return (row_from == row_to ||
            column_from == column_to);
}

bool isBishopMoveValid(int row_from, int column_from, int row_to, int column_to) {
    int row_movement = abs(row_from - row_to);
    int column_movement = abs(column_from - column_to);
    return (row_movement == column_movement);
}

bool isQueenMoveValid(int row_from, int column_from, int row_to, int column_to) {
    return (isRookMoveValid(row_from, column_from, row_to, column_to) ||
            isBishopMoveValid(row_from, column_from, row_to, column_to));
}

bool isKnightMoveValid(int row_from, int column_from, int row_to, int column_to) {
    int row_movement = abs(row_from - row_to);
    int column_movement = abs(column_from - column_to);
    return ((row_movement == 2 && column_movement == 1) ||
            (row_movement == 1 && column_movement == 2));
}

bool isKingMoveValid(int row_from, int column_from, int row_to, int column_to) {
    int row_movement = abs(row_from - row_to);
    int column_movement = abs(column_from - column_to);
    return (row_movement <= 1 && column_movement <= 1);
}

int getDirection(int from, int to) {
    if (to - from > 0)
        return 1;
    if (to - from < 0)
        return -1;
    else
        return 0;
}

bool isPathClear(piece board[8][8], int row_from, int column_from, int row_to, int column_to) {
    int rowDirection = getDirection(row_from, row_to);
    int columnDirection = getDirection(column_from, column_to);

    int check_row = row_from + rowDirection;
    int check_column = column_from + columnDirection;

    while (check_row != row_to || check_column != column_to) {
        if (board[check_row][check_column] != empty)
            return false;
        check_row += rowDirection;
        check_column += columnDirection;
    }
    return true;
}

bool isPawnMoveValid(piece board[8][8], int row_from, int column_from, int row_to, int column_to) {
    bool isPawnWhite = isWhite(board[row_from][column_from]);
    int expectedDirection = isPawnWhite ? -1 : 1;
    int startingLine = isPawnWhite ? 6 : 1;

    int signed_row_movement = row_to - row_from;
    int column_movement = abs(column_from - column_to);

    // Case 1: pawn is moving one step in the correct direction and there is no piece in the way
    if (signed_row_movement == expectedDirection && column_movement == 0 && board[row_to][column_to] == empty)
        return true;

    // Case 2: the pawn is on the starting line and moves two steps in the right direction and there is no piece in the way
    if (row_from == startingLine && signed_row_movement == 2 * expectedDirection && column_movement == 0 && board[row_from + expectedDirection][column_from] == empty && board[row_to][column_to] == empty)
        return true;

    // Case 3: the pawn is moving one step in the right row direction and one step in the column direction and is capturing an enemy piece
    if (signed_row_movement == expectedDirection && column_movement == 1 && !isEmpty(board, row_to, column_to))
        return true;

    return false;
}

bool isPieceMoveValid(piece board[8][8], int row_from, int column_from, int row_to, int column_to) {
    piece p = board[row_from][column_from];
    switch (p) {
    case Wrook:
    case Brook:
        return (isRookMoveValid(row_from, column_from, row_to, column_to) && isPathClear(board, row_from, column_from, row_to, column_to));
    case Wbishop:
    case Bbishop:
        return (isBishopMoveValid(row_from, column_from, row_to, column_to) && isPathClear(board, row_from, column_from, row_to, column_to));
    case Wqueen:
    case Bqueen:
        return (isQueenMoveValid(row_from, column_from, row_to, column_to) && isPathClear(board, row_from, column_from, row_to, column_to));
    case Wknight:
    case Bknight:
        return isKnightMoveValid(row_from, column_from, row_to, column_to);
    case Wking:
    case Bking:
        return isKingMoveValid(row_from, column_from, row_to, column_to);
    case Wpawn:
    case Bpawn:
        return isPawnMoveValid(board, row_from, column_from, row_to, column_to);
    default:
        return false;
    }
}

void findKing(piece board[8][8], bool white, int *row, int *column) {
    piece relevantKing = white ? Wking : Bking;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == relevantKing) {
                *row = i;
                *column = j;
                return;
            }
        }
    }
}

bool isInCheck(piece board[8][8], bool white) {
    int king_row;
    int king_column;
    findKing(board, white, &king_row, &king_column);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == empty)
                continue;
            if (white == isWhite(board[i][j]))
                continue;
            if (isPieceMoveValid(board, i, j, king_row, king_column))
                return true;
        }
    }
    return false;
}

bool leavesKingInCheck(piece board[8][8], int row_from, int column_from, int row_to, int column_to) {
    piece from_piece = board[row_from][column_from];
    piece to_piece = board[row_to][column_to];
    board[row_from][column_from] = empty;
    board[row_to][column_to] = from_piece;

    bool white = isWhite(from_piece);
    bool result = isInCheck(board, white);

    board[row_from][column_from] = from_piece;
    board[row_to][column_to] = to_piece;

    return result;
}

bool isMoveValid(piece board[8][8], int row_from, int column_from, int row_to, int column_to, int moveCounter) {
    // check if the used indices are out of bounds
    if (!isOnBoard(row_from, column_from, row_to, column_to))
        return false;
    // check if the content of "from" is currently empty
    if (isEmpty(board, row_from, column_from))
        return false;
    // check if it is the turn of the color that made a move
    if (!isCorrectTurn(board, row_from, column_from, moveCounter))
        return false;
    // check if the moving piece is capturing a piece of the same color
    if (isCapturingOwnPiece(board, row_from, column_from, row_to, column_to))
        return false;
    // check wether the moving piece is following the chess rules for that piece
    if (!isPieceMoveValid(board, row_from, column_from, row_to, column_to))
        return false;
    // check wether this moves leaves the king in a check
    if (leavesKingInCheck(board, row_from, column_from, row_to, column_to))
        return false;
    return true;
}

moveResult checkMove(piece board[8][8], int row_from, int column_from, int row_to, int column_to, int moveCounter) {
    // check if the used indices are out of bounds
    if (!isOnBoard(row_from, column_from, row_to, column_to))
        return notOnBoard;
    // check if the content of "from" is currently empty
    if (isEmpty(board, row_from, column_from))
        return fromIsEmpty;
    // check if it is the turn of the color that made a move
    if (!isCorrectTurn(board, row_from, column_from, moveCounter))
        return wrongTurn;
    // check if the moving piece is capturing a piece of the same color
    if (isCapturingOwnPiece(board, row_from, column_from, row_to, column_to))
        return capturingOwnPiece;
    // check wether the moving piece is following the chess rules for that piece
    if (!isPieceMoveValid(board, row_from, column_from, row_to, column_to))
        return violatesPieceRules;
    // check wether this moves leaves the king in a check
    if (leavesKingInCheck(board, row_from, column_from, row_to, column_to))
        return leavingKingInCheck;
    return moveOk;
}

bool isPromotion(piece p, int row_to) {
    return ((p == Bpawn || p == Wpawn) && (row_to == 7 || row_to == 0));
}

piece askPromotion(bool whitesTurn) {
    printf("Promote to (Q, R, B, N): ");

    char choice, line[100], extra;
    if (!readLine(line, sizeof(line))) {
        return whitesTurn ? Wqueen : Bqueen;
    }

    if (sscanf(line, " %c %c", &choice, &extra) != 1) {
        printf("Invalid promotion input!\n");
        return askPromotion(whitesTurn);
    }

    switch (toupper(choice)) {
    case 'R':
        return whitesTurn ? Wrook : Brook;
    case 'B':
        return whitesTurn ? Wbishop : Bbishop;
    case 'N':
        return whitesTurn ? Wknight : Bknight;
    case 'Q':
        return whitesTurn ? Wqueen : Bqueen;
    default:
        printf("Invalid promotion argument!\n");
        return askPromotion(whitesTurn);
    }
}

moveResult movePiece(piece board[8][8], const char *from, const char *to, int *moveCounter) {
    // conversion from chess notation into array indices: ['8' - row][column - 'a']
    int row_from = '8' - from[1];
    int column_from = from[0] - 'a';
    int row_to = '8' - to[1];
    int column_to = to[0] - 'a';

    // check if there is an issue with the move
    moveResult result = checkMove(board, row_from, column_from, row_to, column_to, *moveCounter);
    if (result != moveOk) {
        return result;
    }

    piece movingPiece = board[row_from][column_from];
    if (isPromotion(movingPiece, row_to))
        movingPiece = askPromotion(isWhitesTurn(*moveCounter));

    // move the piece of square "from" to square "to" and empty the content of square "from"
    board[row_from][column_from] = empty;
    board[row_to][column_to] = movingPiece;
    (*moveCounter)++;
    return result;
}

bool hasLegalMove(piece board[8][8], int moveCounter) {
    for (int row_from = 0; row_from < 8; row_from++) {
        for (int column_from = 0; column_from < 8; column_from++) {
            for (int row_to = 0; row_to < 8; row_to++) {
                for (int column_to = 0; column_to < 8; column_to++) {
                    if (isMoveValid(board, row_from, column_from, row_to, column_to, moveCounter))
                        return true;
                }
            }
        }
    }
    return false;
}

// plays one turn, returns false when the game should end
bool playTurn(piece board[8][8], int *moveCounter) {
    printf("(%d) ", (*moveCounter / 2) + 1);
    bool whitesTurn = isWhitesTurn(*moveCounter);
    if (whitesTurn)
        printf("White, ");
    else
        printf("Black, ");
    printf("enter a move: ");

    char line[100], from[3], to[3], extra;
    if (!readLine(line, sizeof(line)))
        return false;
    int scanReturn = sscanf(line, "%2s %2s %c", from, to, &extra);
    if (scanReturn != 2) {
        printf("Invalid move input format!\n");
        return true;
    }
    if (!strcmp(from, "00") || !strcmp(to, "00"))
        return false;
    moveResult result = movePiece(board, from, to, moveCounter);
    if (result != moveOk) {
        printMoveError(result, from, to);
        return true;
    }
    printBoard(board);
    if (isInCheck(board, !whitesTurn)) {
        if (hasLegalMove(board, *moveCounter)) {
            printf("Check! ");
        } else {
            printf("Checkmate! %s won!\n", whitesTurn ? "White" : "Black");
            return false;
        }
    } else {
        if (hasLegalMove(board, *moveCounter)) {
            ;
        } else {
            printf("Stalemate!\n");
            return false;
        }
    }
    return true;
}

int main(void) {
    // initialization of array that represents the board
    piece board[8][8];
    // initialize the board in the standard chess starting postion
    initBoard(board);
    printBoard(board);

    int moveCounter = 0;
    while (playTurn(board, &moveCounter))
        ;

    return 0;
}
