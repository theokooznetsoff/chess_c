#include "board.h"
#include <stdlib.h>
#include <string.h>

Board *CreateBoard() {
  Board *b = malloc(sizeof(Board));

  b->numValid = 1;
  b->enCol = -1;
  b->material = 0;
  b->halfmove = 0;
  b->historyCount = 0;

  // clang-format off
  int8_t source[8][8] = {
    {-4, -2, -3, -5, -6, -3, -2, -4}, 
    {-1, -1, -1, -1, -1, -1, -1, -1},
    {0, 0, 0, 0, 0, 0, 0, 0},         
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},         
    {0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1},         
    {4, 2, 3, 5, 6, 3, 2, 4}};
  // clang-format on
  memcpy(b->board, source, sizeof(b->board));

  b->gameState = 1;

  b->castle.BK = 1;
  b->castle.WK = 1;
  b->castle.BQ = 1;
  b->castle.WQ = 1;

  return b;
}

bool inBounds(int8_t r, int8_t c) {
  if (r > 7 || r < 0 || c > 7 || c < 0)
    return false;
  return true;
}

Square findKing(Board *b) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (b->board[i][j] == KING_ID * b->gameState)
        return (Square){i, j};
    }
  }
  return (Square){-1, -1};
}

int8_t getPeiceValue(Board *b, Square pos) {
  return peiceValue[abs(b->board[pos.row][pos.col])];
}
