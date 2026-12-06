#define _POSIX_C_SOURCE 199309L
#include "highscore.h"
#include "tetris.h"

#define BASE_I 1
#define BASE_J 4

figures INITIAL_FIGURES = {
    {// 1. Линия (I) — Красная
     {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}}},
    {// 2. L-образная (L) — Оранжевая
     {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}}},
    {// 3. J-образная (J) — Жёлтая
     {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}},
     {{1, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}},
    {// 4. Квадрат (O) — Розовый (не меняется при повороте)
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}},
    {// 5. S-образная (S) — Зелёная
     {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
     {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}}},
    {// 6. T-образная (T) — Синяя
     {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{0, 1, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}},
    {// 7. Z-образная (Z) — Фиолетовая
     {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 1, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
     {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
     {{0, 0, 1, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}}};

// ТЗ
void userInput(UserAction_t action, bool hold) {
  (void)hold;
  GameContext_t* ctx = get_game_context();

  switch (ctx->state) {
    case START_STATE:
      start_state(action);
      break;
    case SPAWN_STATE:
      spawn_figure(ctx);
      break;
    case MOVING_STATE:
      move_state(ctx, action);
      break;
    case PAUSE_STATE:
      if (action == Pause) {
        ctx->state = MOVING_STATE;
        ctx->info.pause = 0;
      }
      break;
    case GAMEOVER_STATE:
      start_state(action);
      break;
    default:
      break;
  }
}

// запрашивает слепок данных для отрисовки
GameInfo_t updateCurrentState() {
  GameContext_t* ctx = get_game_context();

  static int display_data[FIELD_HEIGHT][FIELD_WIDTH];
  static int* display_field[FIELD_HEIGHT];

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    display_field[i] = display_data[i];
    for (int j = 0; j < FIELD_WIDTH; j++) {
      display_data[i][j] = ctx->info.field[i][j];
    }
  }

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (ctx->current.figureList[ctx->current.rotation_type][i][j] != 0) {
        int field_y = ctx->current.i + i;
        int field_x = ctx->current.j + j;
        if (field_y >= 0 && field_y < FIELD_HEIGHT && field_x >= 0 &&
            field_x < FIELD_WIDTH) {
          display_field[field_y][field_x] = 1;
        }
      }
    }
  }
  GameInfo_t snapshot = ctx->info;
  snapshot.field = display_field;
  return snapshot;
}

GameContext_t* get_game_context(void) {
  static GameContext_t context = {0};
  static bool memory_allocated = false;

  if (!memory_allocated) {
    create_field(&context.info.field);
    create_next_matrix(&context.info.next);

    context.state = START_STATE;
    context.info.high_score = LoadHighScore();
    memory_allocated = true;
  }

  return &context;
}

// Этапы КА и их функции
void init_game(GameContext_t* ctx) {
  ctx->info.score = 0;
  ctx->info.level = 1;
  ctx->info.speed = 1;
  ctx->info.pause = 0;

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ctx->info.field[i][j] = 0;
      ctx->info.field[i][j] = 0;
    }
  }

  ctx->next_type = (FigureType_t)(rand() % FIGURE_COUNT);
  set_next_figure(ctx);
}

void start_state(UserAction_t action) {
  if (action == Start) {
    GameContext_t* ctx = get_game_context();
    init_game(ctx);
    ctx->state = SPAWN_STATE;
    spawn_figure(ctx);
  }
}

bool spawn_figure(GameContext_t* ctx) {
  set_current_figure(ctx);

  if (!is_space(ctx->current.figureList[ctx->current.rotation_type],
                ctx->info.field, ctx->current.i, ctx->current.j)) {
    ctx->state = GAMEOVER_STATE;
    ctx->info.pause = 2;
    return false;
  }

  ctx->next_type = (FigureType_t)(rand() % FIGURE_COUNT);
  set_next_figure(ctx);

  ctx->state = MOVING_STATE;
  return true;
}

void move_state(GameContext_t* ctx, UserAction_t action) {
  switch (action) {
    case Right:
      move_right(&ctx->current,
                 ctx->info.field);  // менять стадию, если атачинг то спавн
      break;
    case Left:
      move_left(&ctx->current, ctx->info.field);
      break;
    case Down:
      move_down_user(ctx);
      break;
    case Action:
      if (is_space(
              ctx->current.figureList[(ctx->current.rotation_type + 1) % 4],
              ctx->info.field, ctx->current.i, ctx->current.j)) {
        ctx->current.rotation_type = (ctx->current.rotation_type + 1) % 4;
      }
      break;
    case Pause:
      ctx->info.pause = 1;
      ctx->state = PAUSE_STATE;
      break;
    case NoAction:
      move_down(ctx);
      break;
    default:
      break;
  }
}

