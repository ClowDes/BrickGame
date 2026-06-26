#include "../../includes/tetris.h"

int load_high_score() {
  FILE* file = fopen("high_score.txt", "r");
  if (!file) {
    return 0;
  }

  int high_score = 0;
  if (fscanf(file, "%d", &high_score) != 1) {
    high_score = 0;
  }

  fclose(file);
  return high_score;
}