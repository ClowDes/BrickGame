#include "../../../includes/tetris.h"

bool is_figure_colliding(const Figure_t* figure, int** field, int dx, int dy) {
  if (!figure || !field) {
    return true;
  }

  int new_x = ((*figure).x + dx);
  int new_y = ((*figure).y + dy);

  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      if ((*figure).shape[i][j] != 0) {
        int field_x = (new_x + j);
        int field_y = (new_y + i);
        if ((field_x < 0) || (field_x >= FIELD_WIDTH)) {
          return true;
        }
        if (field_y >= FIELD_HEIGHT) {
          return true;
        }
        if (field_y < 0) {
          continue;
        }
        if (field[field_y][field_x] != 0) {
          return true;
        }
      }
    }
  }

  return false;
}