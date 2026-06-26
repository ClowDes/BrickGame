#include "../../includes/tetris.h"
Game_t* game = NULL;
extern bool first_draw;

bool init_game() {
  if (game) {
    free_game();
  }
  game = calloc(1, sizeof(Game_t));
  if (!game) {
    return true;
  }
  srand(time(NULL));
  (*game).game_running = true;
  (*game).current_state = START_SCREEN;
  (*game).game_info.field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  (*game).game_info.next = create_field(NEXT_FIELD_SIZE, NEXT_FIELD_SIZE);
  if ((!(*game).game_info.field) || (!(*game).game_info.next)) {
    free_game();
    return true;
  }
  (*game).game_info.score = 0;
  (*game).game_info.high_score = load_high_score();
  (*game).game_info.level = 1;
  (*game).game_info.speed = 1;
  (*game).game_info.pause = 0;

  (*game).current_figure.type = 0;
  (*game).current_figure.x = 0;
  (*game).current_figure.y = 0;
  (*game).current_figure.rotation = 0;
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      (*game).current_figure.shape[i][j] = 0;
    }
  }
  (*game).next_figure_data.type = 0;
  (*game).next_figure_data.x = 0;
  (*game).next_figure_data.y = 0;
  (*game).next_figure_data.rotation = 0;
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      (*game).next_figure_data.shape[i][j] = 0;
    }
  }

  (*game).score_bonus.bonus_points = 0;
  (*game).score_bonus.show_bonus = false;
  gettimeofday(&(*game).score_bonus.bonus_time, NULL);
  (*game).is_new_record = false;

  gettimeofday(&(*game).last_fall_time, NULL);
  return false;
}