void attaching_state(GameContext_t* ctx) {
  // фиксирую фигуру
  set_figure_to_matrix(&ctx->current, ctx->info.field);

  int cleared_lines = 0;
  int write_row = FIELD_HEIGHT - 1;

  for (int read_row = FIELD_HEIGHT - 1; read_row >= 0; read_row--) {
    bool is_full = true;
    for (int col = 0; col < FIELD_WIDTH && is_full; col++) {
      is_full = ctx->info.field[read_row][col] != 0;
    }

    if (is_full) {
      cleared_lines++;
    } else {
      if (write_row != read_row) {
        for (int col = 0; col < FIELD_WIDTH; col++) {
          ctx->info.field[write_row][col] = ctx->info.field[read_row][col];
        }
      }
      write_row--;
    }
  }

  while (write_row >= 0) {
    for (int col = 0; col < FIELD_WIDTH; col++) {
      ctx->info.field[write_row][col] = 0;
    }
    write_row--;
  }

  if (cleared_lines > 0) {
    const int points[5] = {0, 100, 300, 700, 1500};
    ctx->info.score += points[cleared_lines];
    if (ctx->info.score > ctx->info.high_score) {
      ctx->info.high_score = ctx->info.score;
      SaveHighScore(ctx->info.high_score);
    }
    ctx->info.level = ctx->info.score / 600 + 1;
    if (ctx->info.level > 10) {
      ctx->info.level = 10;
    }
  }

  ctx->state = SPAWN_STATE;
}

// таймер
bool delay(struct timespec* last_step_time) {
  // таймер
  struct timespec current_time;
  clock_gettime(CLOCK_MONOTONIC, &current_time);
  GameContext_t* ctx = get_game_context();

  long long elapsed_ms =
      (current_time.tv_sec - last_step_time->tv_sec) * 1000LL +
      (current_time.tv_nsec - last_step_time->tv_nsec) / 1000000LL;

  int GAME_SPEED = 1000 - (ctx->info.level - 1) * 90;
  ctx->info.speed = GAME_SPEED;

  // Если не клавиша
  if (elapsed_ms >= GAME_SPEED && ctx->state != START_STATE &&
      ctx->state != GAMEOVER_STATE) {
    *last_step_time = current_time;
    return true;
  }

  return false;
}

// Работа с полем
int create_field(int*** field) {
  *field = (int**)malloc(sizeof(int*) * FIELD_HEIGHT);

  if (*field == NULL) {
    return 1;
  }

  for (int i = 0; i < FIELD_HEIGHT; i++) {
    (*field)[i] = (int*)calloc(FIELD_WIDTH, sizeof(int));
    if ((*field)[i] == NULL) {
      for (int k = 0; k < i; k++) {
        free((*field)[k]);
      }

      free(*field);
      return 1;
    }
  }
  return 0;
}

int create_next_matrix(int*** next) {
  *next = (int**)malloc(sizeof(int*) * 4);
  if (*next == NULL) return 1;

  for (int i = 0; i < 4; i++) {
    (*next)[i] = (int*)calloc(4, sizeof(int));
    if ((*next)[i] == NULL) {
      for (int k = 0; k < i; k++) free((*next)[k]);
      free(*next);
      return 1;
    }
  }
  return 0;
}

void matrix_to_defalt(GameContext_t* ctx) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      ctx->info.field[i][j] = ctx->info.field[i][j];
    }
  }
}

void set_figure_to_matrix(CurrrentFigure_t* current_figure, int** field) {
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (i < 4 && j < 4 &&
          current_figure->figureList[current_figure->rotation_type][i][j] !=
              0) {
        int index_y = current_figure->i + i;
        int index_x = current_figure->j + j;

        field[index_y][index_x] = 1;
      }
    }
  }
}

// Функции для работы с фигурами
void set_next_figure(GameContext_t* ctx) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      ctx->info.next[i][j] = INITIAL_FIGURES[ctx->next_type][0][i][j];
    }
  }
}

void set_current_figure(GameContext_t* ctx) {
  ctx->current.i = BASE_I;
  ctx->current.j = BASE_J;
  ctx->current.rotation_type = 0;
  for (int rot = 0; rot < 4; rot++) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        ctx->current.figureList[rot][i][j] =
            INITIAL_FIGURES[ctx->next_type][rot][i][j];
      }
    }
  }
}

// Проверка места, true если есть
bool is_space(int figure[4][4], int** field, int i, int j) {
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) {
      if (figure[row][col] != 0) {
        int field_y = i + row;  // переделать фунции на ctx
        int field_x = j + col;

        if (field_y < 0 || field_y >= FIELD_HEIGHT || field_x < 0 ||
            field_x >= FIELD_WIDTH || field[field_y][field_x] != 0) {
          return false;
        }
      }
    }
  }

  return true;
}

// Функции для перемещения
void move_right(CurrrentFigure_t* current_figure, int** field) {
  if (is_space(current_figure->figureList[current_figure->rotation_type], field,
               current_figure->i, current_figure->j + 1)) {
    current_figure->j += 1;
  }
}

void move_left(CurrrentFigure_t* current_figure, int** field) {
  if (is_space(current_figure->figureList[current_figure->rotation_type], field,
               current_figure->i, current_figure->j - 1)) {
    current_figure->j -= 1;
  }
}

void move_down(GameContext_t* ctx) {
  if (is_space(ctx->current.figureList[ctx->current.rotation_type],
               ctx->info.field, ctx->current.i + 1, ctx->current.j)) {
    ctx->current.i += 1;
  } else {
    attaching_state(ctx);
  }
}

void move_down_user(GameContext_t* ctx) {
  // для себя
  // if(is_space(ctx->current.figureList[ctx->current.rotation_type],
  // ctx->info.field, ctx->current.i + 1, ctx->current.j)){
  //      ctx->current.i += 1;
  // }
  // else{
  //     attaching_state(ctx);
  // }
  // По ТЗ
  while (is_space(ctx->current.figureList[ctx->current.rotation_type],
                  ctx->info.field, ctx->current.i + 1, ctx->current.j)) {
    ctx->current.i += 1;
  }
  attaching_state(ctx);
}
