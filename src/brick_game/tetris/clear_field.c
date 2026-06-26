#include "../../includes/tetris.h"

void clear_field(int** field, int width, int height) {
  if (!field) {
    return;
  }
  for (int i = 0; (i < height); i++) {
    for (int j = 0; (j < width); j++) {
      field[i][j] = 0;
    }
  }
}