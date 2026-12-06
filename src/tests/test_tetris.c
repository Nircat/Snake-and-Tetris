#define _POSIX_C_SOURCE 200809L
#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "highscore.h"
#include "tetris.h"

extern figures INITIAL_FIGURES;

static void release_matrix(int** matrix, int rows) {
  for (int row = 0; row < rows; row++) free(matrix[row]);
  free(matrix);
}

static void setup_single_cell_figure(GameContext_t* ctx, int row, int col) {
  for (int rotation = 0; rotation < 4; rotation++) {
    for (int y = 0; y < 4; y++) {
      for (int x = 0; x < 4; x++) {
        ctx->current.figureList[rotation][y][x] = 0;
      }
    }
  }
  ctx->current.figureList[0][0][0] = 1;
  ctx->current.i = row;
  ctx->current.j = col;
  ctx->current.rotation_type = 0;
}

START_TEST(test_create_field_initializes_all_cells) {
  int** field = NULL;
  ck_assert_int_eq(create_field(&field), 0);
  for (int row = 0; row < FIELD_HEIGHT; row++) {
    for (int col = 0; col < FIELD_WIDTH; col++) {
      ck_assert_int_eq(field[row][col], 0);
    }
  }
  release_matrix(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_create_next_matrix_initializes_all_cells) {
  int** next = NULL;
  ck_assert_int_eq(create_next_matrix(&next), 0);
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) ck_assert_int_eq(next[row][col], 0);
  }
  release_matrix(next, 4);
}
END_TEST

