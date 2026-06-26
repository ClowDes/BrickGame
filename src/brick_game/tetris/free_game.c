#include "../../includes/tetris.h"

void free_game() {
  if (!game) {
    return;
  }
  if ((*game).game_info.field) {
    free_field((*game).game_info.field, FIELD_HEIGHT);
  }
  if ((*game).game_info.next) {
    free_field((*game).game_info.next, NEXT_FIELD_SIZE);
  }
  free(game);
  game = NULL;
}