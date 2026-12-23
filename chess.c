#include "chess_ui.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VALID_MOVES 256
#define BOARD_SIZE 8

enum { EMPTY, PAWN_ID, KNIGHT_ID, BISHOP_ID, ROOK_ID, QUEEN_ID, KING_ID };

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
  int numValid;
  Move validMoves[MAX_VALID_MOVES];
  castlingInfo castle;
  int8_t enCol;
  int8_t gameState;  // 1: White turn -1: Black turn 2: White won -2: Black won
} Board;

void displayBoard(Board *b) {
  for (int i = 0; i < BOARD_SIZE + 1; i++) {
    for (int j = -1; j < BOARD_SIZE; j++) {
      if (i == -1 || i == BOARD_SIZE) {
        if (j >= 0 && j < BOARD_SIZE)
          printf("%c ", j + 97);
        else
          printf("  ");
        continue;
      } else if (j == -1 || j == BOARD_SIZE) {
        if (i >= 0 && i < BOARD_SIZE)
          printf("%d ", BOARD_SIZE - i);
        else
          printf("  ");
        continue;
      }

      if ((i + j) % 2 == 0)
        printf(LIGHT_SQ);
      else
        printf(DARK_SQ);
      if (b->board[i][j] < 0)
        printf(BLACK_PIECE);
      else
        printf(WHITE_PIECE);
      int pInx = abs(b->board[i][j]);
      if (pInx == KING_ID)
        printf(KING " ");
      else if (pInx == QUEEN_ID)
        printf(QUEEN " ");
      else if (pInx == ROOK_ID)
        printf(ROOK " ");
      else if (pInx == BISHOP_ID)
        printf(BISHOP " ");
      else if (pInx == KNIGHT_ID)
        printf(KNIGHT " ");
      else if (pInx == PAWN_ID)
        printf(PAWN " ");
      else
        printf("  ");
      printf(RESET);
    }
    printf("\n");
  }
  if (b->numValid == 0)
    printf("\nStalemate or Checkmate\n\n");
  else if (b->gameState == 1)
    printf("\nWhite to move\n\n");
  else
    printf("\nBlack to move\n\n");
}

Board *CreateBoard() {
  Board *b = malloc(sizeof(Board));

  b->numValid = 1;
  b->enCol = -1;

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
  }

  if (m.peice == PAWN_ID && abs(m.to.row - m.from.row) == 2)
    b->enCol = m.from.col;
  else
    b->enCol = -1;

  if (m.peice == KING_ID && abs(m.from.col - m.to.col) == 2) {
    int8_t rookFrom = (m.to.col == 6) ? 7 : 0;
    int8_t rookTo = (m.to.col == 6) ? 5 : 3;

    b->board[m.to.row][rookFrom] = 0;
    b->board[m.to.row][rookTo] = ROOK_ID * b->gameState;
  }

  b->board[b->validMoves[pInx].from.row][b->validMoves[pInx].from.col] = 0;
  b->board[b->validMoves[pInx].to.row][b->validMoves[pInx].to.col] = peice;

  // check for checkmate and stalemate
  b->gameState = -b->gameState;
}

int8_t isSquareValid(Board *b, Square pos) {
  if (pos.row > 7 || pos.col > 7 || pos.row < 0 || pos.col < 0)
    return 0;
  int8_t square_val = b->board[pos.row][pos.col] * (b->gameState) * (-1);
  if (square_val == 0)  // empty square
    return 1;
  else if (square_val > 0)  // enemy peice
    return 2;
  return 0;
}

bool inBounds(int8_t r, int8_t c) {
  if (r > 7 || r < 0 || c > 7 || c < 0)
    return false;
  return true;
}

