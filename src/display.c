#include "display.h"
#include <stdio.h>
#include <stdlib.h>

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
  printf("\n%d\n\n", b->material);
  if (b->numValid == 0)
    printf("\nStalemate or Checkmate\n\n");
  else if (b->gameState == 1)
    printf("\nWhite to move\n\n");
  else
    printf("\nBlack to move\n\n");
}
