#include "../../includes/cli.h"

void update_key_states() {
  int key;
  bool current_keys[4] = {false, false, false,
                          false};  // Влево, вправо, вниз, вращение
  int keys_processed = 0;
  timeout(0);

  while (((key = getch()) != ERR) &&
         (keys_processed < MAX_KEYS_PER_FRAME))  // Чтение клавиш из буфера
  {
    keys_processed++;
    UserAction_t action = key_to_action(key);
    switch (action) {
      case Left:
        current_keys[0] = true;
        break;

      case Right:
        current_keys[1] = true;
        break;

      case Down:
        current_keys[2] = true;
        break;

      case Action:
        current_keys[3] = true;
        break;

      case Pause:
        userInput(Pause, false);
        break;

      case Terminate:
        userInput(Terminate, false);
        if (!(*game).game_running) {
          return;
        }
        break;

      case Start:
        userInput(Start, false);
        break;

      default:
        keys_processed--;
        break;
    }
    if (!(*game).game_running) {
      return;
    }
  }

  if (!keys_processed)  // Если никаких клавиш не поступило, значит все
                        // отпущены, а иначе обновляем состояния только если
                        // клавиши реально нажаты
  {
    key_tracker.left_pressed = false;
    key_tracker.right_pressed = false;
    key_tracker.down_pressed = false;
    key_tracker.action_pressed = false;
  } else {
    key_tracker.left_pressed = current_keys[0];
    key_tracker.right_pressed = current_keys[1];
    key_tracker.down_pressed = current_keys[2];
    key_tracker.action_pressed = current_keys[3];
  }
  timeout(1);
}