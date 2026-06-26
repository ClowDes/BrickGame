#include "../../includes/cli.h"

void init_gui() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  timeout(1);
  curs_set(0);

  int term_size_x, term_size_y;
  getmaxyx(stdscr, term_size_y, term_size_x);
  if ((term_size_x < TOTAL_WIDTH + 2) || (term_size_y < TOTAL_HEIGHT + 2)) {
    free_gui();
    puts("Terminal size is small");
    exit(1);
  }

  if (has_colors()) {
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_BLUE, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
  }

  clear();
  refresh();
}