bool isKingSafe(Board *b, Square kingPos) {
  int8_t dir = b->gameState;
  int8_t enemy = b->gameState * (-1);

  if ((inBounds(kingPos.row - dir, kingPos.col + 1) &&
       b->board[kingPos.row - dir][kingPos.col + 1] == PAWN_ID * enemy) ||
      (inBounds(kingPos.row - dir, kingPos.col - 1) &&
       b->board[kingPos.row - dir][kingPos.col - 1] == PAWN_ID * enemy))
    return false;

  int8_t bnr[] = {-1, 1, 1, -1};
  int8_t bnc[] = {-1, -1, 1, 1};

  int8_t rnr[] = {-1, 0, 1, 0};
  int8_t rnc[] = {0, 1, 0, -1};

  int8_t knr[] = {2, 2, -2, -2, 1, 1, -1, -1};
  int8_t knc[] = {1, -1, 1, -1, 2, -2, 2, -2};

  for (int8_t i = 0; i < 8; i++) {
    if (inBounds(kingPos.row + knr[i], kingPos.col + knc[i]) == false)
      continue;
    if (b->board[kingPos.row + knr[i]][kingPos.col + knc[i]] ==
        KNIGHT_ID * enemy) {
      return false;
    }
  }

  for (int8_t i = 0; i < 4; i++) {
    for (int8_t j = 1; 1; j++) {
      if (inBounds(kingPos.row + bnr[i] * j, kingPos.col + bnc[i] * j) == false)
        break;
      int8_t value =
        b->board[kingPos.row + bnr[i] * j][kingPos.col + bnc[i] * j];
      if (value == BISHOP_ID * enemy || value == QUEEN_ID * enemy)
        return false;
      if (value == KING_ID * enemy && j == 1)
        return false;
      if (value != 0)
        break;
    }
  }

  for (int8_t i = 0; i < 4; i++) {
    for (int8_t j = 1; 1; j++) {
      if (inBounds(kingPos.row + rnr[i] * j, kingPos.col + rnc[i] * j) == false)
        break;
      int8_t value =
        b->board[kingPos.row + rnr[i] * j][kingPos.col + rnc[i] * j];
      if (value == ROOK_ID * enemy || value == QUEEN_ID * enemy)
        return false;
      if (value == KING_ID * enemy && j == 1)
        return false;
      if (value != 0)
        break;
    }
  }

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

void addValidMove(Board *b, Square from, Square to, int8_t peice) {
  b->validMoves[b->numValid] = (Move){from, to, peice};

  int8_t saveBoard[BOARD_SIZE][BOARD_SIZE];
  memcpy(saveBoard, b->board, sizeof(saveBoard));
  int8_t saveEnCol = b->enCol;
  castlingInfo saveCastle = b->castle;

  move(b, b->numValid);
  b->gameState = -b->gameState;

  bool safe = isKingSafe(b, findKing(b));

  memcpy(b->board, saveBoard, sizeof(saveBoard));
  b->enCol = saveEnCol;
  b->castle = saveCastle;

  if (safe) {
    b->validMoves[b->numValid].from = from;
    b->validMoves[b->numValid].to = to;
    b->validMoves[b->numValid].peice = peice;
    b->numValid++;
  }
}

void validKingMoves(Board *b, Square pos) {
  int8_t dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  int8_t dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

  for (int8_t i = 0; i < 8; i++) {
    int8_t nr = pos.row + dr[i];
    int8_t nc = pos.col + dc[i];

    if (isSquareValid(b, (Square){nr, nc})) {
      addValidMove(b, pos, (Square){nr, nc}, KING_ID);
    }
  }

  bool canK = b->gameState == 1 ? b->castle.WK : b->castle.BK;
  bool canQ = b->gameState == 1 ? b->castle.WQ : b->castle.BQ;

  if (canK && !b->board[pos.row][5] && !b->board[pos.row][6] &&
      isKingSafe(b, (Square){pos.row, pos.col}) &&
      isKingSafe(b, (Square){pos.row, 5}))
    addValidMove(b, pos, (Square){pos.row, 6}, KING_ID);
  if (canQ && !b->board[pos.row][1] && !b->board[pos.row][2] &&
      !b->board[pos.row][3] && isKingSafe(b, (Square){pos.row, pos.col}) &&
      isKingSafe(b, (Square){pos.row, 3}))
    addValidMove(b, pos, (Square){pos.row, 2}, KING_ID);
}

void validPawnMoves(Board *b, Square pos) {
  int8_t dir = b->gameState;
  if (!b->board[pos.row - dir][pos.col]) {
    if (pos.row - dir == 0 || pos.row - dir == BOARD_SIZE - 1) {
      for (int i = KNIGHT_ID; i <= QUEEN_ID; i++) {
        addValidMove(b, pos, (Square){pos.row - dir, pos.col}, i);
      }
    } else {
      addValidMove(b, pos, (Square){pos.row - dir, pos.col}, PAWN_ID);
    }
    int8_t startRow = (dir == 1 ? 6 : 1);
    if ((pos.row == startRow) && !b->board[pos.row - 2 * dir][pos.col]) {
      addValidMove(b, pos, (Square){pos.row - 2 * dir, pos.col}, PAWN_ID);
    }
  }
  if (isSquareValid(b, (Square){pos.row - dir, pos.col + 1}) == 2) {
    if (pos.row - dir == 0 || pos.row - dir == BOARD_SIZE - 1) {
      for (int i = KNIGHT_ID; i <= QUEEN_ID; i++) {
        addValidMove(b, pos, (Square){pos.row - dir, pos.col + 1}, i);
      }
    } else {
      addValidMove(b, pos, (Square){pos.row - dir, pos.col + 1}, PAWN_ID);
    }
  }
  if (isSquareValid(b, (Square){pos.row - dir, pos.col - 1}) == 2) {
    if (pos.row - dir == 0 || pos.row - dir == BOARD_SIZE - 1) {
      for (int i = KNIGHT_ID; i <= QUEEN_ID; i++) {
        addValidMove(b, pos, (Square){pos.row - dir, pos.col - 1}, i);
      }
    } else {
      addValidMove(b, pos, (Square){pos.row - dir, pos.col - 1}, PAWN_ID);
    }
  }
  int8_t enRow = dir == 1 ? 3 : 4;
  if (b->enCol != -1 && (pos.col + 1 == b->enCol || pos.col - 1 == b->enCol) &&
      pos.row == enRow) {
    addValidMove(b, pos, (Square){pos.row - dir, b->enCol}, PAWN_ID);
  }
}

void validSlidingMoves(Board *b, Square pos, int8_t nr[], int8_t nc[], int8_t n,
                       int8_t peice) {
  for (int8_t i = 0; i < n; i++) {
    for (int8_t j = 1; 1; j++) {
      Square movePos = (Square){pos.row + nr[i] * j, pos.col + nc[i] * j};
      int8_t valPos = isSquareValid(b, movePos);

      if (valPos == 0) {
        break;
      }

      else if (valPos == 1) {
        addValidMove(b, pos, movePos, peice);
      }

      else if (valPos == 2) {
        addValidMove(b, pos, movePos, peice);
        break;
      }
    }
  }
}

void validRookMoves(Board *b, Square pos) {
  int8_t nr[] = {-1, 0, 1, 0};
  int8_t nc[] = {0, 1, 0, -1};

  validSlidingMoves(b, pos, nr, nc, 4, ROOK_ID);
}

void validBishopMoves(Board *b, Square pos) {
  int8_t nr[] = {-1, 1, 1, -1};
  int8_t nc[] = {-1, -1, 1, 1};

  validSlidingMoves(b, pos, nr, nc, 4, BISHOP_ID);
}

void validQueenMoves(Board *b, Square pos) {
  int8_t nr[] = {-1, 1, 1, -1, -1, 0, 1, 0};
  int8_t nc[] = {-1, -1, 1, 1, 0, 1, 0, -1};

  validSlidingMoves(b, pos, nr, nc, 8, QUEEN_ID);
}

void validKnightMoves(Board *b, Square pos) {
  int8_t dr[] = {2, 2, -2, -2, 1, 1, -1, -1};
  int8_t dc[] = {1, -1, 1, -1, 2, -2, 2, -2};

  for (int8_t i = 0; i < 8; i++) {
    int8_t nr = pos.row + dr[i];
    int8_t nc = pos.col + dc[i];

    if (isSquareValid(b, (Square){nr, nc})) {
      addValidMove(b, pos, (Square){nr, nc}, KNIGHT_ID);
    }
  }
}

void findValidMoves(Board *b) {
  b->numValid = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (b->board[i][j] * (b->gameState) > 0) {
        int8_t pInx = abs(b->board[i][j]);
        Square pos = (Square){i, j};
        switch (pInx) {
        case PAWN_ID:
          validPawnMoves(b, pos);
          break;
        case KNIGHT_ID:
          validKnightMoves(b, pos);
          break;
        case BISHOP_ID:
          validBishopMoves(b, pos);
          break;
        case ROOK_ID:
          validRookMoves(b, pos);
          break;
        case QUEEN_ID:
          validQueenMoves(b, pos);
          break;
        case KING_ID:
          validKingMoves(b, pos);
          break;
        }
      }
    }
  }
}

void computerMove(Board *b) {
  if (b->numValid == 0)
    return;
  move(b, 0);
}

int main(void) {
  Board *b = CreateBoard();
  displayBoard(b);

  for (int i = 0; i < 30; i++) {
    findValidMoves(b);
    computerMove(b);
    displayBoard(b);
  }
  free(b);
}
