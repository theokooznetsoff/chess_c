#ifndef HASH_H
#define HASH_H

#include "board.h"
#include <stdint.h>
void initZobristHash(void);
uint64_t hashBoard(Board *b);
void addHash(Board *b, uint64_t h);
int countRepetitions(Board *b, uint64_t h);

#endif
