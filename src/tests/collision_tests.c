#include "../includes/test.h"

START_TEST(test_is_figure_colliding_no_collision)  // Без столкновения
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  figure.x = 3;
  figure.y = 10;
  bool collision = is_figure_colliding(&figure, field, 0, 0);
  ck_assert(!collision);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_is_figure_colliding_left_boundary)  // Столкновение с левой
                                                    // границей поля
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  figure.x = 0;
  figure.y = 10;
  bool collision = is_figure_colliding(&figure, field, -1, 0);
  ck_assert(collision);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_is_figure_colliding_right_boundary)  // Столкновение с правой
                                                     // границей поля
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  figure.x = FIELD_WIDTH - 1;
  figure.y = 10;
  bool collision = is_figure_colliding(&figure, field, 1, 0);
  ck_assert(collision);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_is_figure_colliding_bottom_boundary)  // Столкновение с нижней
                                                      // границей поля
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  figure.x = 3;
  figure.y = FIELD_HEIGHT - 1;
  bool collision = is_figure_colliding(&figure, field, 0, 1);
  ck_assert(collision);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(
    test_is_figure_colliding_with_blocks)  // Столкновение с блоком на поле
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  figure.x = 3;
  figure.y = 10;
  field[12][3] = 1;
  bool collision = is_figure_colliding(&figure, field, 0, 1);
  ck_assert(collision);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(
    test_is_figure_colliding_null_parameters)  // Столкновение с NULL фигурой и
                                               // полем (не ломает)
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  bool collision = is_figure_colliding(NULL, field, 0, 0);
  ck_assert(collision);
  collision = is_figure_colliding(&figure, NULL, 0, 0);
  ck_assert(collision);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_can_rotate_figure_valid)  // Возможность вращения фигуры на
                                          // текущей позиции
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_T);
  figure.x = 3;
  figure.y = 10;
  bool can_rotate = can_rotate_figure(&figure, field);
  ck_assert(can_rotate);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_can_rotate_figure_blocked)  // Не возможно вращение фигуры на
                                            // текущей позиции из-за
                                            // столкновения с другими блоками
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_T);
  figure.x = 0;
  figure.y = 10;
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      int field_x = figure.x + j;
      int field_y = figure.y + i;
      if ((field_x >= 0) && (field_x < FIELD_WIDTH) &&
          (field_y < FIELD_HEIGHT)) {
        field[field_y][field_x] = 1;
      }
    }
  }
  bool can_rotate = can_rotate_figure(&figure, field);
  ck_assert(!can_rotate);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(
    test_can_rotate_figure_null_parameters)  // Не возможно вращение NULL фигуры
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_T);
  bool can_rotate = can_rotate_figure(NULL, field);
  ck_assert(!can_rotate);
  can_rotate = can_rotate_figure(&figure, NULL);
  ck_assert(!can_rotate);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

Suite* collision_tests() {
  Suite* suite = suite_create("Collision Tests");
  TCase* tcase = tcase_create("Collision");

  tcase_add_test(tcase, test_is_figure_colliding_no_collision);
  tcase_add_test(tcase, test_is_figure_colliding_left_boundary);
  tcase_add_test(tcase, test_is_figure_colliding_right_boundary);
  tcase_add_test(tcase, test_is_figure_colliding_bottom_boundary);
  tcase_add_test(tcase, test_is_figure_colliding_with_blocks);
  tcase_add_test(tcase, test_is_figure_colliding_null_parameters);
  tcase_add_test(tcase, test_can_rotate_figure_valid);
  tcase_add_test(tcase, test_can_rotate_figure_blocked);
  tcase_add_test(tcase, test_can_rotate_figure_null_parameters);

  suite_add_tcase(suite, tcase);
  return suite;
}