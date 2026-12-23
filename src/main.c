#include "board.h"
#include "display.h"
#include "engine.h"
#include "movegen.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

int main(void) {
  Board *b = CreateBoard();
  displayBoard(b);

  for (int i = 0; i < 30; i++) {
    findValidMoves(b);
    playerMove(b);
    displayBoard(b);
    computerMove(b);
    displayBoard(b);
  }
  free(b);
}
