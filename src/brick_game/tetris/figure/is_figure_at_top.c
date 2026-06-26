#include "../../../includes/tetris.h"

bool is_figure_at_top() {
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      if ((*game).current_figure.shape[i][j] != 0) {
        int field_y = ((*game).current_figure.y + i);
        if (field_y <= 0) {
          return true;
        }  // Фигура касается верхней границы игрового поля
      }
    }
  }
  return false;
}