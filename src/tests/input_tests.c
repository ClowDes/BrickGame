#include "../includes/test.h"

START_TEST(test_userInput_terminate)  // Завершение игры
{
  init_game();
  (*game).current_state = MOVING;
  userInput(Terminate, false);
  ck_assert_int_eq((*game).current_state, EXIT_STATE);
  ck_assert(!(*game).game_running);
  free_game();
}
END_TEST

START_TEST(test_userInput_start_from_start_screen)  // Начало игры
{
  init_game();
  (*game).current_state = START_SCREEN;
  userInput(Start, false);
  ck_assert_int_eq((*game).current_state, SPAWNING);
  free_game();
}
END_TEST

START_TEST(test_userInput_pause_from_moving)  // Пауза игры
{
  init_game();
  (*game).current_state = MOVING;
  userInput(Pause, false);
  ck_assert_int_eq(game->current_state, PAUSE_STATE);
  ck_assert_int_eq(game->game_info.pause, 1);
  free_game();
}
END_TEST

START_TEST(test_userInput_unpause)  // Продолжение игры
{
  init_game();
  (*game).current_state = PAUSE_STATE;
  (*game).game_info.pause = 1;
  userInput(Pause, false);
  ck_assert_int_eq((*game).current_state, MOVING);
  ck_assert_int_eq((*game).game_info.pause, 0);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_null_game)  // Начало не инициализированной игры (не ломает)
{
  game = NULL;
  userInput(Start, false);
}
END_TEST

START_TEST(test_userInput_left_movement_valid)  // Смещение фигуры влево
{
  init_game();
  spawn_new_figure();
  (*game).current_state = MOVING;
  int original_x = (*game).current_figure.x;
  userInput(Left, false);
  ck_assert_int_eq((*game).current_figure.x, original_x - 1);
  free_game();
}
END_TEST

START_TEST(test_userInput_right_movement_valid)  // Смещение фигуры вправо
{
  init_game();
  spawn_new_figure();
  (*game).current_state = MOVING;
  int original_x = (*game).current_figure.x;
  userInput(Right, false);
  ck_assert_int_eq((*game).current_figure.x, original_x + 1);
  free_game();
}
END_TEST

START_TEST(test_userInput_down_movement_valid)  // Получение одного очка за
                                                // смещение фигуры вниз
{
  init_game();
  spawn_new_figure();
  (*game).current_state = MOVING;
  int original_score = (*game).game_info.score;
  userInput(Down, false);
  ck_assert_int_eq((*game).game_info.score, original_score + 1);
  free_game();
}
END_TEST

START_TEST(test_userInput_action_rotation)  // Вращение фигуры
{
  init_game();
  init_figure(&(*game).current_figure, FIGURE_T);
  (*game).current_figure.x = 4;
  (*game).current_figure.y = 10;
  (*game).current_state = MOVING;
  int original_rotation = (*game).current_figure.rotation;
  userInput(Action, false);
  ck_assert_int_eq((*game).current_figure.rotation,
                   (original_rotation + 1) % 4);
  free_game();
}
END_TEST

START_TEST(test_userInput_restart_from_game_over)  // Рестарт после проигрыша
{
  init_game();
  (*game).current_state = GAME_OVER;
  userInput(Start, false);
  ck_assert_int_eq((*game).current_state, SPAWNING);
  ck_assert_int_eq((*game).game_info.score, 0);
  free_game();
}
END_TEST

START_TEST(test_userInput_action_cannot_rotate)  // Недопустимо вращение из-за
                                                 // других блоков
{
  init_game();
  spawn_new_figure();
  (*game).current_state = MOVING;
  (*game).current_figure.x = 0;
  int original_rotation = (*game).current_figure.rotation;
  for (int i = -1; (i <= FIGURE_SIZE); i++) {
    for (int j = -1; (j <= FIGURE_SIZE); j++) {
      int field_x = (*game).current_figure.x + j;
      int field_y = (*game).current_figure.y + i;
      if ((field_x >= 0) && (field_x < FIELD_WIDTH) && (field_y >= 0) &&
          (field_y < FIELD_HEIGHT)) {
        (*game).game_info.field[field_y][field_x] = 1;
      }
    }
  }
  userInput(Action, false);
  ck_assert_int_eq((*game).current_figure.rotation, original_rotation);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_invalid_action_in_moving)  // Неверное действие (клавиша Up
                                              // не используется) в процессе
                                              // смещения фигуры
{
  init_game();
  (*game).current_state = MOVING;
  userInput(Up, false);
  ck_assert_int_eq((*game).current_state, MOVING);
  free_game();
}
END_TEST

