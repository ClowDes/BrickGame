#include "../../../includes/tetris.h"

void move_figure(Figure_t* figure, int dx, int dy) {
  if (!figure) {
    return;
  }

  (*figure).x += dx;
  (*figure).y += dy;
}