#include "../view.h"

#include <ncurses.h>
#include <stdio.h>
#include <time.h>

#include "Terminal_Gui.h"
void init_screen(int argc, char* argv[]) {
  (void)argc;
  (void)argv;
  initscr();
  start_color();
  init_pair(1, COLOR_RED, COLOR_BLACK);
  init_pair(2, COLOR_WHITE, COLOR_BLACK);
  init_pair(3, COLOR_GREEN, COLOR_BLACK);
  noecho();
  cbreak();
  keypad(stdscr, TRUE);
  nodelay(stdscr, TRUE);
}
void print_field(int** field) {
  for (int i = 1; i < ROW && field != NULL; i++) {
    for (int j = 0; j < COL; j++) {
      switch (field[i][j]) {
        case 1:
          attron(COLOR_PAIR(2));
          mvprintw(i, j * 2, "[]");
          attroff(COLOR_PAIR(2));
          break;
        case 2:
          attron(COLOR_PAIR(1));
          mvprintw(i, j * 2, "[]");
          attroff(COLOR_PAIR(1));
          break;
        case 3:
          attron(COLOR_PAIR(3));
          mvprintw(i, j * 2, "[]");
          attroff(COLOR_PAIR(3));
          break;
        default:
          mvprintw(i, j * 2, "  ");
          break;
      }
      printw("\n");
    }
  }
}
void print_next(int** next) {
  int size = 0;
  if (next != NULL) size = next[0][0];

  for (int i = 1; i < size + 1; i++) {
    for (int j = 0; j < size; j++) {
      if (next[i][j]) {
        attron(COLOR_PAIR(1));
        mvprintw((i + 7), (j * 2 + 28), "[]");
        attroff(COLOR_PAIR(1));
      }
    }
  }
}
void print_pause() { mvprintw(11, 9, "PAUSE"); }
void print_end() {
  erase();
  mvprintw(11, 9, "Game over!");
  mvprintw(12, 9, "Press q to quit and r to restart");
  refresh();
}
void print_control() {
  mvprintw(11, 28, "Arrow down for fall don't work in snake game");
  mvprintw(12, 28, "Arrow left for move left");
  mvprintw(13, 28, "Arrow left for move right");
  mvprintw(14, 28, "space for rotate or speed in snake");
  mvprintw(15, 28, "P for pause");
}
void print_score_level(int level, int score) {
  mvprintw(2, 28, "|LEVEL|");
  mvprintw(3, 28, "|%05d|", level);
  mvprintw(4, 28, "      ");
  mvprintw(5, 28, "|SCORE|");
  mvprintw(6, 28, "|%05d|", score);
}
void print_speed_high_score(int speed, int high_score) {
  mvprintw(2, 37, "|SPEED|");
  mvprintw(3, 37, "|%05d|", speed);
  mvprintw(4, 37, "      ");
  mvprintw(5, 37, "|HIGH_SCORE|");
  mvprintw(6, 37, "|%05d|", high_score);
}
void start_screen() {
  attron(COLOR_PAIR(1));
  mvprintw(12, 9, "Press q to quit and r to start");
  attroff(COLOR_PAIR(1));
}
void view(GameInfo_t status) {
  erase();
  if (status.pause == 1) {
    print_field(status.field);
    print_next(status.next);
    print_score_level(status.level, status.score);
    print_control();
    print_speed_high_score(status.speed, status.high_score);
  }
  if (status.pause == 2) print_pause();
  if (status.pause == 3) print_end();
  if (status.pause == 0) start_screen();

  refresh();
}
enum UserAction_t buttons() {
  UserAction_t butt;
  int ch = getch();
  switch (ch) {
    case 'p':
      butt = Pause;
      break;
    case 'r':
      butt = Start;
      break;
    case ' ':
      butt = Action;
      break;
    case KEY_DOWN:
      butt = Down;
      break;
    case KEY_UP:
      butt = Up;
      break;
    case KEY_LEFT:
      butt = Left;
      break;
    case KEY_RIGHT:
      butt = Right;
      break;
    case 'q':
      butt = Terminate;
      break;
    default:
      butt = Up;
      break;
  }
  flushinp();
  timeout(1);
  return butt;
}
void farewellFriend() {
  clear();
  refresh();
  endwin();
}
