#ifndef FRONTEND_H
#define FRONTEND_H

#include <ncurses.h>
#include <time.h>

#include "../../brick_game/game_api.h"

#ifdef __cplusplus
extern "C" {
#endif

void draw_sidebar(const GameInfo_t* info);
int drawfield(int** field);
UserAction_t get_action(int key);
bool parse_action(int key, UserAction_t* action);
bool delay(struct timespec* last_step_time, int interval_ms);
void print_pause(void);
void print_game_over(void);

#ifdef __cplusplus
}
#endif

#endif  // FRONTEND_H