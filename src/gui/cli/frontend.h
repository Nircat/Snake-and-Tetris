#ifndef FRONTEND_H
#define FRONTEND_H

#include "../../brick_game/game_api.h"
#include <ncurses.h>
#include <time.h>


void draw_sidebar(const GameInfo_t* info);
int drawfield(int** field);
UserAction_t get_action(int key);
bool delay(struct timespec* last_step_time, int speed);
void game_loop(struct timespec* last_step_time);
void print_pause();
void print_game_over();

#endif // FRONTEND_H