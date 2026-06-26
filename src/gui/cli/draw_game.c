#include "../../includes/cli.h"
static bool first_draw = true;
int** cached_display_field = NULL;

void draw_game() {
  if (!game) {
    return;
  }
  if (first_draw) {
    clear();
    first_draw = false;
  }

  if (!cached_display_field) {
    cached_display_field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
    if (!cached_display_field) {
      return;
    }
  }
  clear_field(cached_display_field, FIELD_WIDTH, FIELD_HEIGHT);
  for (int y = 0; (y < FIELD_HEIGHT); y++) {
    for (int x = 0; (x < FIELD_WIDTH); x++) {
      cached_display_field[y][x] = (*game).game_info.field[y][x];
    }
  }

  if (((*game).current_state == MOVING) ||
      ((*game).current_state == PAUSE_STATE)) {
    for (int i = 0; (i < FIGURE_SIZE); i++) {
      for (int j = 0; (j < FIGURE_SIZE); j++) {
        if ((*game).current_figure.shape[i][j] != 0) {
          int field_x = ((*game).current_figure.x + j);
          int field_y = ((*game).current_figure.y + i);

          if ((field_x >= 0) && (field_x < FIELD_WIDTH) && (field_y >= 0) &&
              (field_y < FIELD_HEIGHT)) {
            cached_display_field[field_y][field_x] =
                (*game).current_figure.type + 1;
          }
        }
      }
    }
  }

  draw_field(cached_display_field, 2, 1, FIELD_WIDTH, FIELD_HEIGHT);
  draw_info();
  refresh();
}