#include "../../includes/cli.h"

int key_to_action(int key) {
  switch (key) {
    case '\n':
    case '\r':
    case KEY_ENTER:
      return Start;

    case 'p':
    case 'P':
      return Pause;

    case 27:
      return Terminate;

    case 'a':
    case 'A':
    case KEY_LEFT:
      return Left;

    case 'd':
    case 'D':
    case KEY_RIGHT:
      return Right;

    case 's':
    case 'S':
    case KEY_DOWN:
      return Down;

    case 'r':
    case 'R':
    case ' ':
      return Action;

    default:
      return -1;
  }
}