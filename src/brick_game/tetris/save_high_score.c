#include "../../includes/tetris.h"

void save_high_score(int score) {
  FILE* file = fopen("high_score.txt", "w");
  if (!file) {
    return;
  }

  fprintf(file, "%d", score);
  fclose(file);
}