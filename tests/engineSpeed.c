#include "board.h"
#include "engine.h"
#include <bits/time.h>
#include <hash.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
  initZobristHash();

  struct timespec start, end;

  int8_t kiwipete[8][8] = {
    {-4, 0, 0, 0, -6, 0, 0, -4},   {-1, 0, -1, -1, -5, -1, -3, 0},
    {-3, -2, 0, 0, -1, -2, -1, 0}, {0, 0, 0, 1, 2, 0, 0, 0},
    {0, -1, 0, 0, 1, 0, 0, 0},     {0, 0, 2, 0, 0, 5, 0, -1},
    {1, 1, 1, 3, 3, 1, 1, 1},      {4, 0, 0, 0, 6, 0, 0, 4}};

  Board *b = CreateBoard();

  memcpy(b->board, kiwipete, sizeof(kiwipete));

  clock_gettime(CLOCK_MONOTONIC, &start);

  computerMove(b);

  clock_gettime(CLOCK_MONOTONIC, &end);

  double elapsed =
    (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

  printf("%9f\n", elapsed);

  free(b);

  return 0;
}