START_TEST(test_is_space_checks_bounds_and_collisions) {
  int** field = NULL;
  ck_assert_int_eq(create_field(&field), 0);
  int figure[4][4] = {{0}};
  figure[0][0] = 1;

  ck_assert(is_space(figure, field, 0, 0));
  ck_assert(!is_space(figure, field, -1, 0));
  ck_assert(!is_space(figure, field, FIELD_HEIGHT, 0));
  ck_assert(!is_space(figure, field, 0, -1));
  ck_assert(!is_space(figure, field, 0, FIELD_WIDTH));
  field[0][0] = 1;
  ck_assert(!is_space(figure, field, 0, 0));
  release_matrix(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_move_left_and_right_respect_edges_and_blocks) {
  int** field = NULL;
  ck_assert_int_eq(create_field(&field), 0);
  CurrrentFigure_t figure = {0};
  figure.figureList[0][0][0] = 1;
  figure.rotation_type = 0;
  figure.i = 3;
  figure.j = 0;

  move_left(&figure, field);
  ck_assert_int_eq(figure.j, 0);
  move_right(&figure, field);
  ck_assert_int_eq(figure.j, 1);
  field[3][2] = 1;
  move_right(&figure, field);
  ck_assert_int_eq(figure.j, 1);
  figure.j = FIELD_WIDTH - 1;
  move_right(&figure, field);
  ck_assert_int_eq(figure.j, FIELD_WIDTH - 1);
  release_matrix(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_set_figure_to_matrix_places_blocks) {
  int** field = NULL;
  ck_assert_int_eq(create_field(&field), 0);
  CurrrentFigure_t figure = {0};
  figure.figureList[0][0][0] = 1;
  figure.figureList[0][1][2] = 1;
  figure.i = 5;
  figure.j = 3;

  set_figure_to_matrix(&figure, field);
  ck_assert_int_eq(field[5][3], 1);
  ck_assert_int_eq(field[6][5], 1);
  release_matrix(field, FIELD_HEIGHT);
}
END_TEST

START_TEST(test_set_next_figure_populates_four_blocks) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  set_next_figure(&ctx);
  int blocks = 0;
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) blocks += ctx.info.next[row][col];
  }
  ck_assert_int_eq(blocks, 4);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_init_game_clears_board_and_resets_counters) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  ctx.info.score = 900;
  ctx.info.level = 8;
  ctx.info.speed = 25;
  ctx.info.pause = 1;
  ctx.info.field[FIELD_HEIGHT - 1][0] = 1;

  init_game(&ctx);
  ck_assert_int_eq(ctx.info.score, 0);
  ck_assert_int_eq(ctx.info.level, 1);
  ck_assert_int_eq(ctx.info.speed, 1);
  ck_assert_int_eq(ctx.info.pause, 0);
  ck_assert_int_eq(ctx.info.field[FIELD_HEIGHT - 1][0], 0);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_spawn_succeeds_or_sets_game_over) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  ctx.next_type = FIGURE_T;
  ck_assert(spawn_figure(&ctx));
  ck_assert_int_eq(ctx.state, MOVING_STATE);

  ctx.state = SPAWN_STATE;
  for (int col = 0; col < FIELD_WIDTH; col++) ctx.info.field[1][col] = 1;
  ck_assert(!spawn_figure(&ctx));
  ck_assert_int_eq(ctx.state, GAMEOVER_STATE);
  ck_assert_int_eq(ctx.info.pause, 2);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_preview_matches_the_next_spawned_piece) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  ctx.next_type = FIGURE_T;
  set_next_figure(&ctx);

  int preview_before[4][4];
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) {
      preview_before[row][col] = ctx.info.next[row][col];
    }
  }

  ck_assert(spawn_figure(&ctx));
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) {
      ck_assert_int_eq(ctx.current.figureList[0][row][col],
                       preview_before[row][col]);
      ck_assert_int_eq(ctx.info.next[row][col],
                       INITIAL_FIGURES[ctx.next_type][0][row][col]);
    }
  }
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_move_down_steps_then_attaches_at_floor) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  setup_single_cell_figure(&ctx, FIELD_HEIGHT - 2, 4);

  move_down(&ctx);
  ck_assert_int_eq(ctx.current.i, FIELD_HEIGHT - 1);
  move_down(&ctx);
  ck_assert_int_eq(ctx.info.field[FIELD_HEIGHT - 1][4], 1);
  ck_assert_int_eq(ctx.state, SPAWN_STATE);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_hard_drop_attaches_at_floor) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  setup_single_cell_figure(&ctx, 0, 2);

  move_down_user(&ctx);
  ck_assert_int_eq(ctx.current.i, FIELD_HEIGHT - 1);
  ck_assert_int_eq(ctx.info.field[FIELD_HEIGHT - 1][2], 1);
  ck_assert_int_eq(ctx.state, SPAWN_STATE);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_attaching_clears_one_line_and_scores) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  for (int col = 1; col < FIELD_WIDTH; col++) {
    ctx.info.field[FIELD_HEIGHT - 1][col] = 1;
  }
  setup_single_cell_figure(&ctx, FIELD_HEIGHT - 1, 0);

  attaching_state(&ctx);
  ck_assert_int_eq(ctx.info.score, 100);
  ck_assert_int_eq(ctx.info.level, 1);
  ck_assert_int_eq(ctx.info.high_score, 100);
  ck_assert_int_eq(ctx.state, SPAWN_STATE);
  for (int col = 0; col < FIELD_WIDTH; col++) {
    ck_assert_int_eq(ctx.info.field[FIELD_HEIGHT - 1][col], 0);
  }
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_attaching_scores_four_lines_and_caps_level) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  for (int row = FIELD_HEIGHT - 4; row < FIELD_HEIGHT; row++) {
    for (int col = 1; col < FIELD_WIDTH; col++) ctx.info.field[row][col] = 1;
  }
  setup_single_cell_figure(&ctx, FIELD_HEIGHT - 1, 0);
  ctx.current.figureList[0][0][0] = 0;
  for (int row = 0; row < 4; row++) ctx.current.figureList[0][row][0] = 1;
  ctx.current.i = FIELD_HEIGHT - 4;
  ctx.info.score = 6000;

  attaching_state(&ctx);
  ck_assert_int_eq(ctx.info.score, 7500);
  ck_assert_int_eq(ctx.info.level, 10);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_attaching_scores_two_and_three_lines) {
  const int expected_scores[] = {100, 300, 700, 1500};
  const int expected_levels[] = {1, 1, 2, 3};

  for (int line_count = 1; line_count <= 4; line_count++) {
    GameContext_t ctx = {0};
    ck_assert_int_eq(create_field(&ctx.info.field), 0);
    ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
    int first_row = FIELD_HEIGHT - line_count;
    for (int row = first_row; row < FIELD_HEIGHT; row++) {
      for (int col = 1; col < FIELD_WIDTH; col++) ctx.info.field[row][col] = 1;
    }
    ctx.info.field[first_row - 1][0] = 1;
    setup_single_cell_figure(&ctx, first_row, 0);
    for (int row = 0; row < line_count; row++) {
      ctx.current.figureList[0][row][0] = 1;
    }

    attaching_state(&ctx);
    ck_assert_int_eq(ctx.info.score, expected_scores[line_count - 1]);
    ck_assert_int_eq(ctx.info.level, expected_levels[line_count - 1]);
    for (int row = 0; row < FIELD_HEIGHT; row++) {
      for (int col = 0; col < FIELD_WIDTH; col++) {
        int expected_cell = row == FIELD_HEIGHT - 1 && col == 0;
        ck_assert_int_eq(ctx.info.field[row][col], expected_cell);
      }
    }
    release_matrix(ctx.info.field, FIELD_HEIGHT);
    release_matrix(ctx.info.next, 4);
  }
}
END_TEST

