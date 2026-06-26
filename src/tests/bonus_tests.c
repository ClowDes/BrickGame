#include "../includes/test.h"

START_TEST(test_get_score_bonus)  // Получение бонуса
{
  init_game();
  get_score_bonus(500);
  ck_assert_int_eq((*game).score_bonus.bonus_points, 500);
  ck_assert((*game).score_bonus.show_bonus);
  free_game();
}
END_TEST

START_TEST(
    test_get_score_bonus_null_game)  // Получение бонуса в неинициализированной
                                     // игре (не ломает)
{
  game = NULL;
  get_score_bonus(100);
}
END_TEST

Suite* bonus_tests() {
  Suite* suite = suite_create("Bonus Tests");
  TCase* tcase = tcase_create("Bonus");

  tcase_add_test(tcase, test_get_score_bonus);
  tcase_add_test(tcase, test_get_score_bonus_null_game);

  suite_add_tcase(suite, tcase);
  return suite;
}