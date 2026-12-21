#include "chess_ui.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VALID_MOVES 256
#define BOARD_SIZE 8

typedef struct Square {
  int8_t row;
  int8_t col;
} Square;

typedef struct Move {
  Square from;
  Square to;
} Move;

typedef struct Board {
  int8_t board[BOARD_SIZE][BOARD_SIZE];
  int numValid;
  Move validMoves[MAX_VALID_MOVES];
  bool isWhite;
} Board;

void displayBoard(Board *b) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0)
        printf(LIGHT_SQ);
      else
        printf(DARK_SQ);
      if (b->board[i][j] < 0)
        printf(BLACK_PIECE);
      else
        printf(WHITE_PIECE);
      int pInx = abs(b->board[i][j]);
      if (pInx == 1)
        printf(KING " ");
      else if (pInx == 2)
        printf(QUEEN " ");
      else if (pInx == 3)
        printf(ROOK " ");
      else if (pInx == 4)
        printf(BISHOP " ");
      else if (pInx == 5)
        printf(KNIGHT " ");
      else if (pInx == 6)
        printf(PAWN " ");
      else
        printf("  ");
      printf(RESET);
    }
    printf("\n");
  }
  printf("\n\n");
}

void setUpPeices(Board *b) {
  // clang-format off
  int8_t source[8][8] = {
    {-3, -5, -4, -2, -1, -4, -5, -3}, 
    {-6, -6, -6, -6, -6, -6, -6, -6},
    {0, 0, 0, 0, 0, 0, 0, 0},         
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},         
    {0, 0, 0, 0, 0, 0, 0, 0},
    {6, 6, 6, 6, 6, 6, 6, 6},         
    {3, 5, 4, 2, 1, 4, 5, 3}};
  //clang-format on
  memcpy(b->board, source, sizeof(b->board));

  b->isWhite = true;
}

bool isSquareValid(Board *b, Square pos)
{
  // includes captures on these squares
  if (b->board[pos.row][pos.col]*(b->isWhite * 2 - 1)*(-1) >= 0)
    return true;
  return false;
}

void validKingMoves(Board *b, Square pos)
{
    int8_t dr[] = {-1, -1, -1,  0, 0,  1, 1, 1};
    int8_t dc[] = {-1,  0,  1, -1, 1, -1, 0, 1};

    for (int8_t i = 0; i < 8; i++) {
        int8_t nr = pos.row + dr[i];
        int8_t nc = pos.col + dc[i];

        if (nr >= 0 && nr < BOARD_SIZE && nc >= 0 && nc < BOARD_SIZE && 
            isSquareValid(b, (Square){nr, nc})) {
            b->validMoves[b->numValid].from = pos;
            b->validMoves[b->numValid].to = (Square){nr, nc};
            b->numValid++;
        }
    }
}

void validPawnMoves(Board *b, Square pos)
{
  int8_t dir = b->isWhite * 2 - 1; //+ going up - going down
  if (!b->board[pos.row - dir][pos.col])
  {
    b->validMoves[b->numValid].from = pos;
    b->validMoves[b->numValid].to = (Square){pos.row - dir, pos.col};
    b->numValid++;
    if (!b->board[pos.row - 2*dir][pos.col])
    {
    b->validMoves[b->numValid].from = pos;
    b->validMoves[b->numValid].to = (Square){pos.row - 2*dir, pos.col};
    b->numValid++;
    }
  }
  //todo captures
}

void findValidMoves(Board *b)
{
  b->numValid = 0;
  for (int i = 0; i < BOARD_SIZE; i++)
  {
    for (int j = 0; j < BOARD_SIZE; j++)
    {
      if (b->board[i][j] * (b->isWhite * 2 - 1) > 0)
      {
        int8_t pInx = abs(b->board[i][j]);
        if (pInx == 6)
          validPawnMoves(b, (Square){i, j});
        if (pInx == 1)
          validKingMoves(b, (Square){i, j}); 
      }
    }
  }
}

void move(Board *b, int pInx)
{
  int8_t peice = b->board[b->validMoves[pInx].from.row][b->validMoves[pInx].from.col];
  b->board[b->validMoves[pInx].from.row][b->validMoves[pInx].from.col] = 0;
  b->board[b->validMoves[pInx].to.row][b->validMoves[pInx].to.col] = peice;
  b->isWhite = !b->isWhite;
}

void computerMove(Board *b)
{
  move(b, 9);
}

int main(void) {
  Board *b = malloc(sizeof(Board));
  setUpPeices(b);
  displayBoard(b);

  for (int i = 0; i < 5; i++)
  {
    findValidMoves(b);
    computerMove(b);
    displayBoard(b);
  }
  free(b);
}
