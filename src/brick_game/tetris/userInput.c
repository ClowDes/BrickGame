#include "../../includes/tetris.h"

void userInput(UserAction_t action, bool hold) {
  if (!game) {
    return;
  }
  (void)hold;
  if (action == Terminate) {
    (*game).current_state = EXIT_STATE;
    (*game).game_running = false;
    return;
  }

  switch ((*game).current_state) {
    case START_SCREEN:
      if (action == Start) {
        (*game).current_state = SPAWNING;
      }
      break;

    case MOVING:
      switch (action) {
        case Pause:
          (*game).current_state = PAUSE_STATE;
          (*game).game_info.pause = 1;
          break;

        case Left:
          if (!is_figure_colliding(&(*game).current_figure,
                                   (*game).game_info.field, -1, 0)) {
            move_figure(&(*game).current_figure, -1, 0);
          }
          break;

        case Right:
          if (!is_figure_colliding(&(*game).current_figure,
                                   (*game).game_info.field, 1, 0)) {
            move_figure(&(*game).current_figure, 1, 0);
          }
          break;

        case Down:
          if (!is_figure_colliding(&(*game).current_figure,
                                   (*game).game_info.field, 0, 1)) {
            move_figure(&(*game).current_figure, 0, 1);
            (*game).game_info.score += 1;
            update_level();
            if ((*game).game_info.score > (*game).game_info.high_score) {
              (*game).game_info.high_score = (*game).game_info.score;
              (*game).is_new_record = true;
              save_high_score((*game).game_info.high_score);
            }
          } else {
            if (is_figure_at_top()) {
              place_figure_on_field(&(*game).current_figure,
                                    (*game).game_info.field);
              (*game).current_state = GAME_OVER;
            } else {
              (*game).current_state = SHIFTING;
            }
          }
          break;

        case Action:
          if (can_rotate_figure(&(*game).current_figure,
                                (*game).game_info.field)) {
            rotate_figure(&(*game).current_figure);
          }
          break;

        default:
          break;
      }
      break;

    case PAUSE_STATE:
      if (action == Pause) {
        (*game).current_state = MOVING;
        (*game).game_info.pause = 0;
      }
      break;

    case GAME_OVER:
      if (action == Start) {
        init_game();
        (*game).current_state = SPAWNING;
      }
      break;

    default:
      break;
  }
}