#include "main.h"

#include <check.h>
#include <stdlib.h>

/*
 * Test Case: test_init
 * Verifies game initialization sets correct default values
 */
void delay(int number_of_seconds) {
  // Converting time into milli_seconds
  int milli_seconds = 1000 * number_of_seconds;

  // Storing start time
  clock_t start_time = clock();

  // looping till required time is not achieved
  while (clock() < start_time + milli_seconds);
}
START_TEST(test_init) {
  // Initialize game
  init();
  GameInfo_t status = updateCurrentState();

  // Test default game state values
  ck_assert_int_eq(status.high_score, 0);
  ck_assert_int_eq(status.level, 0);
  ck_assert_int_eq(status.pause, 1);
  ck_assert_int_eq(status.score, 0);
  ck_assert_int_eq(status.speed, 300000);

  // Verify next block has exactly 4 active cells (standard tetromino)
  int count = 0;
  int block_size = status.next[0][0];  // First cell stores size
  for (int i = 1; i < block_size + 1; i++) {
    for (int j = 0; j < block_size; j++) {
      if (status.next[i][j] == 1) count++;
    }
  }
  ck_assert_int_eq(count, 4);
  terminate();
}
END_TEST

START_TEST(test_terminate) {
  init();
  terminate();
  GameInfo_t status_before = updateCurrentState();

  int **field_ptr = status_before.field;
  int **next_ptr = status_before.next;

  ck_assert_ptr_null(field_ptr);
  ck_assert_ptr_null(next_ptr);
  ck_assert_int_eq(status_before.pause, 3);
}
END_TEST
START_TEST(test_move_left) {
  init();
  get_status(1);
  int flag = 0;
  flag = move_left();

  ck_assert_int_eq(flag, 0);
  terminate();
}
END_TEST
START_TEST(test_move_right) {
  init();
  get_status(1);
  int flag = 0;
  flag = move_right();
  ck_assert_int_eq(flag, 0);
  terminate();
}
END_TEST
START_TEST(test_move_afte_time) {
  init();
  game_t *test = get_status(1);
  int y_pos = test->now.y_coor;
  delay(500);
  test = get_status(1);
  int y_pos_new = test->now.y_coor;
  int flag = y_pos_new > y_pos;
  ck_assert_int_eq(flag, 1);
  terminate();
}
END_TEST
START_TEST(test_of_rotate) {
  init();
  delay(500);
  delay(500);
  int flag = rotate();
  ck_assert_int_eq(flag, 0);
  game_t *test = get_status(1);
  for (int i = 2; i < test->game_field.game_field[0][1]; i++) {
    for (int j = 0; j < test->game_field.game_field[0][0]; j++) {
      test->game_field.game_field[i][j] = 1;
    }
  }
  flag = rotate();
  ck_assert_int_eq(flag, 1);
  terminate();
}
END_TEST
START_TEST(test_of_pause) {
  init();
  pause_game();
  game_t *test = get_status(1);
  int y_pos = test->now.y_coor;
  delay(50);
  test = get_status(1);
  int y_pos_new = test->now.y_coor;
  int flag = y_pos_new == y_pos;
  ck_assert_int_eq(flag, 1);
  pause_game();
  delay(500);
  test = get_status(1);
  y_pos_new = test->now.y_coor;
  flag = y_pos < y_pos_new;
  ck_assert_int_eq(flag, 1);
  terminate();
}
END_TEST
START_TEST(test_of_fall) {
  init();
  game_t *test = get_status(1);
  int block = test->now.block_text;
  fall();
  int block_2 = test->now.block_text;
  int flag = block != block_2;
  ck_assert_int_eq(flag, 1);
}
END_TEST
START_TEST(test_of_end) {
  init();
  game_t *test = get_status(1);
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  fall();
  delay(500);
  test = get_status(1);
  int flag = test->pause;
  ck_assert_int_eq(flag, 3);
}
/*
 * Create test suite with all test cases
 */
Suite *game_suite(void) {
  Suite *s = suite_create("Game Core");
  TCase *tc_init = tcase_create("Initialization");
  tcase_add_test(tc_init, test_init);
  tcase_add_test(tc_init, test_terminate);
  tcase_add_test(tc_init, test_move_left);
  tcase_add_test(tc_init, test_move_right);
  tcase_add_test(tc_init, test_move_afte_time);
  tcase_add_test(tc_init, test_of_rotate);
  tcase_add_test(tc_init, test_of_pause);
  tcase_add_test(tc_init, test_of_fall);
  tcase_add_test(tc_init, test_of_end);
  suite_add_tcase(s, tc_init);

  return s;
}

int main(void) {
  Suite *s = game_suite();
  SRunner *sr = srunner_create(s);

  // Run all test cases
  srunner_run_all(sr, CK_VERBOSE);

  // Get number of failures
  int number_failed = srunner_ntests_failed(sr);

  // Cleanup and exit
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}