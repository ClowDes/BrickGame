#include "../../includes/tetris.h"

int** create_field(int width, int height) {
  if ((!width) || (!height)) {
    return NULL;
  }
  int** field = calloc(height, sizeof(int*));
  if (!field) {
    return NULL;
  }
  for (int i = 0; (i < height); i++) {
    field[i] = calloc(width, sizeof(int));
    if (!field[i]) {
      for (int j = 0; (j < i); j++) {
        free(field[j]);
      }
      free(field);
      return NULL;
    }
  }
  clear_field(field, width, height);
  return field;
}