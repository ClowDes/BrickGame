#include "../../includes/tetris.h"

void free_field(int** field, int height) {
  if (!field) {
    return;
  }
  for (int i = 0; (i < height); i++) {
    if (field[i]) {
      free(field[i]);
    }
  }
  free(field);
}