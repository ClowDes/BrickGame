#include "../../includes/cli.h"

void draw_info() {
  if (!game) {
    return;
  }
  int info_x = ((FIELD_WIDTH * 2) + 4);
  int info_y = 2;
  int color = 1;
  const char* state_text;
  GameInfo_t info = (*game).game_info;

  bool show_preview = (((*game).current_state != START_SCREEN) &&
                       !((*game).current_state == GAME_OVER &&
                         (*game).current_figure.type == 0));
  if (info.next && show_preview) {
    draw_field(info.next, info_x, 1, NEXT_FIELD_SIZE, NEXT_FIELD_SIZE);
  } else if (info.next) {
    int** empty_field = create_field(NEXT_FIELD_SIZE, NEXT_FIELD_SIZE);
    if (empty_field) {
      draw_field(empty_field, info_x, 1, NEXT_FIELD_SIZE, NEXT_FIELD_SIZE);
      free_field(empty_field, NEXT_FIELD_SIZE);
    }
  }

  switch ((*game).current_state) {
    case START_SCREEN:
      state_text = "Press ENTER to start";
      color = 2;
      break;

    case MOVING:
      state_text = "Playing...";
      color = 5;
      break;

    case PAUSE_STATE:
      state_text = "Paused...";
      color = 3;
      break;

    case GAME_OVER:
      state_text = "Game Over";
      color = 4;
      break;

    default:
      state_text = "";
      break;
  }
  mvprintw(info_y + 4, info_x, "                    ");
  if (has_colors()) {
    attron(COLOR_PAIR(color));
  }
  mvprintw(info_y + 4, info_x, "%s", state_text);
  if (has_colors()) {
    attroff(COLOR_PAIR(color));
  }
  if ((*game).current_state == GAME_OVER) {
    if (has_colors()) {
      attron(COLOR_PAIR(2));
    }
    mvprintw(info_y + 5, info_x, "Press ENTER to restart");
    if (has_colors()) {
      attroff(COLOR_PAIR(2));
    }
  } else {
    mvprintw(info_y + 5, info_x, "                      ");
  }
  if ((*game).score_bonus.show_bonus) {
    if (has_colors()) {
      attron(COLOR_PAIR(5));
    }
    mvprintw(info_y + 7, info_x, "Score: %d (+%d)", info.score,
             (*game).score_bonus.bonus_points);
    if (has_colors()) {
      attroff(COLOR_PAIR(5));
    }
  } else {
    mvprintw(info_y + 7, info_x, "Score: %d        ", info.score);
  }
  if (((*game).current_state == GAME_OVER) && (*game).is_new_record) {
    if (has_colors()) {
      attron(COLOR_PAIR(5));
    }
    mvprintw(info_y + 8, info_x, "High Score: %d", info.high_score);
    if (has_colors()) {
      attroff(COLOR_PAIR(5));
    }
  } else {
    mvprintw(info_y + 8, info_x, "High Score: %d", info.high_score);
  }
  if (info.level < 10) {
    int next_level_score = (info.level * 600);
    int points_needed = (next_level_score - info.score);
    if (points_needed < 0) {
      points_needed = 0;
    }
    mvprintw(info_y + 9, info_x, "Level: %d (%d) ", info.level, points_needed);
  } else {
    mvprintw(info_y + 9, info_x, "Level: %d (MAX)", info.level);
  }
  int fall_delay = get_fall_delay();
  mvprintw(info_y + 10, info_x, "Speed: %d (%dms) ", info.speed, fall_delay);
}