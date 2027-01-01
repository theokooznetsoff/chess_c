#include "hash.h"
#include "board.h"
#include <stdint.h>
#include <stdlib.h>

static uint64_t zPeice[12][BOARD_SIZE][BOARD_SIZE];
static uint64_t zGameState;
static uint64_t zEnCol[8];
static uint64_t zCastle[4];

/* SplitMix64 pseudorandom number generator.
 * Source: Sebastiano Vigna, https://prng.di.unimi.it/splitmix64.c
 */

static uint64_t rand64(void) {
  static uint64_t x = 0;
  uint64_t z = (x += UINT64_C(0x9e3779b97f4a7c15));
  z = (z ^ (z >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
  z = (z ^ (z >> 27)) * UINT64_C(0x94d049bb133111eb);
  return z ^ (z >> 31);
}

void initZobristHash(void) {
  for (int i = 0; i < BOARD_SIZE; i++)
    for (int j = 0; j < BOARD_SIZE; j++)
      for (int k = 0; k < 12; k++)
        zPeice[k][i][j] = rand64();

  zGameState = rand64();

  for (int i = 0; i < 8; i++)
    zEnCol[i] = rand64();

  for (int i = 0; i < 4; i++)
    zCastle[i] = rand64();
}

uint64_t hashBoard(Board *b) {
  uint64_t h = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      int8_t p = b->board[i][j];
      if (p == 0)
        continue;
      else if (p < 0)
        h ^= zPeice[p + 6][i][j];
      else
        h ^= zPeice[p + 5][i][j];
    }
  }

  if (b->enCol != -1)
    h ^= zEnCol[b->enCol];

  if (b->gameState == 1)
    h ^= zGameState;

  if (b->castle.WK)
    h ^= zCastle[0];
  if (b->castle.WQ)
    h ^= zCastle[1];
  if (b->castle.BK)
    h ^= zCastle[2];
  if (b->castle.BQ)
    h ^= zCastle[3];

  return h;
}

void addHash(Board *b, uint64_t h) {
  int pos = b->historyCount % HISTORY_SIZE;
  b->historyHash[pos] = h;
  b->historyCount++;
}

int countRepetitions(Board *b, uint64_t h) {
  int8_t count = 0;
  int oldest = b->historyCount - b->halfmove;
  if (oldest < 0)
    oldest = 0;

  for (int i = b->historyCount - 2; i >= oldest; i -= 2) {
    if (b->historyHash[i % HISTORY_SIZE] == h)
      count++;
  }
  return count;
}
