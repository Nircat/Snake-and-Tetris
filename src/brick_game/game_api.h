#ifndef S21_GAME_API_H_
#define S21_GAME_API_H_

#include <stdbool.h>
#include <stdlib.h>
#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20


#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

typedef struct {
  int** field;
  int** next;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState(void);

void OnTimer();

#ifdef __cplusplus
}
#endif

#endif  // S21_GAME_API_H_
