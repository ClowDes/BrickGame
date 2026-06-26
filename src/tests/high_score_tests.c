#include "../includes/test.h"

START_TEST(test_save_and_load_high_score)  // Сохранить и загрузить рекорд
{
  int test_score = 12345;
  save_high_score(test_score);
  int loaded_score = load_high_score();
  ck_assert_int_eq(loaded_score, test_score);
  remove("high_score.txt");
}
END_TEST

START_TEST(
    test_load_high_score_no_file)  // Сохранить рекорд в несуществующий файл
{
  remove("high_score.txt");
  int score = load_high_score();
  ck_assert_int_eq(score, 0);
}
END_TEST

Suite* high_score_tests() {
  Suite* suite = suite_create("High Score Tests");
  TCase* tcase = tcase_create("High Score");

  tcase_add_test(tcase, test_save_and_load_high_score);
  tcase_add_test(tcase, test_load_high_score_no_file);

  suite_add_tcase(suite, tcase);
  return suite;
}