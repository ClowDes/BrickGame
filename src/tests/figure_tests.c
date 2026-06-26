#include "../includes/test.h"

START_TEST(test_init_figure_valid)  // Инициализированная фигура
{
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  ck_assert_int_eq(figure.type, FIGURE_I);
  ck_assert_int_eq(figure.x, FIELD_WIDTH / 2 - 2);
  ck_assert_int_eq(figure.y, -3);
  ck_assert_int_eq(figure.rotation, 0);
  bool has_blocks = false;
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      if (figure.shape[i][j] != 0) {
        has_blocks = true;
        break;
      }
    }
  }
  ck_assert(has_blocks);
}
END_TEST

START_TEST(test_init_figure_null)  // Не инициализированная NULL фигура
{
  init_figure(NULL, FIGURE_I);
}
END_TEST

START_TEST(test_copy_figure_valid)  // Скопированная фигура
{
  Figure_t src, dest;
  init_figure(&src, FIGURE_T);
  src.x = 5;
  src.y = 10;
  src.rotation = 2;
  copy_figure(&src, &dest);
  ck_assert_int_eq(dest.type, src.type);
  ck_assert_int_eq(dest.x, src.x);
  ck_assert_int_eq(dest.y, src.y);
  ck_assert_int_eq(dest.rotation, src.rotation);
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      ck_assert_int_eq(dest.shape[i][j], src.shape[i][j]);
    }
  }
}
END_TEST

START_TEST(test_copy_figure_null)  // Скопированная NULL фигура (не ломает)
{
  Figure_t figure;
  copy_figure(NULL, &figure);
  copy_figure(&figure, NULL);
  copy_figure(NULL, NULL);
}
END_TEST

START_TEST(test_move_figure_valid)  // Перемещённая фигура
{
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  int original_x = figure.x;
  int original_y = figure.y;
  move_figure(&figure, 2, 3);
  ck_assert_int_eq(figure.x, original_x + 2);
  ck_assert_int_eq(figure.y, original_y + 3);
}
END_TEST

START_TEST(test_move_figure_null)  // Перемещённая NULL фигура (не ломает)
{
  move_figure(NULL, 1, 1);
}
END_TEST

START_TEST(test_rotate_figure_valid)  // Вращение фигуры
{
  Figure_t figure;
  init_figure(&figure, FIGURE_T);
  int original_rotation = figure.rotation;
  rotate_figure(&figure);
  ck_assert_int_eq(figure.rotation, (original_rotation + 1) % 4);
}
END_TEST

START_TEST(test_rotate_figure_wrap_around)  // Повёрнутая вокруг фигура
{
  Figure_t figure;
  init_figure(&figure, FIGURE_T);
  figure.rotation = 3;
  rotate_figure(&figure);
  ck_assert_int_eq(figure.rotation, 0);
}
END_TEST

START_TEST(test_rotate_figure_null)  // Вращение NULL фигуры (не ломает)
{
  rotate_figure(NULL);
}
END_TEST

START_TEST(test_get_random_figure)  // Получение разных фигур
{
  FigureType_t type = get_random_figure();
  ck_assert_int_ge(type, FIGURE_I);
  ck_assert_int_le(type, FIGURE_L);
}
END_TEST

Suite* figure_tests() {
  Suite* suite = suite_create("Figure Tests");
  TCase* tcase = tcase_create("Figure");

  tcase_add_test(tcase, test_init_figure_valid);
  tcase_add_test(tcase, test_init_figure_null);
  tcase_add_test(tcase, test_copy_figure_valid);
  tcase_add_test(tcase, test_copy_figure_null);
  tcase_add_test(tcase, test_move_figure_valid);
  tcase_add_test(tcase, test_move_figure_null);
  tcase_add_test(tcase, test_rotate_figure_valid);
  tcase_add_test(tcase, test_rotate_figure_wrap_around);
  tcase_add_test(tcase, test_rotate_figure_null);
  tcase_add_test(tcase, test_get_random_figure);

  suite_add_tcase(suite, tcase);
  return suite;
}