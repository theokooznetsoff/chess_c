#include "board.h"
#include "makemove.h"
#include "movegen.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

long long int perft(Board *b, int depth) {
  long res = 0;

  findValidMoves(b);

  if (depth == 1)
    return b->numValid;

  for (int i = 0; i < b->numValid; i++) {
    Board next = *b;
    move(&next, i);
    res += perft(&next, depth - 1);
  }

  return res;
}

int main(void) {
  Board *a = CreateBoard();
  printf("%lld\n", perft(a, 1));
  free(a);
  Board *b = CreateBoard();
  printf("%lld\n", perft(b, 2));
  free(b);
  Board *c = CreateBoard();
  printf("%lld\n", perft(c, 3));
  free(c);
  Board *d = CreateBoard();
  printf("%lld\n", perft(d, 4));
  free(d);
}
