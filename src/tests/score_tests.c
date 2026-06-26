#include "../includes/test.h"

START_TEST(test_calculate_score_one_line)  // Очки за одну полную строку
{
  int score = calculate_score(1);
  ck_assert_int_eq(score, 100);
}
END_TEST

START_TEST(test_calculate_score_two_lines)  // Очки за две полные строки
{
  int score = calculate_score(2);
  ck_assert_int_eq(score, 300);
}
END_TEST

START_TEST(test_calculate_score_three_lines)  // Очки за три полные строки
{
  int score = calculate_score(3);
  ck_assert_int_eq(score, 700);
}
END_TEST

START_TEST(test_calculate_score_four_lines)  // Очки за четыре полные строки
{
  int score = calculate_score(4);
  ck_assert_int_eq(score, 1500);
}
END_TEST

START_TEST(test_calculate_score_invalid)  // Очки за другое (неверное)
                                          // количество полных строк
{
  int score = calculate_score(0);
  ck_assert_int_eq(score, 0);

  score = calculate_score(5);
  ck_assert_int_eq(score, 0);

  score = calculate_score(-1);
  ck_assert_int_eq(score, 0);
}
END_TEST

Suite* score_tests() {
  Suite* suite = suite_create("Score Tests");
  TCase* tcase = tcase_create("Score");

  tcase_add_test(tcase, test_calculate_score_one_line);
  tcase_add_test(tcase, test_calculate_score_two_lines);
  tcase_add_test(tcase, test_calculate_score_three_lines);
  tcase_add_test(tcase, test_calculate_score_four_lines);
  tcase_add_test(tcase, test_calculate_score_invalid);

  suite_add_tcase(suite, tcase);
  return suite;
}