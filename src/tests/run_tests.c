#include "../includes/test.h"

int main() {
  run_tests();
  return false;
}

void run_tests() {
  Suite* tests[] = {field_tests(),         score_tests(),
                    line_clearing_tests(), figure_tests(),
                    collision_tests(),     placement_tests(),
                    game_logic_tests(),    input_tests(),
                    high_score_tests(),    figure_detection_tests(),
                    generation_tests(),    state_tests(),
                    bonus_tests(),         cleanup_tests()};
  int total = (sizeof(tests) / sizeof(tests[0]));

  for (int i = 0; (i < total); i++) {
    Suite* test = tests[i];
    SRunner* run = srunner_create(test);
    if (run != NULL) {
      srunner_set_fork_status(run, CK_NOFORK);
      srunner_run_all(run, CK_MINIMAL);
      srunner_free(run);
    }
  }
}