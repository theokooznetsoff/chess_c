/*
 * Portions of this file is adapted from the example programs in the
 * NCURSES Programming HOWTO by Pradeep Padala:
 * https://tldp.org/HOWTO/NCURSES-Programming-HOWTO/menus.html
 *
 * Modified by Theo Kooznetsoff, 2026.
 *
 * The original code is under the following licence:
 *
 * Copyright 2001 by Pradeep Padala.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, distribute with
 * modifications, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the following
 * conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * ABOVE COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR
 * IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * Except as contained in this notice, the name(s) of the above copyright
 * holders shall not be used in advertising or otherwise to promote the sale,
 * use or other dealings in this Software without prior written authorization.
 */

#include "mainmenu.h"
#include <curses.h>
#include <menu.h>
#include <stdlib.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof(a[0]))
#define CTRLD 4

char *mainLabels[] = {
  "New Game",
  "Settings",
  "Exit",
};

char *settingsLabels[] = {
  "Mode: ", "Play as: ", "Flip board: ", "Show eval: ", "Back"};

const char *modeNames[] = {"PvC", "CvC", "PvP"};
const char *playAs[] = {"White", "Black"};
const char *onOff[] = {"Off", "On"};

void runSettingsMenu(GameConfig *conf) {
  clear();
  refresh();

  ITEM **items;
  int c = 0;
  MENU *settingsMenu;
  int numChoices;

  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);

  int h = 7;
  int w = 22;

  WINDOW *menuWin = newwin(h, w, ((LINES - h) / 2), ((COLS - w) / 2));
  box(menuWin, 0, 0);

  numChoices = ARRAY_SIZE(settingsLabels);
  items = (ITEM **)calloc(numChoices + 1, sizeof(ITEM *));

  for (int i = 0; i < numChoices; ++i)
    items[i] = new_item(settingsLabels[i], "");
  items[numChoices] = (ITEM *)NULL;

  settingsMenu = new_menu((ITEM **)items);

  set_menu_win(settingsMenu, menuWin);
  WINDOW *subWin = derwin(menuWin, h - 2, w - 2, 1, 1);
  set_menu_sub(settingsMenu, subWin);

  keypad(menuWin, TRUE);

  post_menu(settingsMenu);
  wrefresh(menuWin);

  int8_t choice = 0;

  do {
    switch (c) {
    case KEY_ENTER:
    case '\n':
      if (item_index(current_item(settingsMenu)) == 0) {
        conf->mode = (conf->mode + 1) % 3;
        break;
      }
      if (item_index(current_item(settingsMenu)) == 1) {
        conf->playerSide = !conf->playerSide;
        break;
      } else if (item_index(current_item(settingsMenu)) == 2) {
        conf->flipBoard = !conf->flipBoard;
        break;
      } else if (item_index(current_item(settingsMenu)) == 3) {
        conf->showEval = !conf->showEval;
        break;
      } else if (item_index(current_item(settingsMenu)) == 4) {
        choice = 1;
        break;
      }
      break;
    case KEY_DOWN:
      menu_driver(settingsMenu, REQ_DOWN_ITEM);
      wrefresh(menuWin);
      break;
    case KEY_UP:
      menu_driver(settingsMenu, REQ_UP_ITEM);
      wrefresh(menuWin);
      break;
    }

    ITEM **newItems = (ITEM **)calloc(numChoices + 1, sizeof(ITEM *));

    newItems[0] = new_item(settingsLabels[0], modeNames[conf->mode]);
    newItems[1] = new_item(settingsLabels[1], playAs[conf->playerSide]);
    newItems[2] = new_item(settingsLabels[2], onOff[conf->flipBoard]);
    newItems[3] = new_item(settingsLabels[3], onOff[conf->showEval]);
    newItems[4] = new_item(settingsLabels[4], "");

    int temp = item_index(current_item(settingsMenu));

    unpost_menu(settingsMenu);

    set_menu_items(settingsMenu, newItems);

    for (int i = 0; i < numChoices; i++)
      free_item(items[i]);

    free(items);

    items = newItems;

    set_current_item(settingsMenu, items[temp]);

    post_menu(settingsMenu);
    wrefresh(menuWin);
  } while (choice == 0 && (c = wgetch(menuWin)));

  unpost_menu(settingsMenu);
  free_menu(settingsMenu);
  for (int i = 0; i < numChoices; i++)
    free_item(items[i]);
  free(items);
  delwin(subWin);
  delwin(menuWin);
  endwin();
}

int runMainMenu() {
  clear();
  refresh();

  ITEM **items;
  int c;
  MENU *mainMenu;
  int numChoices;

  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);

  int h = 5;
  int w = 22;

  WINDOW *menuWin = newwin(h, w, ((LINES - h) / 2), ((COLS - w) / 2));
  box(menuWin, 0, 0);

  numChoices = ARRAY_SIZE(mainLabels);
  items = (ITEM **)calloc(numChoices + 1, sizeof(ITEM *));

  for (int i = 0; i < numChoices; ++i)
    items[i] = new_item(mainLabels[i], "");
  items[numChoices] = (ITEM *)NULL;

  mainMenu = new_menu((ITEM **)items);

  set_menu_win(mainMenu, menuWin);
  WINDOW *subWin = derwin(menuWin, h - 2, w - 2, 1, 1);
  set_menu_sub(mainMenu, subWin);

  keypad(menuWin, TRUE);

  post_menu(mainMenu);
  wrefresh(menuWin);

  int8_t choice = 0;

  while (choice == 0 && (c = wgetch(menuWin)) != KEY_F(1)) {
    switch (c) {
    case KEY_ENTER:
    case '\n':
      if (item_index(current_item(mainMenu)) == 0) {
        choice = 2;
        break;
      }
      if (item_index(current_item(mainMenu)) == 1) {
        choice = 1;
        break;
      } else if (item_index(current_item(mainMenu)) == 2) {
        choice = -1;
        break;
      }
      break;
    case KEY_DOWN:
      menu_driver(mainMenu, REQ_DOWN_ITEM);
      wrefresh(menuWin);
      break;
    case KEY_UP:
      menu_driver(mainMenu, REQ_UP_ITEM);
      wrefresh(menuWin);
      break;
    }
  }

  unpost_menu(mainMenu);
  free_menu(mainMenu);
  for (int i = 0; i < numChoices; i++)
    free_item(items[i]);
  free(items);
  delwin(subWin);
  delwin(menuWin);
  endwin();

  return choice;
}

// return 1 for quit
int menuHandler(GameConfig *conf) {
  int8_t choice = 0;
  while (choice == 0) {
    choice = runMainMenu();
    if (choice == 1) {
      runSettingsMenu(conf);
      choice = 0;
    }
  }

  if (choice == -1)
    return 1;

  return 0;
}
