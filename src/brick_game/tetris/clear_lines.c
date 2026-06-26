#include "../../includes/tetris.h"

int clear_lines(int** field) {
  if (!field) {
    return 0;
  }
  int lines_cleared = 0;

  for (int y = (FIELD_HEIGHT - 1); y >= 0; y--) {
    bool line_full = true;
    for (int x = 0; (x < FIELD_WIDTH); x++) {
      if (field[y][x] == 0) {
        line_full = false;
        break;
      }
    }
    if (line_full) {
      for (int move_y = y; (move_y > 0);
           move_y--)  // Сдвигаю все линии на одну позицию вниз
      {
        for (int x = 0; (x < FIELD_WIDTH); x++) {
          field[move_y][x] = field[move_y - 1][x];
        }
      }
      for (int x = 0; (x < FIELD_WIDTH); x++)  // Очищаю верхнюю линию
      {
        field[0][x] = 0;
      }
      lines_cleared++;
      y++;
    }
  }

  return lines_cleared;
}