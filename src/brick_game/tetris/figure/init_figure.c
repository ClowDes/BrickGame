#include "../../../includes/tetris.h"

void init_figure(Figure_t* figure, FigureType_t type) {
  if (!figure) {
    return;
  }

  (*figure).type = type;
  (*figure).x = (FIELD_WIDTH / 2 - 2);
  (*figure).y = -3;
  (*figure).rotation = 0;

  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      (*figure).shape[i][j] = figures[type][0][i][j];
    }
  }
}