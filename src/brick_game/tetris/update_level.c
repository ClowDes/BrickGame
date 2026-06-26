#include "../../includes/tetris.h"

void update_level() {
  if (!game) {
    return;
  }

  int new_level = ((*game).game_info.score / 600) + 1;
  if (new_level > 10) {
    new_level = 10;
  }

  if (new_level != (*game).game_info.level) {
    (*game).game_info.level = new_level;
    (*game).game_info.speed = new_level;
  }
}