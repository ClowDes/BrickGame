#include "../includes/test.h"

START_TEST(test_update_level_initial)  // Инициализация уровня
{
  init_game();
  (*game).game_info.score = 0;
  update_level();
  ck_assert_int_eq((*game).game_info.level, 1);
  ck_assert_int_eq((*game).game_info.speed, 1);
  free_game();
}
END_TEST

START_TEST(
    test_update_level_progression)  // Увеличение уровня после достижения очков
{
  init_game();
  (*game).game_info.score = 600;
  update_level();
  ck_assert_int_eq((*game).game_info.level, 2);
  ck_assert_int_eq((*game).game_info.speed, 2);
  free_game();
}
END_TEST

START_TEST(test_update_level_max_level)  // Максимальный уровень
{
  init_game();
  (*game).game_info.score = 7000;
  update_level();
  ck_assert_int_eq(game->game_info.level, 10);
  ck_assert_int_eq(game->game_info.speed, 10);
  free_game();
}
END_TEST

START_TEST(test_update_level_null_game)  // Увеличение уровня не
                                         // инициализированной игры (не ломает)
{
  game = NULL;
  update_level();
}
END_TEST

START_TEST(test_get_fall_delay_level_1)  // Скорость начального уровня
{
  init_game();
  (*game).game_info.level = 1;
  int delay = get_fall_delay();
  ck_assert_int_eq(delay, 1000);
  free_game();
}
END_TEST

START_TEST(test_get_fall_delay_level_10)  // Скорость последнего уровня
{
  init_game();
  (*game).game_info.level = 10;
  int delay = get_fall_delay();
  ck_assert_int_eq(delay, 100);
  free_game();
}
END_TEST

START_TEST(test_get_fall_delay_invalid_level)  // Скорость неверного уровня
{
  init_game();
  (*game).game_info.level = 15;
  int delay = get_fall_delay();
  ck_assert_int_eq(delay, 100);
  free_game();
}
END_TEST

START_TEST(
    test_get_fall_delay_null_game)  // Скорость не инициализированной игры
{
  game = NULL;
  int delay = get_fall_delay();
  ck_assert_int_eq(delay, 1000);
}
END_TEST

START_TEST(test_init_game_success)  // Инициализация игры
{
  bool result = init_game();
  ck_assert(!result);
  ck_assert_ptr_nonnull(game);
  ck_assert_ptr_nonnull((*game).game_info.field);
  ck_assert_ptr_nonnull((*game).game_info.next);
  ck_assert_int_eq((*game).game_info.score, 0);
  ck_assert_int_eq((*game).game_info.level, 1);
  ck_assert_int_eq((*game).game_info.speed, 1);
  ck_assert_int_eq((*game).game_info.pause, 0);
  ck_assert((*game).game_running);
  ck_assert_int_eq((*game).current_state, START_SCREEN);
  free_game();
}
END_TEST

START_TEST(
    test_get_time_diff_ms)  // Разница времени (1 секунда и 500 миллисекунд)
{
  struct timeval start = {0, 0};
  struct timeval end = {1, 500000};
  long diff = get_time_diff_ms(start, end);
  ck_assert_int_eq(diff, 1500);
}
END_TEST

START_TEST(
    test_get_time_diff_ms_same_time)  // Разница между одинаковым временем
{
  struct timeval start = {5, 123456};
  struct timeval end = {5, 123456};
  long diff = get_time_diff_ms(start, end);
  ck_assert_int_eq(diff, 0);
}
END_TEST

Suite* game_logic_tests() {
  Suite* suite = suite_create("Game Logic Tests");
  TCase* tcase = tcase_create("Game Logic");

  tcase_add_test(tcase, test_update_level_initial);
  tcase_add_test(tcase, test_update_level_progression);
  tcase_add_test(tcase, test_update_level_max_level);
  tcase_add_test(tcase, test_update_level_null_game);
  tcase_add_test(tcase, test_get_fall_delay_level_1);
  tcase_add_test(tcase, test_get_fall_delay_level_10);
  tcase_add_test(tcase, test_get_fall_delay_invalid_level);
  tcase_add_test(tcase, test_get_fall_delay_null_game);
  tcase_add_test(tcase, test_init_game_success);
  tcase_add_test(tcase, test_get_time_diff_ms);
  tcase_add_test(tcase, test_get_time_diff_ms_same_time);

  suite_add_tcase(suite, tcase);
  return suite;
}