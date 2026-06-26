#include "../../includes/cli.h"

void draw_field(int** field, int start_x, int start_y, int width, int height) {
  if (!field) {
    return;
  }

  for (int x = 0; (x <= (width * 2)); x++) {
    mvaddch(start_y - 1, start_x + x, '-');
    mvaddch(start_y + height, start_x + x, '-');
  }
  for (int y = 0; (y < height); y++) {
    mvaddch(start_y + y, start_x - 1, '|');
    mvaddch(start_y + y, start_x + width * 2, '|');
  }
  mvaddch((start_y - 1), (start_x - 1), '+');
  mvaddch((start_y - 1), (start_x + width * 2), '+');
  mvaddch((start_y + height), (start_x - 1), '+');
  mvaddch((start_y + height), (start_x + width * 2), '+');

  for (int y = 0; (y < height); y++) {
    for (int x = 0; (x < width); x++) {
      int cell_x = (start_x + x * 2);
      int cell_y = (start_y + y);
      if (field[y][x] != 0) {
        mvaddstr(cell_y, cell_x, "##");
      } else {
        mvaddstr(cell_y, cell_x, "  ");
      }
    }
  }
}