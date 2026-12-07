#define _POSIX_C_SOURCE 199309L

#include "../../brick_game/tetris/tetris.h"
#include "frontend.h"

static void game_loop(struct timespec* last_step_time);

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

  game_loop(&last_step_time);

  endwin();
  return 0;
}

static void game_loop(struct timespec* last_step_time) {
  bool game_running = true;

  while (game_running) {
    int key = getch();

    // если клавиша
    if (key != ERR) {
      UserAction_t action;
      if (parse_action(key, &action)) {
        if (action == Terminate) {
          game_running = false;
        } else {
          userInput(action, false);
        }
      }
    }

    // Если не клавиша
    GameInfo_t info = updateCurrentState();
    if (delay(last_step_time, info.speed)) {
      OnTimer();
    }

    // отрисовка
    erase();
    info = updateCurrentState();
    drawfield(info.field);

    if (info.pause == 2) {  // Game Over
      print_game_over();
    }

    if (info.pause == 1) {  // Pause
      print_pause();
    }

    draw_sidebar(&info);  // боковая панель
    refresh();
  }
}
