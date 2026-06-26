#include "../includes/test.h"

START_TEST(test_updateCurrentState_no_game)  // Обновление не инициализированной
                                             // игры (не ломает)
{
  game = NULL;
  GameInfo_t info = updateCurrentState();
  ck_assert_int_eq(info.score, 0);
}
END_TEST

START_TEST(test_updateCurrentState_start_screen)  // Обновление игры до старта
                                                  // игры (остаётся прежней)
{
  init_game();
  (*game).current_state = START_SCREEN;
  GameInfo_t info = updateCurrentState();
  ck_assert_int_eq((*game).current_state, START_SCREEN);
  ck_assert_int_eq(info.score, 0);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_spawning_to_moving)  // Обновление игры от появления
                                                 // до смещения фигуры
{
  init_game();
  (*game).current_state = SPAWNING;
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, MOVING);
  ck_assert_ptr_nonnull(game);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_shifting_with_lines_cleared)  // Обновление игры от
                                                          // рекорда (очки за
                                                          // заполненную строку)
                                                          // до появления
                                                          // следующей фигуры
{
  init_game();
  (*game).current_state = SHIFTING;
  (*game).game_info.score = 100;
  (*game).game_info.high_score = 50;
  for (int x = 0; (x < FIELD_WIDTH); x++) {
    (*game).game_info.field[FIELD_HEIGHT - 1][x] = 1;
  }
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, SPAWNING);
  ck_assert_int_gt((*game).game_info.score, 100);
  ck_assert_int_eq((*game).game_info.high_score, (*game).game_info.score);
  ck_assert((*game).is_new_record);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_shifting_no_lines_cleared)  // Обновление игры от
                                                        // падения к нижнему
                                                        // краю поля до
                                                        // появления следующей
                                                        // фигуры
{
  init_game();
  (*game).current_state = SHIFTING;
  int original_score = (*game).game_info.score;
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, SPAWNING);
  ck_assert_int_eq((*game).game_info.score, original_score);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_moving_normal_fall)  // Обновление игры в процессе
                                                 // смещения фигуры вниз
{
  init_game();
  spawn_new_figure();
  (*game).current_state = MOVING;
  int original_y = (*game).current_figure.y;
  clear_field((*game).game_info.field, FIELD_WIDTH, FIELD_HEIGHT);
  struct timeval past_time;
  gettimeofday(&past_time, NULL);
  past_time.tv_sec -= 10;
  (*game).last_fall_time = past_time;
  updateCurrentState();
  ck_assert_int_eq((*game).current_figure.y, original_y + 1);
  ck_assert_int_eq((*game).current_state, MOVING);
  free_game();
}
END_TEST

START_TEST(test_updateCurrentState_pause_state)  // Обновление игры в процессе
                                                 // паузы (остаётся прежней)
{
  init_game();
  (*game).current_state = PAUSE_STATE;
  updateCurrentState();

  ck_assert_int_eq((*game).current_state, PAUSE_STATE);
  free_game();
}
END_TEST

START_TEST(test_updateCurrentState_game_over)  // Обновление игры в процессе
                                               // проигрыша (остаётся прежней)
{
  init_game();
  (*game).current_state = GAME_OVER;
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, GAME_OVER);
  free_game();
}
END_TEST

START_TEST(test_updateCurrentState_exit_state)  // Обновление игры в процессе
                                                // завершения игры
{
  init_game();
  (*game).current_state = EXIT_STATE;
  (*game).game_running = true;
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, EXIT_STATE);
  ck_assert(!(*game).game_running);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_score_bonus_timeout)  // Обновление игры до старта
                                                  // игры (исчезновение
                                                  // прошедшего бонуса)
{
  init_game();
  (*game).current_state = START_SCREEN;
  (*game).score_bonus.show_bonus = true;
  struct timeval past_time;
  gettimeofday(&past_time, NULL);
  past_time.tv_sec -= 10;
  (*game).score_bonus.bonus_time = past_time;
  updateCurrentState();
  ck_assert(!(*game).score_bonus.show_bonus);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_collision_at_top_game_over)  // Обновление игры от
                                                         // размещения фигуры у
                                                         // верхнего края поля
                                                         // до завершения игры
{
  init_game();
  init_figure(&(*game).current_figure, FIGURE_I);
  (*game).current_state = MOVING;
  (*game).current_figure.y = -1;
  (*game).current_figure.x = 3;
  (*game).game_info.field[1][3] = 1;
  (*game).game_info.field[1][4] = 1;
  (*game).game_info.field[1][5] = 1;
  (*game).game_info.field[1][6] = 1;
  struct timeval past_time;
  gettimeofday(&past_time, NULL);
  past_time.tv_sec -= 10;
  (*game).last_fall_time = past_time;
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, GAME_OVER);
  free_game();
}
END_TEST

START_TEST(
    test_updateCurrentState_collision_not_at_top_shifting)  // Обновление игры
                                                            // от размещения
                                                            // фигуры в середине
                                                            // поля до появления
                                                            // следующей фигуры
{
  init_game();
  init_figure(&(*game).current_figure, FIGURE_I);
  (*game).current_state = MOVING;
  (*game).current_figure.y = 10;
  (*game).current_figure.x = 3;
  (*game).game_info.field[12][3] = 1;
  (*game).game_info.field[12][4] = 1;
  (*game).game_info.field[12][5] = 1;
  (*game).game_info.field[12][6] = 1;
  struct timeval past_time;
  gettimeofday(&past_time, NULL);
  past_time.tv_sec -= 10;
  (*game).last_fall_time = past_time;
  updateCurrentState();
  ck_assert_int_eq((*game).current_state, SHIFTING);
  free_game();
}
END_TEST

Suite* state_tests() {
  Suite* suite = suite_create("State Tests");
  TCase* tcase = tcase_create("State");

  tcase_add_test(tcase, test_updateCurrentState_no_game);
  tcase_add_test(tcase, test_updateCurrentState_start_screen);
  tcase_add_test(tcase, test_updateCurrentState_spawning_to_moving);
  tcase_add_test(tcase, test_updateCurrentState_shifting_with_lines_cleared);
  tcase_add_test(tcase, test_updateCurrentState_shifting_no_lines_cleared);
  tcase_add_test(tcase, test_updateCurrentState_moving_normal_fall);
  tcase_add_test(tcase, test_updateCurrentState_pause_state);
  tcase_add_test(tcase, test_updateCurrentState_game_over);
  tcase_add_test(tcase, test_updateCurrentState_exit_state);
  tcase_add_test(tcase, test_updateCurrentState_score_bonus_timeout);
  tcase_add_test(tcase, test_updateCurrentState_collision_at_top_game_over);
  tcase_add_test(tcase, test_updateCurrentState_collision_not_at_top_shifting);

  suite_add_tcase(suite, tcase);
  return suite;
}