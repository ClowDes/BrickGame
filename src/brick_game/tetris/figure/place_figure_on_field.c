#include "../../../includes/tetris.h"

void place_figure_on_field(const Figure_t* figure, int** field) {
  if (!figure || !field) {
    return;
  }

  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      if ((*figure).shape[i][j] != 0) {
        int field_x = ((*figure).x + j);
        int field_y = ((*figure).y + i);
        if ((field_x >= 0) && (field_x < FIELD_WIDTH) && (field_y >= 0) &&
            (field_y < FIELD_HEIGHT)) {
          field[field_y][field_x] = ((*figure).type + 1);
        }
      }
    }
  }
}