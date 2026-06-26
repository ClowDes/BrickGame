#ifndef CLI_H

#include <ncurses.h>
#include <sys/select.h>

#include "tetris.h"

#define CLI_H
#define INFO_PANEL_WIDTH 20
#define BORDER_WIDTH 1
#define TOTAL_WIDTH (FIELD_WIDTH * 2 + INFO_PANEL_WIDTH + 4 * BORDER_WIDTH)
#define TOTAL_HEIGHT (FIELD_HEIGHT + 2 * BORDER_WIDTH)
#define MAX_KEYS_PER_FRAME 10

typedef struct {
  bool left_pressed;
  bool right_pressed;
  bool down_pressed;
  bool action_pressed;
  struct timeval last_movement_time;
  struct timeval last_fall_time;
  struct timeval last_action_time;
  int movement_delay_ms;
  int fall_delay_ms;
} KeyTracker_t;

extern KeyTracker_t key_tracker;
extern int** cached_display_field;

void init_gui();
void free_gui();
void draw_game();
void cleanup_draw_cache();
void draw_field(int** field, int start_x, int start_y, int width, int height);
void draw_info();

int key_to_action(int key);
void init_key_tracker();
void update_key_states();
void process_held_keys();

#endif