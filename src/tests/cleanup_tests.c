#include "../includes/test.h"

START_TEST(
    test_free_game_null)  // Очистка не инициализированной игры (не ломается)
{
  game = NULL;
  free_game();
}
END_TEST

START_TEST(test_free_game_valid)  // Очистка инициализированной игры
{
  init_game();
  Game_t* old_game = game;
  (void)old_game;
  free_game();
  ck_assert_ptr_null(game);
}
END_TEST

Suite* cleanup_tests() {
  Suite* suite = suite_create("Cleanup Tests");
  TCase* tcase = tcase_create("Cleanup");

  tcase_add_test(tcase, test_free_game_null);
  tcase_add_test(tcase, test_free_game_valid);

  suite_add_tcase(suite, tcase);
  return suite;
}