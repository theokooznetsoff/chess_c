#include "board.h"
#include "makemove.h"
#include "movegen.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

long long int perft(Board *b, int depth) {
  long res = 0;

  findValidMoves(b);

  for (int i = 0; i < b->numValid; i++) {
    Board next = *b;
    if (!isLegal(b, i))
      continue;
    if (depth == 1) {
      res += 1;
      continue;
    }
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
  Board *e = CreateBoard();
  printf("%lld\n", perft(e, 5));
  free(e);
  Board *f = CreateBoard();
  printf("%lld\n", perft(f, 6));
  free(f);
  Board *g = CreateBoard();
  printf("%lld\n", perft(g, 7));
  free(g);
}
