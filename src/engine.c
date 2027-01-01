#include "engine.h"
#include "board.h"
#include "hash.h"
#include "makemove.h"
#include "movegen.h"
#include <stdio.h>
#include <stdlib.h>

// using values from the Simplified Evaluation Function

const int pawnPos[8][8] = {
  {0, 0, 0, 0, 0, 0, 0, 0},         {50, 50, 50, 50, 50, 50, 50, 50},
  {10, 10, 20, 30, 30, 20, 10, 10}, {5, 5, 10, 25, 25, 10, 5, 5},
  {0, 0, 0, 20, 20, 0, 0, 0},       {5, -5, -10, 0, 0, -10, -5, 5},
  {5, 10, 10, -20, -20, 10, 10, 5}, {0, 0, 0, 0, 0, 0, 0, 0}};

const int knightPos[8][8] = {{-50, -40, -30, -30, -30, -30, -40, -50},
                             {-40, -20, 0, 0, 0, 0, -20, -40},
                             {-30, 0, 10, 15, 15, 10, 0, -30},
                             {-30, 5, 15, 20, 20, 15, 5, -30},
                             {-30, 0, 15, 20, 20, 15, 0, -30},
                             {-30, 5, 10, 15, 15, 10, 5, -30},
                             {-40, -20, 0, 5, 5, 0, -20, -40},
                             {-50, -40, -30, -30, -30, -30, -40, -50}};

const int bishopPos[8][8] = {{-20, -10, -10, -10, -10, -10, -10, -20},
                             {-10, 0, 0, 0, 0, 0, 0, -10},
                             {-10, 0, 5, 10, 10, 5, 0, -10},
                             {-10, 5, 5, 10, 10, 5, 5, -10},
                             {-10, 0, 10, 10, 10, 10, 0, -10},
                             {-10, 10, 10, 10, 10, 10, 10, -10},
                             {-10, 5, 0, 0, 0, 0, 5, -10},
                             {-20, -10, -10, -10, -10, -10, -10, -20}};

const int rookPos[8][8] = {
  {0, 0, 0, 0, 0, 0, 0, 0},   {5, 10, 10, 10, 10, 10, 10, 5},
  {-5, 0, 0, 0, 0, 0, 0, -5}, {-5, 0, 0, 0, 0, 0, 0, -5},
  {-5, 0, 0, 0, 0, 0, 0, -5}, {-5, 0, 0, 0, 0, 0, 0, -5},
  {-5, 0, 0, 0, 0, 0, 0, -5}, {0, 0, 0, 5, 5, 0, 0, 0}};

const int queenPos[8][8] = {{-20, -10, -10, -5, -5, -10, -10, -20},
                            {-10, 0, 0, 0, 0, 0, 0, -10},
                            {-10, 0, 5, 5, 5, 5, 0, -10},
                            {-5, 0, 5, 5, 5, 5, 0, -5},
                            {0, 0, 5, 5, 5, 5, 0, -5},
                            {-10, 5, 5, 5, 5, 5, 0, -10},
                            {-10, 0, 5, 0, 0, 0, 0, -10},
                            {-20, -10, -10, -5, -5, -10, -10, -20}};

const int kingPosMiddle[8][8] = {{-30, -40, -40, -50, -50, -40, -40, -30},
                                 {-30, -40, -40, -50, -50, -40, -40, -30},
                                 {-30, -40, -40, -50, -50, -40, -40, -30},
                                 {-30, -40, -40, -50, -50, -40, -40, -30},
                                 {-20, -30, -30, -40, -40, -30, -30, -20},
                                 {-10, -20, -20, -20, -20, -20, -20, -10},
                                 {20, 20, 0, 0, 0, 0, 20, 20},
                                 {20, 30, 10, 0, 0, 10, 30, 20}};

const int kingPosEnd[8][8] = {{-50, -40, -30, -20, -20, -30, -40, -50},
                              {-30, -20, -10, 0, 0, -10, -20, -30},
                              {-30, -10, 20, 30, 30, 20, -10, -30},
                              {-30, -10, 30, 40, 40, 30, -10, -30},
                              {-30, -10, 30, 40, 40, 30, -10, -30},
                              {-30, -10, 20, 30, 30, 20, -10, -30},
                              {-30, -30, 0, 0, 0, 0, -30, -30},
                              {-50, -30, -30, -30, -30, -30, -30, -50}};
#define MATE 1000000

// long nodes = 0;
// long capturesTried = 0;
// int maxDepth = 0;
// long standCut = 0;

typedef struct InxScore {
  int inx;
  int score;
} InxScore;

