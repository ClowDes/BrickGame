#include "../includes/test.h"

START_TEST(test_place_figure_on_field)  // Размещение фигуры на поле
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  figure.x = 3;
  figure.y = 15;
  place_figure_on_field(&figure, field);
  bool figure_placed = false;
  for (int i = 0; (i < FIGURE_SIZE); i++) {
    for (int j = 0; (j < FIGURE_SIZE); j++) {
      if (figure.shape[i][j] != 0) {
        int field_x = (figure.x + j);
        int field_y = (figure.y + i);
        if ((field_x >= 0) && (field_x < FIELD_WIDTH) &&
            (field_y < FIELD_HEIGHT)) {
          ck_assert_int_eq(field[field_y][field_x], figure.type + 1);
          figure_placed = true;
        }
      }
    }
  }
  ck_assert(figure_placed);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(
    test_place_figure_on_field_null_parameters)  // Размещение NULL фигуры на
                                                 // NULL поле (не ломает)
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  Figure_t figure;
  init_figure(&figure, FIGURE_I);
  place_figure_on_field(NULL, field);
  place_figure_on_field(&figure, NULL);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

Suite* placement_tests() {
  Suite* suite = suite_create("Placement Tests");
  TCase* tcase = tcase_create("Placement");

  tcase_add_test(tcase, test_place_figure_on_field);
  tcase_add_test(tcase, test_place_figure_on_field_null_parameters);

  suite_add_tcase(suite, tcase);
  return suite;
}