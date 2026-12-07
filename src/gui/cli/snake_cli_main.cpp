#define _POSIX_C_SOURCE 199309L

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
      UserAction_t action = get_action(key);
      bool hold = action == UserAction_t::Action;

      if (action == Terminate) {
        game_running = false;
      } else {
        userInput(action, hold);
      }
    }

    // Если не клавиша
    GameInfo_t info = updateCurrentState();

    if (delay(last_step_time, info.speed)) {
      OnTimer();
      info = updateCurrentState();
    }

    // отрисовка
    erase();
    drawfield(info.field);
    draw_sidebar(&info);

    if (info.pause == 2) print_game_over();  // Game Over
    if (info.pause == 1) print_pause();      // Pause

    refresh();
  }
}
