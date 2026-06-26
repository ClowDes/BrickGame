#include "../../includes/cli.h"
KeyTracker_t key_tracker = {0};

void init_key_tracker() {
  key_tracker.left_pressed = false;
  key_tracker.right_pressed = false;
  key_tracker.down_pressed = false;
  key_tracker.action_pressed = false;
  key_tracker.movement_delay_ms = 120;
  key_tracker.fall_delay_ms = 50;

  gettimeofday(&key_tracker.last_movement_time, NULL);
  gettimeofday(&key_tracker.last_fall_time, NULL);
  gettimeofday(&key_tracker.last_action_time, NULL);
}