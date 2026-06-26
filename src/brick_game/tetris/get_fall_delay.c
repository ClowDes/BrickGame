#include "../../includes/tetris.h"

int get_fall_delay() {
  if (!game) {
    return 1000;
  }
  int level = (*game).game_info.level;
  if (level >= 1 && level <= 10) {
    int delays[] = {1000, 800, 650, 520, 420, 340, 270, 220, 180, 100};
    return delays[level - 1];
  }

  return 100;
}