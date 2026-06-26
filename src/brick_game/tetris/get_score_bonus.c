#include "../../includes/tetris.h"

void get_score_bonus(int bonus_points) {
  if (!game) {
    return;
  }

  (*game).score_bonus.bonus_points = bonus_points;
  (*game).score_bonus.show_bonus = true;
  gettimeofday(&(*game).score_bonus.bonus_time, NULL);
}