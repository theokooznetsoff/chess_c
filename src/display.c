#include "display.h"
#include "board.h"
#include "makemove.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void squareToStr(Square pos, char out[3]) {
  out[0] = pos.col + 'a';
  out[1] = -pos.row + '8';
  out[2] = '\0';
}

void moveToStr(Board *b, Move m, char out[6]) {
  squareToStr(m.from, out);
  squareToStr(m.to, out + 2);

  if (abs(b->board[m.from.row][m.from.col]) != m.peice) {
    out[4] = " pnbrqk"[m.peice];
    out[5] = '\0';
  }
}

void playerMove(Board *b) {
  char input[16];
  while (1) {
    printf("Your move: ");
    if (!fgets(input, sizeof(input), stdin)) {
      clearerr(stdin);
      printf("\n");
      continue;
    }
    input[strcspn(input, "\r\n")] = '\0';

    for (int i = 0; i < b->numValid; i++) {
      char cmp[6];
      moveToStr(b, b->validMoves[i], cmp);
      if (strcmp(input, cmp) == 0) {
        move(b, i);
        return;
      }
    }
    printf("Invalid Move: %s\n", input);
  }
}

void displayBoard(Board *b, int eval, bool flipBoard, bool showEval) {
  printf("\n");
  for (int i = 0; i < BOARD_SIZE + 1; i++) {
    for (int j = -1; j < BOARD_SIZE; j++) {
      int rowPos = flipBoard ? BOARD_SIZE - i - 1 : i;
      int colPos = flipBoard ? BOARD_SIZE - j - 1 : j;

      if (i == -1 || i == BOARD_SIZE) {
        if (j >= 0)
          printf("%c ", colPos + 'a');
        else
          printf("  ");
        continue;
      } else if (j == -1) {
        if (i < BOARD_SIZE)
          printf("%d ", BOARD_SIZE - rowPos);
        else
          printf("  ");
        continue;
      }

      if ((i + j) % 2 == 0)
        printf(LIGHT_SQ);
      else
        printf(DARK_SQ);
      if (b->board[rowPos][colPos] < 0)
        printf(BLACK_PIECE);
      else
        printf(WHITE_PIECE);
      int pInx = abs(b->board[rowPos][colPos]);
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


  printf("\nmaterial: %d ", b->material);

  if (showEval)
    printf("eval: %d", eval);

  printf("\n");

  // if (b->gameState == 1)
  //   printf("\nWhite to move\n");
  // else
  //   printf("\nBlack to move\n");
}
