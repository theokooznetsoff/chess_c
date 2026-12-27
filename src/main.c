#include "board.h"
#include "display.h"
#include "engine.h"
#include "hash.h"
#include "movegen.h"
#include <hash.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int eval = 0;
  initZobristHash();
  Board *b = CreateBoard();
  displayBoard(b, eval);

  while (1) {
    findLegalMoves(b);

    if (b->numValid == 0) {
      if (isKingSafe(b, findKing(b)))
        printf("Draw by Stalemate\n");
      else
        printf("Checkmate, %s wins\n", b->gameState == -1 ? "White" : "Black");
      break;
    }

    if (b->halfmove >= HALF_MOVE_LIMIT) {
      printf("Draw by 50 move rule\n");
      break;
    }

    uint64_t h = hashBoard(b);

    if (countRepetitions(b, h) >= 2) {
      printf("Draw by 3 fold repitition\n");
      break;
    }

    addHash(b, h);

    if (b->gameState == 1)
      eval = computerMove(b);
    else
      eval = computerMove(b);

    displayBoard(b, eval);
  }
  free(b);
}
