#include "../includes/test.h"

START_TEST(test_create_field_valid)  // Инициализированное поле
{
  int** field = create_field(10, 20);
  ck_assert_ptr_nonnull(field);
  for (int i = 0; (i < 20); i++) {
    for (int j = 0; (j < 10); j++) {
      ck_assert_int_eq(field[i][j], 0);
    }
  }
  free_field(field, 20);
}
END_TEST

START_TEST(test_create_field_invalid)  // Не инициализированное поле
{
  int** field = create_field(0, 0);
  ck_assert_ptr_null(field);
}
END_TEST

START_TEST(test_clear_field)  // Очищенное поле
{
  int** field = create_field(5, 5);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      field[i][j] = 1;
    }
  }
  clear_field(field, 5, 5);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      ck_assert_int_eq(field[i][j], 0);
    }
  }
  free_field(field, 5);
}
END_TEST

START_TEST(test_clear_field_null)  // Очищенное NULL поле
{
  clear_field(NULL, 5, 5);
}
END_TEST

START_TEST(
    test_create_field_memory_allocation_failure)  // Не инициализированное поле
                                                  // из-за нехватки выделения
                                                  // памяти
{
  size_t huge_size = SIZE_MAX / 2;
  int** field = create_field(huge_size, 1000);
  ck_assert_ptr_null(field);
}
END_TEST

Suite* field_tests() {
  Suite* suite = suite_create("Field Tests");
  TCase* tcase = tcase_create("Field");

  tcase_add_test(tcase, test_create_field_valid);
  tcase_add_test(tcase, test_create_field_invalid);
  tcase_add_test(tcase, test_clear_field);
  tcase_add_test(tcase, test_clear_field_null);
  tcase_add_test(tcase, test_create_field_memory_allocation_failure);

  suite_add_tcase(suite, tcase);
  return suite;
}