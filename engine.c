#include "engine.h"
#include "board.h"
#include "makemove.h"

void computerMove(Board *b) {
  if (b->numValid == 0)
    return;
  move(b, 0);
}
