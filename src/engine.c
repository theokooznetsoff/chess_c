#include "engine.h"
#include "board.h"
#include "hash.h"
#include "makemove.h"
#include "movegen.h"
#include <stdio.h>
#include <stdlib.h>

// using values from the Simplified Evaluation Function

static const int pawnPos[8][8] = {
  {0, 0, 0, 0, 0, 0, 0, 0},         {50, 50, 50, 50, 50, 50, 50, 50},
  {10, 10, 20, 30, 30, 20, 10, 10}, {5, 5, 10, 25, 25, 10, 5, 5},
  {0, 0, 0, 20, 20, 0, 0, 0},       {5, -5, -10, 0, 0, -10, -5, 5},
  {5, 10, 10, -20, -20, 10, 10, 5}, {0, 0, 0, 0, 0, 0, 0, 0}};

static const int knightPos[8][8] = {{-50, -40, -30, -30, -30, -30, -40, -50},
                                    {-40, -20, 0, 0, 0, 0, -20, -40},
                                    {-30, 0, 10, 15, 15, 10, 0, -30},
                                    {-30, 5, 15, 20, 20, 15, 5, -30},
                                    {-30, 0, 15, 20, 20, 15, 0, -30},
                                    {-30, 5, 10, 15, 15, 10, 5, -30},
                                    {-40, -20, 0, 5, 5, 0, -20, -40},
                                    {-50, -40, -30, -30, -30, -30, -40, -50}};

static const int bishopPos[8][8] = {{-20, -10, -10, -10, -10, -10, -10, -20},
                                    {-10, 0, 0, 0, 0, 0, 0, -10},
                                    {-10, 0, 5, 10, 10, 5, 0, -10},
                                    {-10, 5, 5, 10, 10, 5, 5, -10},
                                    {-10, 0, 10, 10, 10, 10, 0, -10},
                                    {-10, 10, 10, 10, 10, 10, 10, -10},
                                    {-10, 5, 0, 0, 0, 0, 5, -10},
                                    {-20, -10, -10, -10, -10, -10, -10, -20}};

static const int rookPos[8][8] = {
  {0, 0, 0, 0, 0, 0, 0, 0},   {5, 10, 10, 10, 10, 10, 10, 5},
  {-5, 0, 0, 0, 0, 0, 0, -5}, {-5, 0, 0, 0, 0, 0, 0, -5},
  {-5, 0, 0, 0, 0, 0, 0, -5}, {-5, 0, 0, 0, 0, 0, 0, -5},
  {-5, 0, 0, 0, 0, 0, 0, -5}, {0, 0, 0, 5, 5, 0, 0, 0}};

static const int queenPos[8][8] = {{-20, -10, -10, -5, -5, -10, -10, -20},
                                   {-10, 0, 0, 0, 0, 0, 0, -10},
                                   {-10, 0, 5, 5, 5, 5, 0, -10},
                                   {-5, 0, 5, 5, 5, 5, 0, -5},
                                   {0, 0, 5, 5, 5, 5, 0, -5},
                                   {-10, 5, 5, 5, 5, 5, 0, -10},
                                   {-10, 0, 5, 0, 0, 0, 0, -10},
                                   {-20, -10, -10, -5, -5, -10, -10, -20}};

static const int kingPosMiddle[8][8] = {
  {-30, -40, -40, -50, -50, -40, -40, -30},
  {-30, -40, -40, -50, -50, -40, -40, -30},
  {-30, -40, -40, -50, -50, -40, -40, -30},
  {-30, -40, -40, -50, -50, -40, -40, -30},
  {-20, -30, -30, -40, -40, -30, -30, -20},
  {-10, -20, -20, -20, -20, -20, -20, -10},
  {20, 20, 0, 0, 0, 0, 20, 20},
  {20, 30, 10, 0, 0, 10, 30, 20}};

