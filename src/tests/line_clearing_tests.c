#include "../includes/test.h"

START_TEST(test_clear_lines_no_full_lines)  // Поле с частично
                                            // инициализированными строками
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  for (int x = 0; (x < FIELD_WIDTH - 1); x++) {
    field[FIELD_HEIGHT - 1][x] = 1;
  }
  int lines_cleared = clear_lines(field);
  ck_assert_int_eq(lines_cleared, 0);
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_clear_lines_one_full_line)  // Падение блоков после очистки
                                            // одной полной строки
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  for (int x = 0; (x < FIELD_WIDTH); x++) {
    field[FIELD_HEIGHT - 1][x] = 1;
  }
  field[FIELD_HEIGHT - 2][0] = 1;
  field[FIELD_HEIGHT - 2][1] = 1;

  int lines_cleared = clear_lines(field);
  ck_assert_int_eq(lines_cleared, 1);
  ck_assert_int_eq(field[FIELD_HEIGHT - 1][0], 1);
  ck_assert_int_eq(field[FIELD_HEIGHT - 1][1], 1);
  for (int x = 2; (x < FIELD_WIDTH); x++) {
    ck_assert_int_eq(field[FIELD_HEIGHT - 1][x], 0);
  }
  for (int x = 0; (x < FIELD_WIDTH); x++) {
    ck_assert_int_eq(field[FIELD_HEIGHT - 2][x], 0);
  }
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_clear_lines_multiple_full_lines)  // Поле с инициализированными
                                                  // двумя строками
{
  int** field = create_field(FIELD_WIDTH, FIELD_HEIGHT);
  for (int x = 0; x < FIELD_WIDTH; x++) {
    field[FIELD_HEIGHT - 1][x] = 1;
    field[FIELD_HEIGHT - 2][x] = 1;
  }
  int lines_cleared = clear_lines(field);
  ck_assert_int_eq(lines_cleared, 2);
  for (int x = 0; x < FIELD_WIDTH; x++) {
    ck_assert_int_eq(field[FIELD_HEIGHT - 1][x], 0);
    ck_assert_int_eq(field[FIELD_HEIGHT - 2][x], 0);
  }
  free_field(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_clear_lines_null_field)  // Не инициализированное поле
{
  int lines_cleared = clear_lines(NULL);
  ck_assert_int_eq(lines_cleared, 0);
}
END_TEST

Suite* line_clearing_tests() {
  Suite* suite = suite_create("Line Clearing Tests");
  TCase* tcase = tcase_create("Line Clearing");

  tcase_add_test(tcase, test_clear_lines_no_full_lines);
  tcase_add_test(tcase, test_clear_lines_one_full_line);
  tcase_add_test(tcase, test_clear_lines_multiple_full_lines);
  tcase_add_test(tcase, test_clear_lines_null_field);

  suite_add_tcase(suite, tcase);
  return suite;
}