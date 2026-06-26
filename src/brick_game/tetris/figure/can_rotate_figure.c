#include "../../../includes/tetris.h"

bool can_rotate_figure(const Figure_t* figure, int** field) {
  if (!figure || !field) {
    return false;
  }

  Figure_t temp_figure;
  copy_figure(figure, &temp_figure);
  rotate_figure(&temp_figure);

  return (!is_figure_colliding(&temp_figure, field, 0, 0));
}