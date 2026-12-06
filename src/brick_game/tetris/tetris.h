#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

// По ТЗ
typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  NoAction,
  Action
} UserAction_t;

// Перечисление состояний КА
typedef enum {
  START_STATE,
  SPAWN_STATE,
  MOVING_STATE,
  PAUSE_STATE,
  GAMEOVER_STATE
} GameState_t;

// Типы данных для фигуры
// Массив всех типов фигур и 4 положения вращения
typedef const int figures[7][4][4][4];

// текущая фигура
typedef struct {
  int figureList[4][4][4];
  int i;
  int j;
  int rotation_type;
} CurrrentFigure_t;

// типы фигур перечесление
typedef enum {
  FIGURE_I = 0,
  FIGURE_J,
  FIGURE_L,
  FIGURE_O,
  FIGURE_S,
  FIGURE_T,
  FIGURE_Z,
  FIGURE_COUNT
} FigureType_t;

// По ТЗ
typedef struct {
  int** field;
  int** next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;  // 1 пауза  2 gameover
} GameInfo_t;

// Внутренний контекст библиотеки
typedef struct {
  GameInfo_t info;
  GameState_t state;         // Текущее состояние автомата
  CurrrentFigure_t current;  // Текущая падающая фигура
  FigureType_t next_type;    // Тип следующей фигуры
} GameContext_t;

// Обьявление контекста структуры
GameContext_t* get_game_context(void);

// По ТЗ
GameInfo_t updateCurrentState();
// По ТЗ
void userInput(UserAction_t action, bool hold);

// Для работы с матрицами
int create_field(int*** field);
int create_next_matrix(int*** next);
void matrix_to_defalt(GameContext_t* ctx);
void set_figure_to_matrix(CurrrentFigure_t* current_figure, int** field);

// Для работы с фигурами
void set_next_figure(GameContext_t* ctx);
void set_current_figure(GameContext_t* ctx);

// Возвращает true, если фигура помещается, и false, если поле переполнено (Game
// Over)
bool is_space(int figure[4][4], int** field, int i, int j);

// Стадии игры и их функции
void init_game(GameContext_t* ctx);
void start_state(UserAction_t action);
// Возвращает true, если спавн успешен, и false, если поле переполнено (Game
// Over)
bool spawn_figure(GameContext_t* ctx);
void move_state(GameContext_t* ctx, UserAction_t action);
void attaching_state(GameContext_t* ctx);
// true если не было нажатий до таймера
bool delay(struct timespec* last_step_time);

// Дейсвия игрока
UserAction_t get_action(int key);
void move_right(CurrrentFigure_t* current_figure, int** field);
void move_left(CurrrentFigure_t* current_figure, int** field);
void move_down_user(GameContext_t* ctx);
void move_down(GameContext_t* ctx);

// сделать старт, паузу и проигрыш, обновление лучшего рекорда и запись в файл,
// подправить маке
#endif
