#include "board.h"
#include "display.h"
#include "engine.h"
#include "hash.h"
#include "mainmenu.h"
#include "movegen.h"
#include <hash.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  GameConfig conf = {0, 0, 0, 1};

  if (menuHandler(&conf) == 1)
    return 0;

  int eval = 0;
  initZobristHash();
  Board *b = CreateBoard();
  displayBoard(b, eval, conf.flipBoard, conf.showEval);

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
      if (conf.mode == 1 || (conf.mode == 0 && conf.playerSide == 1))
        eval = computerMove(b);
      else
        playerMove(b);
    else if (conf.mode == 1 || (conf.mode == 0 && conf.playerSide == 0))
      eval = computerMove(b);
    else
      playerMove(b);
    displayBoard(b, eval, conf.flipBoard, conf.showEval);
  }
  free(b);
}