int eval(Board *b) {
  int eval = 0;
  Square whiteK = {0, 0};
  Square blackK = {0, 0};
  int phase = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      int8_t color = b->board[i][j] > 0 ? 1 : -1;
      int8_t value = abs(b->board[i][j]);
      int8_t rowPos = color == 1 ? i : 7 - i;


      if (value == 0)
        continue;

      switch (value) {
      case PAWN_ID:
        eval += pawnPos[rowPos][j] * color;
        break;
      case KNIGHT_ID:
        eval += knightPos[rowPos][j] * color;
        phase += 1;
        break;
      case BISHOP_ID:
        eval += bishopPos[rowPos][j] * color;
        phase += 1;
        break;
      case ROOK_ID:
        eval += rookPos[rowPos][j] * color;
        phase += 2;
        break;
      case QUEEN_ID:
        eval += queenPos[rowPos][j] * color;
        phase += 4;
        break;
      case KING_ID:
        if (color == 1)
          whiteK = (Square){rowPos, j};
        else
          blackK = (Square){rowPos, j};
        break;
      }
    }
  }

  if (phase > 24)
    phase = 24;
  if (phase < 0)
    phase = 0;

  eval += (kingPosMiddle[whiteK.row][whiteK.col] * phase +
           kingPosEnd[whiteK.row][whiteK.col] * (24 - phase)) /
          24;

  eval -= (kingPosMiddle[blackK.row][blackK.col] * phase +
           kingPosEnd[blackK.row][blackK.col] * (24 - phase)) /
          24;

  eval += b->material;

  return eval;
}

bool changesMaterial(Board *b, Move m) {
  if (b->board[m.to.row][m.to.col])
    return true;
  if (m.peice == PAWN_ID && m.from.col != m.to.col)
    return true;
  if (m.peice != PAWN_ID && abs(b->board[m.from.row][m.from.col]) == PAWN_ID)
    return true;
  return false;
}

int quiescence(Board *b, int alpha, int beta, int count) {
  // nodes++;

  // if (count > maxDepth)
  //   maxDepth = count;

  if (count > 40) {
    printf("infinite");
    exit(1);
  }

  int baseEval = eval(b) * b->gameState;
  if (baseEval >= beta) {
    // standCut++;
    return baseEval;
  }
  if (baseEval > alpha)
    alpha = baseEval;

  findValidMoves(b);
  sortMoves(b);

  for (int i = 0; i < b->numValid; i++) {
    if (!changesMaterial(b, b->validMoves[i]))
      continue;

    int attacked = getPeiceValue(b, b->validMoves[i].to);
    int attacker = getPeiceValue(b, b->validMoves[i].from);
    bool promotion =
      b->validMoves[i].peice !=
      abs(b->board[b->validMoves[i].from.row][b->validMoves[i].from.col]);

    if (!promotion && baseEval + attacked + 200 <= alpha)
      continue;

    if (!promotion && attacked < attacker &&
        !isKingSafe(b, b->validMoves[i].to))
      continue;

    Board next = *b;
    move(&next, i);

    next.gameState = -next.gameState;
    bool safe = isKingSafe(&next, findKing(&next));
    next.gameState = -next.gameState;

    if (!safe)
      continue;

    // capturesTried++;

    int score = -quiescence(&next, -beta, -alpha, count + 1);

    if (score > alpha)
      alpha = score;

    if (alpha >= beta)
      break;
  }
  return alpha;
}

InxScore findBestMove(Board *b, int depth, int mDis, int alpha, int beta) {
  int8_t drawPenalty = mDis % 2 == 0 ? -25 : 25;

  // nodes++;
  if (mDis > 0 && b->halfmove >= HALF_MOVE_LIMIT)
    return (InxScore){0, drawPenalty};

  if (mDis > 0) {
    uint64_t h = hashBoard(b);
    if (countRepetitions(b, h) >= 1)
      return (InxScore){0, drawPenalty};
    addHash(b, h);
  }

  if (depth == 0)
    return (InxScore){0, quiescence(b, alpha, beta, 0)};

  // if (depth == 0)
  //   return (InxScore){0, eval(b)};

  findValidMoves(b);
  sortMoves(b);

  int bestInx = 0;
  int legal = 0;
  for (int i = 0; i < b->numValid; i++) {
    Board next = *b;
    move(&next, i);

    next.gameState = -next.gameState;
    bool safe = isKingSafe(&next, findKing(&next));
    next.gameState = -next.gameState;

    if (!safe)
      continue;

    legal++;

    int score =
      -(findBestMove(&next, depth - 1, mDis + 1, -beta, -alpha).score);

    if (score > alpha) {
      bestInx = i;
      alpha = score;
    }
    if (alpha >= beta) {
      break;
    }
  }

  if (legal == 0) {
    if (isKingSafe(b, findKing(b)))
      return (InxScore){0, drawPenalty};
    return (InxScore){0, -MATE + mDis};
  }
  return (InxScore){bestInx, alpha};
}

int computerMove(Board *b) {
  InxScore bestMove = findBestMove(b, 6, 0, -MATE, MATE);

  move(b, bestMove.inx);

  return -bestMove.score * b->gameState;
}