START_TEST(test_move_state_handles_controls_and_pause) {
  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  setup_single_cell_figure(&ctx, 5, 4);

  move_state(&ctx, Left);
  ck_assert_int_eq(ctx.current.j, 3);
  move_state(&ctx, Right);
  ck_assert_int_eq(ctx.current.j, 4);
  move_state(&ctx, Up);
  ck_assert_int_eq(ctx.current.rotation_type, 0);
  move_state(&ctx, Action);
  ck_assert_int_eq(ctx.current.rotation_type, 1);
  move_state(&ctx, Pause);
  ck_assert_int_eq(ctx.state, PAUSE_STATE);
  ck_assert_int_eq(ctx.info.pause, 1);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);
}
END_TEST

START_TEST(test_user_input_runs_start_spawn_pause_cycle) {
  GameContext_t* ctx = get_game_context();
  init_game(ctx);
  ctx->state = START_STATE;
  userInput(Start, false);
  ck_assert_int_eq(ctx->state, MOVING_STATE);
  userInput(NoAction, false);
  ck_assert_int_eq(ctx->state, MOVING_STATE);
  userInput(Pause, false);
  ck_assert_int_eq(ctx->state, PAUSE_STATE);
  userInput(Pause, false);
  ck_assert_int_eq(ctx->state, MOVING_STATE);
  ck_assert_int_eq(ctx->info.pause, 0);
}
END_TEST

START_TEST(test_update_current_state_renders_active_piece) {
  GameContext_t* ctx = get_game_context();
  init_game(ctx);
  ctx->state = MOVING_STATE;
  setup_single_cell_figure(ctx, 6, 3);

  GameInfo_t info = updateCurrentState();
  ck_assert_ptr_ne(info.field, ctx->info.field);
  ck_assert_int_eq(info.field[6][3], 1);
  ck_assert_int_eq(ctx->info.field[6][3], 0);
}
END_TEST

START_TEST(test_delay_obeys_state_and_level_speed) {
  GameContext_t* ctx = get_game_context();
  struct timespec last_step = {0, 0};
  ctx->state = MOVING_STATE;
  ctx->info.level = 3;
  ck_assert(delay(&last_step));
  ck_assert_int_eq(ctx->info.speed, 820);

  ctx->state = START_STATE;
  last_step.tv_sec = 0;
  last_step.tv_nsec = 0;
  ck_assert(!delay(&last_step));
  ctx->state = GAMEOVER_STATE;
  ck_assert(!delay(&last_step));
}
END_TEST

START_TEST(test_matrix_to_defalt_keeps_existing_field) {
  GameContext_t* ctx = get_game_context();
  init_game(ctx);
  ctx->info.field[2][4] = 1;
  matrix_to_defalt(ctx);
  ck_assert_int_eq(ctx->info.field[2][4], 1);
}
END_TEST

