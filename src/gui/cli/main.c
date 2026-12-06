#define _POSIX_C_SOURCE 199309L
#include <ncurses.h>

#include "../../brick_game/tetris/tetris.h"

int drawfield(int** field) {
  int right_border_x =
      1 + FIELD_WIDTH * 2;  // столбец правой стенки (1 + 10 * 2 = 21)

  for (int screen_y = 0; screen_y < FIELD_HEIGHT + 2; screen_y++) {
    for (int screen_x = 0; screen_x < FIELD_WIDTH + 2; screen_x++) {
      if (screen_x == 0 && (screen_y == 0 || screen_y == FIELD_HEIGHT + 1)) {
        mvprintw(screen_y, 0, "+");
      } else if (screen_x == FIELD_WIDTH + 1 &&
                 (screen_y == 0 || screen_y == FIELD_HEIGHT + 1)) {
        mvprintw(screen_y, right_border_x, "+");
      } else if (screen_x == 0) {
        mvprintw(screen_y, 0, "|");
      } else if (screen_x == FIELD_WIDTH + 1) {
        mvprintw(screen_y, right_border_x, "|");
      } else if (screen_y == 0 || screen_y == FIELD_HEIGHT + 1) {
        int x = screen_x - 1;
        mvprintw(screen_y, 1 + x * 2, "--");
      } else {
        int y = screen_y - 1;
        int x = screen_x - 1;
        mvprintw(screen_y, 1 + x * 2, field[y][x] ? "[]" : "  ");
      }
    }
  }

  return OK;
}
static void draw_sidebar(const GameInfo_t* info);

static void draw_sidebar(const GameInfo_t* info) {
  const int panel_x = FIELD_WIDTH * 2 + 5;

  mvprintw(1, panel_x, "SCORE: %d", info->score);
  mvprintw(2, panel_x, "BEST SCORE: %d", info->high_score);
  mvprintw(3, panel_x, "LEVEL: %d", info->level);
  mvprintw(4, panel_x, "SPEED: %d", info->speed);

  mvprintw(7, panel_x, "NEXT:");
  for (int row = 0; row < 4; row++) {
    for (int col = 0; col < 4; col++) {
      mvaddstr(8 + row, panel_x + 1 + col * 2,
               info->next[row][col] ? "[]" : "  ");
    }
  }

  mvprintw(14, panel_x, "Arrows: move");
  mvprintw(15, panel_x, "Space: rotate");
  mvprintw(16, panel_x, "S: start");
  mvprintw(17, panel_x, "P: pause");
  mvprintw(18, panel_x, "Q: quit");
}

// Парсер действий
UserAction_t get_action(int key) {
  switch (key) {
    case KEY_LEFT:
      return Left;
    case KEY_RIGHT:
      return Right;
    case KEY_DOWN:
      return Down;
    case KEY_UP:
      return Up;
    case ' ':
      return Action;
    case 's':
    case 'S':
      return Start;
    case 'p':
    case 'P':
      return Pause;
    case 'q':
    case 'Q':
      return Terminate;
    default:
      return NoAction;
  }
}

int main() {
  // ncurses
  initscr();
  cbreak();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);
  timeout(50);  // getch ждет

  srand(time(0));

  // Таймер
  struct timespec last_step_time;
  clock_gettime(CLOCK_MONOTONIC, &last_step_time);

  bool game_running = true;

  while (game_running) {
    int key = getch();

    // если клавиша
    if (key != ERR) {
      UserAction_t action = get_action(key);

      if (action == Terminate) {
        game_running = false;
      } else {
        userInput(action, false);
      }
    }

    // Если не клавиша
    if (delay(&last_step_time)) {
      userInput(NoAction, false);
    }

    // отрисовка
    erase();
    GameInfo_t info = updateCurrentState();
    drawfield(info.field);

    if (info.pause == 2) {  // Game Over
      mvprintw(FIELD_HEIGHT / 2, FIELD_WIDTH - 3, "GAME OVER");
      mvprintw(FIELD_HEIGHT / 2 + 1, 1, "Press\"S\" to restart");
    }

    if (info.pause == 1) {  // Pause
      mvprintw(FIELD_HEIGHT / 2, FIELD_WIDTH - 3, "PAUSE");
      mvprintw(FIELD_HEIGHT / 2 + 1, 1, "Press \"P\" to begin");
    }

    draw_sidebar(&info);  // боковая панель
    refresh();
  }

  endwin();

  return 0;
}

