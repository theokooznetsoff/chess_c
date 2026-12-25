#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define BOARD_SIZE 8
#define MAX_VALID_MOVES 256
#define HALF_MOVE_LIMIT 50
#define HISTORY_SIZE 128

enum { EMPTY, PAWN_ID, KNIGHT_ID, BISHOP_ID, ROOK_ID, QUEEN_ID, KING_ID };

static const int peiceValue[7] = {0, 100, 320, 330, 500, 900, 0};

typedef struct Square {
  int8_t row;
  int8_t col;
} Square;

typedef struct Move {
  Square from;
  Square to;
  int8_t peice;
} Move;

typedef struct castlingInfo {
  // later will pack into a uint8_t
  bool WK;
  bool WQ;
  bool BK;
  bool BQ;
} castlingInfo;

typedef struct Board {
  int8_t board[BOARD_SIZE][BOARD_SIZE];
  Move validMoves[MAX_VALID_MOVES];
  int numValid;
  uint64_t historyHash[HISTORY_SIZE];
  int historyCount;
  castlingInfo castle;
  int8_t enCol;
  int8_t gameState;  // 1: White turn -1: Black turn 2: White won -2: Black won
  int material;
  uint8_t halfmove;
} Board;

Board *CreateBoard(void);
bool inBounds(int8_t r, int8_t c);
Square findKing(Board *b);
int8_t getPeiceValue(Board *b, Square pos);

#endif
