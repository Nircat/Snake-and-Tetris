#define _POSIX_C_SOURCE 199309L

#include "frontend.h"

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
        if (field[y][x] == 2) {
          mvprintw(screen_y, 1 + x * 2, "()");
        } else if (field[y][x] == 1) {
          mvprintw(screen_y, 1 + x * 2, "[]");
        } else {
          mvprintw(screen_y, 1 + x * 2, "  ");
        }
      }
    }
  }

  return OK;
}

void draw_sidebar(const GameInfo_t* info) {
  const int panel_x = FIELD_WIDTH * 2 + 5;

  mvprintw(1, panel_x, "SCORE: %d", info->score);
  mvprintw(2, panel_x, "BEST SCORE: %d", info->high_score);
  mvprintw(3, panel_x, "LEVEL: %d", info->level);
  mvprintw(4, panel_x, "SPEED: %d", info->speed);

  if (info->next != nullptr) {
    mvprintw(7, panel_x, "NEXT:");
    for (int row = 0; row < 4; row++) {
      for (int col = 0; col < 4; col++) {
        mvaddstr(8 + row, panel_x + 1 + col * 2,
                 info->next[row][col] ? "[]" : "  ");
      }
    }
  }
  mvprintw(14, panel_x, "Arrows: move");
  mvprintw(15, panel_x, "Space: rotate");
  mvprintw(16, panel_x, "S: start");
  mvprintw(17, panel_x, "P: pause");
  mvprintw(18, panel_x, "Q: quit");
}

void print_pause() {
  mvprintw(FIELD_HEIGHT / 2, FIELD_WIDTH - 3, "PAUSE");
  mvprintw(FIELD_HEIGHT / 2 + 1, 1, "Press \"Psrand\" to begin");
}
void print_game_over() {
  mvprintw(FIELD_HEIGHT / 2, FIELD_WIDTH - 3, "GAME OVER");
  mvprintw(FIELD_HEIGHT / 2 + 1, 1, "Press\"S\" to restart");
}

// parser
UserAction_t get_action(int key) {
  UserAction_t action;
  return parse_action(key, &action) ? action : Action;
}

bool parse_action(int key, UserAction_t* action) {
  switch (key) {
    case KEY_LEFT:
      *action = Left;
      return true;
    case KEY_RIGHT:
      *action = Right;
      return true;
    case KEY_DOWN:
      *action = Down;
      return true;
    case KEY_UP:
      *action = Up;
      return true;
    case ' ':
      *action = Action;
      return true;
    case 's':
    case 'S':
      *action = Start;
      return true;
    case 'p':
    case 'P':
      *action = Pause;
      return true;
    case 'q':
    case 'Q':
      *action = Terminate;
      return true;
    default:
      return false;
  }
}

// timer
bool delay(struct timespec* last_step_time, int speed) {
  struct timespec current_time;
  clock_gettime(CLOCK_MONOTONIC, &current_time);

  long long elapsed_ms =
      (current_time.tv_sec - last_step_time->tv_sec) * 1000LL +
      (current_time.tv_nsec - last_step_time->tv_nsec) / 1000000LL;

  if (elapsed_ms >= speed) {
    *last_step_time = current_time;
    return true;
  }

  return false;
}