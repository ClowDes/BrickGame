#include "../../../includes/tetris.h"

void generate_next_figure() {
  if (!game) {
    return;
  }

  FigureType_t next_type = get_random_figure();
  init_figure(&(*game).next_figure_data, next_type);
  clear_field((*game).game_info.next, NEXT_FIELD_SIZE, NEXT_FIELD_SIZE);

  for (int i = 0; (i < FIGURE_SIZE); i++)  // Размещение фигуры в центре превью
  {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      if ((*game).next_figure_data.shape[i][j] != 0) {
        (*game).game_info.next[i][j] = (*game).next_figure_data.type + 1;
      }
    }
  }
}