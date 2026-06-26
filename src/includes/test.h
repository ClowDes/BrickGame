#ifndef TEST_H

#define TEST_H
#include <check.h>

#include "tetris.h"

void run_tests();
Suite* field_tests();
Suite* score_tests();
Suite* line_clearing_tests();
Suite* figure_tests();
Suite* collision_tests();
Suite* placement_tests();
Suite* game_logic_tests();
Suite* input_tests();
Suite* high_score_tests();
Suite* figure_detection_tests();
Suite* generation_tests();
Suite* state_tests();
Suite* bonus_tests();
Suite* cleanup_tests();

#endif