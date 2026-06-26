#include "../../includes/cli.h"

void process_held_keys() {
  if ((!game) || ((*game).current_state != MOVING)) {
    return;
  }
  struct timeval current_time;
  gettimeofday(&current_time, NULL);

  if (key_tracker.action_pressed)  // Обработка зажатого вращения (однократное
                                   // действие)
  {
    if (get_time_diff_ms(key_tracker.last_action_time, current_time) >= 200) {
      if (can_rotate_figure(&(*game).current_figure, (*game).game_info.field)) {
        rotate_figure(&(*game).current_figure);
      }
      key_tracker.last_action_time = current_time;
    }
  }

  bool can_move_horizontal =
      get_time_diff_ms(key_tracker.last_movement_time, current_time) >=
      key_tracker.movement_delay_ms;
  if (can_move_horizontal)  // Обработка зажатого движения влево/вправо
  {
    if (key_tracker.left_pressed && !key_tracker.right_pressed) {
      if (!is_figure_colliding(&(*game).current_figure, (*game).game_info.field,
                               -1, 0)) {
        move_figure(&(*game).current_figure, -1, 0);
        key_tracker.last_movement_time = current_time;
      }
    } else if (key_tracker.right_pressed && !key_tracker.left_pressed) {
      if (!is_figure_colliding(&(*game).current_figure, (*game).game_info.field,
                               1, 0)) {
        move_figure(&(*game).current_figure, 1, 0);
        key_tracker.last_movement_time = current_time;
      }
    }
  }

  if (key_tracker.down_pressed)  // Обработка зажатого движения вниз (ускоренное
                                 // падение)
  {
    if (get_time_diff_ms(key_tracker.last_fall_time, current_time) >=
        key_tracker.fall_delay_ms) {
      if (!is_figure_colliding(&(*game).current_figure, (*game).game_info.field,
                               0, 1)) {
        move_figure(&(*game).current_figure, 0, 1);
        (*game).game_info.score += 1;
        update_level();
        if ((*game).game_info.score > (*game).game_info.high_score) {
          (*game).game_info.high_score = (*game).game_info.score;
          (*game).is_new_record = true;
          save_high_score((*game).game_info.high_score);
        }
        key_tracker.last_fall_time = current_time;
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
  }
}