static int kingPosEnd[8][8] = {{-50, -40, -30, -20, -20, -30, -40, -50},
                               {-30, -20, -10, 0, 0, -10, -20, -30},
                               {-30, -10, 20, 30, 30, 20, -10, -30},
                               {-30, -10, 30, 40, 40, 30, -10, -30},
                               {-30, -10, 30, 40, 40, 30, -10, -30},
                               {-30, -10, 20, 30, 30, 20, -10, -30},
                               {-30, -30, 0, 0, 0, 0, -30, -30},
                               {-50, -30, -30, -30, -30, -30, -30, -50}};
#define MATE 1000000

typedef struct InxScore {
  int inx;
  int score;
} InxScore;

static int eval(Board *b) {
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

static bool changesMaterial(Board *b, Move m) {
  if (b->board[m.to.row][m.to.col])
    return true;
  if (m.peice == PAWN_ID && m.from.col != m.to.col)
    return true;
  if (m.peice != PAWN_ID && abs(b->board[m.from.row][m.from.col]) == PAWN_ID)
    return true;
  return false;
}

static int quiescence(Board *b, int alpha, int beta, int count) {
  int baseEval = eval(b) * b->gameState;

  if (baseEval >= beta) {
    return baseEval;
  }

  if (baseEval > alpha)
    alpha = baseEval;

  findValidMoves(b);
  sortMoves(b);

  for (int i = 0; i < b->numValid; i++) {
    Move m = b->validMoves[i];

    if (!changesMaterial(b, b->validMoves[i]))
      continue;

    int attacked = getPeiceValue(b, b->validMoves[i].to);
    int attacker = getPeiceValue(b, b->validMoves[i].from);

    bool promotion = m.peice != abs(b->board[m.from.row][m.from.col]);

    if (!promotion) {
      if (b->board[m.to.row][m.to.col] == 0)
        attacked = attacker;
      if (baseEval + attacked + 200 <= alpha)
        continue;
      if (attacked < attacker + 50 && !isKingSafe(b, m.to))
        continue;
    }

    Board next = *b;
    move(&next, i);

    next.gameState = -next.gameState;
    bool safe = isKingSafe(&next, findKing(&next));
    next.gameState = -next.gameState;

    if (!safe)
      continue;

    int score = -quiescence(&next, -beta, -alpha, count + 1);

    if (score > alpha)
      alpha = score;

    if (alpha >= beta)
      break;
  }
  return alpha;
}

static int recSearch(Board *b, int depth, int mDis, int alpha, int beta) {
  int8_t drawPenalty = mDis % 2 == 0 ? -25 : 25;

  // nodes++;
  if (b->halfmove >= HALF_MOVE_LIMIT)
    return drawPenalty;

  if (depth != 0 || b->halfmove >= 4) {
    uint64_t h = hashBoard(b);
    if (b->halfmove >= 4 && countRepetitions(b, h) >= 1)
      return drawPenalty;
    if (depth != 0)
      addHash(b, h);
  }

  if (depth == 0)
    return quiescence(b, alpha, beta, 0);

  // if (depth == 0)
  //   return (InxScore){0, eval(b)};

  findValidMoves(b);
  sortMoves(b);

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

    int score = -recSearch(&next, depth - 1, mDis + 1, -beta, -alpha);

    if (score > alpha) {
      alpha = score;
    }
    if (alpha >= beta) {
      break;
    }
  }

  if (legal == 0) {
    if (isKingSafe(b, findKing(b)))
      return drawPenalty;
    return -MATE + mDis;
  }
  return alpha;
}

InxScore findBestMove(Board *b, int depth, int alpha, int beta) {
  // legal moves are added in main
  sortMoves(b);

  int bestInx = 0;
  for (int i = 0; i < b->numValid; i++) {
    Board next = *b;
    move(&next, i);

    int score = -recSearch(&next, depth - 1, 1, -beta, -alpha);

    if (score > alpha) {
      bestInx = i;
      alpha = score;
    }
    if (alpha >= beta) {
      break;
    }
  }

  return (InxScore){bestInx, alpha};
}

int computerMove(Board *b) {
  InxScore bestMove = findBestMove(b, 7, -MATE, MATE);

  move(b, bestMove.inx);

  return -bestMove.score * b->gameState;
}
