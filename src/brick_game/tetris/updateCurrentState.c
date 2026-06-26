#include "../../includes/tetris.h"

GameInfo_t updateCurrentState() {
  if (!game) {
    GameInfo_t empty_info = {0};
    return empty_info;
  }

  if ((*game).score_bonus.show_bonus) {
    struct timeval current_time;
    gettimeofday(&current_time, NULL);
    if (get_time_diff_ms((*game).score_bonus.bonus_time, current_time) >=
        SCORE_BONUS_TIME) {
      (*game).score_bonus.show_bonus = false;
    }
  }

  switch ((*game).current_state) {
    case START_SCREEN:
      break;

    case SPAWNING:
      spawn_new_figure();
      (*game).current_state = MOVING;
      gettimeofday(&(*game).last_fall_time, NULL);
      break;

    case MOVING: {
      struct timeval current_time;
      gettimeofday(&current_time, NULL);

      int fall_delay = get_fall_delay();
      if (get_time_diff_ms((*game).last_fall_time, current_time) >=
          fall_delay) {
        if (!is_figure_colliding(&(*game).current_figure,
                                 (*game).game_info.field, 0, 1)) {
          move_figure(&(*game).current_figure, 0, 1);
          (*game).last_fall_time = current_time;
        } else {
          if (is_figure_at_top()) {
            place_figure_on_field(&(*game).current_figure,
                                  (*game).game_info.field);
            (*game).current_state = GAME_OVER;
          } else {
            (*game).current_state = SHIFTING;
          }
        }
      }
    } break;

    case SHIFTING: {
      place_figure_on_field(&(*game).current_figure, (*game).game_info.field);
      int lines_cleared = clear_lines((*game).game_info.field);
      if (lines_cleared > 0) {
        int score_bonus = calculate_score(lines_cleared);
        (*game).game_info.score += score_bonus;
        get_score_bonus(score_bonus);
        if ((*game).game_info.score >
            (*game).game_info.high_score)  // Обновляю рекорд
        {
          (*game).game_info.high_score = (*game).game_info.score;
          (*game).is_new_record = true;
          save_high_score((*game).game_info.high_score);
        }
        update_level();  // Обновляю уровень и скорость
      }
      (*game).current_state = SPAWNING;
    } break;

    case PAUSE_STATE:
      break;

    case GAME_OVER:
      break;

    case EXIT_STATE:
      (*game).game_running = false;
      break;
  }
  return (*game).game_info;
}