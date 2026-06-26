#include "../../../includes/tetris.h"

void copy_figure(const Figure_t* src, Figure_t* dest) {
  if (!src || !dest) {
    return;
  }

  (*dest).type = (*src).type;
  (*dest).x = (*src).x;
  (*dest).y = (*src).y;
  (*dest).rotation = (*src).rotation;

  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      (*dest).shape[i][j] = (*src).shape[i][j];
    }
  }
}