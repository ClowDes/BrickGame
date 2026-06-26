#include "../../../includes/tetris.h"

void rotate_figure(Figure_t* figure) {
  if (!figure) {
    return;
  }

  int new_rotation = (((*figure).rotation + 1) % 4);
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      (*figure).shape[i][j] = figures[(*figure).type][new_rotation][i][j];
    }
  }

  (*figure).rotation = new_rotation;
}