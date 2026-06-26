#include "../includes/test.h"

START_TEST(test_generate_next_figure)  // Следующая фигура в превью окне
{
  init_game();
  clear_field((*game).game_info.next, NEXT_FIELD_SIZE, NEXT_FIELD_SIZE);
  generate_next_figure();
  ck_assert_int_ge((*game).next_figure_data.type, FIGURE_I);
  ck_assert_int_le((*game).next_figure_data.type, FIGURE_L);
  bool has_preview_blocks = false;
  for (int i = 0; (i < NEXT_FIELD_SIZE); i++) {
    for (int j = 0; (j < NEXT_FIELD_SIZE); j++) {
      if ((*game).game_info.next[i][j] != 0) {
        has_preview_blocks = true;
        break;
      }
    }
  }
  ck_assert(has_preview_blocks);
  free_game();
}
END_TEST

START_TEST(
    test_generate_next_figure_null_game)  // Следующая фигура в не
                                          // инициализированной игре (не ломает)
{
  game = NULL;
  generate_next_figure();
}
END_TEST

START_TEST(
    test_spawn_new_figure_first_time)  // Следующая фигура после текущей фигуры
{
  init_game();
  (*game).current_state = SPAWNING;
  (*game).current_figure.type = 0;
  spawn_new_figure();
  ck_assert_int_ge((*game).current_figure.type, FIGURE_I);
  ck_assert_int_le((*game).current_figure.type, FIGURE_L);
  ck_assert_int_eq((*game).current_figure.x, FIELD_WIDTH / 2 - 2);
  ck_assert_int_eq((*game).current_figure.y, -3);
  ck_assert_int_ge((*game).next_figure_data.type, FIGURE_I);
  ck_assert_int_le((*game).next_figure_data.type, FIGURE_L);
  free_game();
}
END_TEST

START_TEST(
    test_spawn_new_figure_from_next)  // Текущая фигура, которая соответствует
                                      // предыдущей фигуре из окна превью
{
  init_game();
  init_figure(&(*game).next_figure_data, FIGURE_T);
  FigureType_t expected_type = (*game).next_figure_data.type;
  spawn_new_figure();
  ck_assert_int_eq((*game).current_figure.type, expected_type);
  ck_assert_int_eq((*game).current_figure.x, FIELD_WIDTH / 2 - 2);
  ck_assert_int_eq((*game).current_figure.y, -3);
  free_game();
}
END_TEST

START_TEST(
    test_spawn_new_figure_null_game)  // Текущая фигура в не инициализированной
                                      // игре (не ломает)
{
  game = NULL;
  spawn_new_figure();
}
END_TEST

Suite* generation_tests() {
  Suite* suite = suite_create("Generation Tests");
  TCase* tcase = tcase_create("Generation");

  tcase_add_test(tcase, test_generate_next_figure);
  tcase_add_test(tcase, test_generate_next_figure_null_game);
  tcase_add_test(tcase, test_spawn_new_figure_first_time);
  tcase_add_test(tcase, test_spawn_new_figure_from_next);
  tcase_add_test(tcase, test_spawn_new_figure_null_game);

  suite_add_tcase(suite, tcase);
  return suite;
}