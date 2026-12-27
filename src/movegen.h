#ifndef MOVEGEN_H
#define MOVEGEN_H

#include "board.h"

void findValidMoves(Board *b);
bool isKingSafe(Board *b, Square kingPos);
void sortMoves(Board *b);
bool isLegal(Board *b, int i);
void findLegalMoves(Board *b);

#endif