START_TEST(test_high_score_is_saved_and_loaded) {
  char temp_dir[] = "/tmp/s21-tetris-test-XXXXXX";
  ck_assert_ptr_nonnull(mkdtemp(temp_dir));
  const char* old_home = getenv("HOME");
  char* saved_home = old_home ? strdup(old_home) : NULL;
  ck_assert_int_eq(setenv("HOME", temp_dir, 1), 0);

  ck_assert_int_eq(LoadHighScore(), 0);
  ck_assert_int_eq(SaveHighScore(760), 0);
  ck_assert_int_eq(LoadHighScore(), 760);

  GameContext_t* global_ctx = get_game_context();
  ck_assert_int_eq(global_ctx->info.high_score, 760);

  GameContext_t ctx = {0};
  ck_assert_int_eq(create_field(&ctx.info.field), 0);
  ck_assert_int_eq(create_next_matrix(&ctx.info.next), 0);
  ctx.info.score = 760;
  ctx.info.high_score = 760;
  for (int col = 1; col < FIELD_WIDTH; col++) {
    ctx.info.field[FIELD_HEIGHT - 1][col] = 1;
  }
  setup_single_cell_figure(&ctx, FIELD_HEIGHT - 1, 0);
  attaching_state(&ctx);
  ck_assert_int_eq(ctx.info.high_score, 860);
  ck_assert_int_eq(LoadHighScore(), 860);
  release_matrix(ctx.info.field, FIELD_HEIGHT);
  release_matrix(ctx.info.next, 4);

  char score_path[512];
  ck_assert_int_gt(snprintf(score_path, sizeof(score_path),
                            "%s/.brickgame_tetris_score", temp_dir),
                   0);
  FILE* score_file = fopen(score_path, "w");
  ck_assert_ptr_nonnull(score_file);
  ck_assert_int_gt(fputs("invalid score", score_file), 0);
  ck_assert_int_eq(fclose(score_file), 0);
  ck_assert_int_eq(LoadHighScore(), 0);

  ck_assert_int_eq(unlink(score_path), 0);
  ck_assert_int_eq(rmdir(temp_dir), 0);
  if (saved_home) {
    ck_assert_int_eq(setenv("HOME", saved_home, 1), 0);
    free(saved_home);
  } else {
    ck_assert_int_eq(unsetenv("HOME"), 0);
  }
}
END_TEST

static Suite* tetris_suite(void) {
  Suite* suite = suite_create("Tetris library");
  TCase* core = tcase_create("Core behavior");
  tcase_add_test(core, test_high_score_is_saved_and_loaded);
  tcase_add_test(core, test_create_field_initializes_all_cells);
  tcase_add_test(core, test_create_next_matrix_initializes_all_cells);
  tcase_add_test(core, test_is_space_checks_bounds_and_collisions);
  tcase_add_test(core, test_move_left_and_right_respect_edges_and_blocks);
  tcase_add_test(core, test_set_figure_to_matrix_places_blocks);
  tcase_add_test(core, test_set_next_figure_populates_four_blocks);
  tcase_add_test(core, test_init_game_clears_board_and_resets_counters);
  tcase_add_test(core, test_spawn_succeeds_or_sets_game_over);
  tcase_add_test(core, test_preview_matches_the_next_spawned_piece);
  tcase_add_test(core, test_move_down_steps_then_attaches_at_floor);
  tcase_add_test(core, test_hard_drop_attaches_at_floor);
  tcase_add_test(core, test_attaching_clears_one_line_and_scores);
  tcase_add_test(core, test_attaching_scores_four_lines_and_caps_level);
  tcase_add_test(core, test_attaching_scores_two_and_three_lines);
  tcase_add_test(core, test_move_state_handles_controls_and_pause);
  tcase_add_test(core, test_user_input_runs_start_spawn_pause_cycle);
  tcase_add_test(core, test_update_current_state_renders_active_piece);
  tcase_add_test(core, test_delay_obeys_state_and_level_speed);
  tcase_add_test(core, test_matrix_to_defalt_keeps_existing_field);
  suite_add_tcase(suite, core);
  return suite;
}

int main(void) {
  Suite* suite = tetris_suite();
  SRunner* runner = srunner_create(suite);
  srunner_run_all(runner, CK_NORMAL);
  int failed = srunner_ntests_failed(runner);
  srunner_free(runner);
  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}