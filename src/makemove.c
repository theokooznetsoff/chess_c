#include "board.h"
#include <stdlib.h>

const int peiceValue[7] = {0, 100, 320, 330, 500, 900, 0};

void updateCastlingRights(Board *b, Square pos) {
  if (pos.row == 0 && pos.col == 0)
    b->castle.BQ = 0;
  if (pos.row == 0 && pos.col == 7)
    b->castle.BK = 0;
  if (pos.row == 0 && pos.col == 4) {
    b->castle.BK = 0;
    b->castle.BQ = 0;
  }
  if (pos.row == 7 && pos.col == 0)
    b->castle.WQ = 0;
  if (pos.row == 7 && pos.col == 7)
    b->castle.WK = 0;
  if (pos.row == 7 && pos.col == 4) {
    b->castle.WK = 0;
    b->castle.WQ = 0;
  }
}

void move(Board *b, int pInx) {
  Move m = b->validMoves[pInx];

  updateCastlingRights(b, m.from);
  updateCastlingRights(b, m.to);

  int8_t peice = m.peice * b->gameState;

  if (m.peice == PAWN_ID && m.from.col != m.to.col &&
      b->board[m.to.row][m.to.col] == 0) {
    b->board[m.from.row][m.to.col] = 0;
    b->material += peiceValue[1] * b->gameState;
  }

  if (m.peice == PAWN_ID && abs(m.to.row - m.from.row) == 2)
    b->enCol = m.from.col;
  else
    b->enCol = -1;

  if (abs(b->board[m.from.row][m.from.col]) == PAWN_ID && m.peice != PAWN_ID)
    b->material += (peiceValue[m.peice] - peiceValue[PAWN_ID]) * b->gameState;

  if (m.peice == KING_ID && abs(m.from.col - m.to.col) == 2) {
    int8_t rookFrom = (m.to.col == 6) ? 7 : 0;
    int8_t rookTo = (m.to.col == 6) ? 5 : 3;

    b->board[m.to.row][rookFrom] = 0;
    b->board[m.to.row][rookTo] = ROOK_ID * b->gameState;
  }

  int capturePeice =
    peiceValue[abs(
      b->board[b->validMoves[pInx].to.row][b->validMoves[pInx].to.col])] *
    b->gameState;

  if (capturePeice != 0 || abs(b->board[m.from.row][m.from.col]) == PAWN_ID)
    b->halfmove = 0;
  else
    b->halfmove++;

  b->material += capturePeice;

  b->board[b->validMoves[pInx].from.row][b->validMoves[pInx].from.col] = 0;
  b->board[b->validMoves[pInx].to.row][b->validMoves[pInx].to.col] = peice;

  b->gameState = -b->gameState;
}
