#include "../includes/test.h"

START_TEST(test_is_figure_at_top_true)  // Фигура касается верхней границы поля
{
  init_game();
  (*game).current_figure.y = -1;
  (*game).current_figure.shape[1][1] = 1;
  bool at_top = is_figure_at_top();
  ck_assert(at_top);
  free_game();
}
END_TEST

START_TEST(
    test_is_figure_at_top_false)  // Фигура не касается верхней границы поля
{
  init_game();
  (*game).current_figure.y = 5;
  (*game).current_figure.shape[1][1] = 1;
  bool at_top = is_figure_at_top();
  ck_assert(!at_top);
  free_game();
}
END_TEST

Suite* figure_detection_tests() {
  Suite* suite = suite_create("Figure Detection Tests");
  TCase* tcase = tcase_create("Figure Detection");

  tcase_add_test(tcase, test_is_figure_at_top_true);
  tcase_add_test(tcase, test_is_figure_at_top_false);

  suite_add_tcase(suite, tcase);
  return suite;
}