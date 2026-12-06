#include "game_api.h"
#include "snake/inc/fsm.h"
#include "snake/inc/game_model.h"

namespace {

struct GameRuntime {
    s21::GameModel model;
    s21::fsm controller{model};
};

GameRuntime& runtime() {
    static GameRuntime game;
    return game;
}

}  // namespace

void userInput(UserAction_t action, bool hold) {
   if(hold){
      OnTimer();
   }
   runtime().controller.sigact(action);
}

void OnTimer() {
    runtime().controller.tick();
}

GameInfo_t updateCurrentState() {
    return runtime().model.get_game_info();
}