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
  initZobristHash();

  Board *b = CreateBoard();
  displayBoard(b);

  while (1) {
    if (b->numValid == 0) {
      if (isKingSafe(b, findKing(b)))
        printf("Draw by Stalemate\n");
      else
        printf("Checkmate, %s wins\n", b->gameState == 0 ? "White" : "Black");
      break;
    }

    findValidMoves(b);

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
      computerMove(b);
    else
      computerMove(b);

    displayBoard(b);
  }
  free(b);
}
