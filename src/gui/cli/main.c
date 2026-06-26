#include "../../includes/cli.h"
#include "../../includes/tetris.h"

int main() {
  if (init_game()) {
    puts("Game is not initialized");
    return true;
  }
  init_gui();
  init_key_tracker();
  timeout(1);

  while ((*game).game_running) {
    update_key_states();
    if (!(*game).game_running) {
      break;
    }
    process_held_keys();
    updateCurrentState();
    if (!(*game).game_running) {
      break;
    }
    draw_game();
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 33333;
    select(0, NULL, NULL, NULL, &tv);
  }

  free_gui();
  cleanup_draw_cache();
  free_game();
  return false;
}