#include "../../../includes/tetris.h"

void spawn_new_figure() {
  if (!game) {
    return;
  }

  // Первую фигуру генерируем случайной, а иначе используем фигуру из превью
  if (((*game).current_state == SPAWNING) &&
      ((*game).current_figure.type == 0)) {
    FigureType_t first_type = get_random_figure();
    init_figure(&(*game).current_figure, first_type);
    generate_next_figure();
  } else {
    copy_figure(&(*game).next_figure_data, &(*game).current_figure);
    (*game).current_figure.x = (FIELD_WIDTH / 2 - 2);
    (*game).current_figure.y = -3;
    generate_next_figure();
  }
}