START_TEST(test_userInput_invalid_action_in_start_screen)  // Неверное действие
                                                           // до старта игры
{
  init_game();
  (*game).current_state = START_SCREEN;
  userInput(Left, false);
  ck_assert_int_eq((*game).current_state, START_SCREEN);
  free_game();
}
END_TEST

START_TEST(test_userInput_invalid_action_in_pause)  // Неверное действие в
                                                    // процессе паузы игры
{
  init_game();
  (*game).current_state = PAUSE_STATE;
  userInput(Left, false);
  ck_assert_int_eq((*game).current_state, PAUSE_STATE);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_invalid_action_in_game_over)  // Неверное действие в процессе
                                                 // проигрыша игра
{
  init_game();
  (*game).current_state = GAME_OVER;
  userInput(Left, false);
  ck_assert_int_eq((*game).current_state, GAME_OVER);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_down_new_high_score)  // Обновление рекорда при движении вниз
{
  init_game();
  spawn_new_figure();
  (*game).current_state = MOVING;
  (*game).game_info.score = 500;
  (*game).game_info.high_score = 400;
  (*game).is_new_record = false;
  userInput(Down, false);
  ck_assert_int_eq((*game).game_info.score, 501);
  ck_assert_int_eq((*game).game_info.high_score, 501);
  ck_assert((*game).is_new_record);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_down_collision_at_top)  // Смещение фигуры вниз, которая не
                                           // может двигаться дальше из-за
                                           // других блоков и которая находится
                                           // у верхнего края игрового поля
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
  userInput(Down, false);
  ck_assert_int_eq((*game).current_state, GAME_OVER);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_down_collision_not_at_top)  // Смещение фигуры вниз, которая
                                               // не может двигаться дальше
                                               // из-за других блоков и которая
                                               // находится в середине игрового
                                               // поля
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
  userInput(Down, false);
  ck_assert_int_eq((*game).current_state, SHIFTING);
  free_game();
}
END_TEST

START_TEST(
    test_userInput_default_state)  // Для default в switch - идеализм, идеализм,
                                   // идеализм (состояние не изменится)
{
  init_game();
  (*game).current_state = SPAWNING;
  userInput(Left, false);
  ck_assert_int_eq((*game).current_state, SPAWNING);
  free_game();
}
END_TEST

Suite* input_tests() {
  Suite* suite = suite_create("Input Tests");
  TCase* tcase = tcase_create("Input");

  tcase_add_test(tcase, test_userInput_terminate);
  tcase_add_test(tcase, test_userInput_start_from_start_screen);
  tcase_add_test(tcase, test_userInput_pause_from_moving);
  tcase_add_test(tcase, test_userInput_unpause);
  tcase_add_test(tcase, test_userInput_null_game);
  tcase_add_test(tcase, test_userInput_left_movement_valid);
  tcase_add_test(tcase, test_userInput_right_movement_valid);
  tcase_add_test(tcase, test_userInput_down_movement_valid);
  tcase_add_test(tcase, test_userInput_action_rotation);
  tcase_add_test(tcase, test_userInput_restart_from_game_over);
  tcase_add_test(tcase, test_userInput_action_cannot_rotate);
  tcase_add_test(tcase, test_userInput_invalid_action_in_moving);
  tcase_add_test(tcase, test_userInput_invalid_action_in_start_screen);
  tcase_add_test(tcase, test_userInput_invalid_action_in_pause);
  tcase_add_test(tcase, test_userInput_invalid_action_in_game_over);
  tcase_add_test(tcase, test_userInput_down_new_high_score);
  tcase_add_test(tcase, test_userInput_down_collision_at_top);
  tcase_add_test(tcase, test_userInput_down_collision_not_at_top);
  tcase_add_test(tcase, test_userInput_default_state);

  suite_add_tcase(suite, tcase);
  return suite;
}