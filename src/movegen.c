#include "movegen.h"
#include "board.h"
#include "makemove.h"
#include "string.h"
#include <stdbool.h>
#include <stdlib.h>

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

bool isLegal(Board *b, int i) {
  int8_t saveBoard[BOARD_SIZE][BOARD_SIZE];
  memcpy(saveBoard, b->board, sizeof(saveBoard));
  int8_t saveEnCol = b->enCol;
  castlingInfo saveCastle = b->castle;
  int saveMaterial = b->material;
  int8_t saveHalfMove = b->halfmove;

  move(b, i);
  b->gameState = -b->gameState;

  bool safe = isKingSafe(b, findKing(b));

  memcpy(b->board, saveBoard, sizeof(saveBoard));

  b->enCol = saveEnCol;
  b->castle = saveCastle;
  b->material = saveMaterial;
  b->halfmove = saveHalfMove;

  return safe;
}

void addValidMove(Board *b, Square from, Square to, int8_t peice) {
  b->validMoves[b->numValid] = (Move){from, to, peice};
  b->validMoves[b->numValid].from = from;
  b->validMoves[b->numValid].to = to;
  b->validMoves[b->numValid].peice = peice;
  b->numValid++;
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

void sortMoves(Board *b) {
  int scores[MAX_VALID_MOVES] = {0};

  for (int i = 0; i < b->numValid; i++) {
    int attacked = getPeiceValue(b, b->validMoves[i].to);
    int attacker = getPeiceValue(b, b->validMoves[i].from);
    int promotion = peiceValue[b->validMoves[i].peice];

    if (attacked != 0)
      scores[i] = attacked * 10 - attacker;
    else {
      switch (
        abs(b->board[b->validMoves[i].from.row][b->validMoves[i].from.col])) {
      case BISHOP_ID:
        scores[i] += 4;
        break;
      case KNIGHT_ID:
        scores[i] += 4;
        break;
      case PAWN_ID:
        scores[i] += 3;
        break;
      case ROOK_ID:
        scores[i] += 2;
        break;
      case QUEEN_ID:
        scores[i] += 1;
        break;
      }
    }
    if (attacker != promotion)
      scores[i] += promotion;
  }

  for (int i = 1; i < b->numValid; i++) {
    int j = i - 1;
    int x = scores[i];
    Move y = b->validMoves[i];
    while (j >= 0 && scores[j] < x) {
      scores[j + 1] = scores[j];
      b->validMoves[j + 1] = b->validMoves[j];
      j--;
    }
    b->validMoves[j + 1] = y;
    scores[j + 1] = x;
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

void findLegalMoves(Board *b) {
  findValidMoves(b);

  int n = 0;
  for (int i = 0; i < b->numValid; i++)
    if (isLegal(b, i))
      b->validMoves[n++] = b->validMoves[i];
  b->numValid = n;
}
