#ifndef DISPLAY_H
#define DISPLAY_H

#include "board.h"

// ANSI Text Colors
#define WHITE_PIECE "\033[97m"
#define BLACK_PIECE "\033[30m"

// ANSI Square Backgrounds
#define LIGHT_SQ "\033[48;2;238;238;210m"
#define DARK_SQ "\033[48;2;118;150;86m"
#define RESET "\033[0m"

// Unicode Chess Pieces (Solid symbols work best with colored backgrounds)
#define KING "\u265A"
#define QUEEN "\u265B"
#define ROOK "\u265C"
#define BISHOP "\u265D"
#define KNIGHT "\u265E"
#define PAWN "\u265F"

void displayBoard(Board *b, int eval, bool flipBoard, bool showEval);
void playerMove(Board *b);

#endif
