#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <stdbool.h>
#include <stdint.h>

typedef struct GameConfig {
  int8_t mode;
  bool playerSide;
  bool flipBoard;
  bool showEval;
} GameConfig;

int menuHandler(GameConfig *conf);

#endif
