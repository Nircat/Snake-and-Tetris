#ifndef S21_SNAKE_FSM_H
#define S21_SNAKE_FSM_H

#include "game_types.h"
#include "game_api.h"
#include "game_model.h"



namespace s21{

    class fsm
    {
    private:
        GameModel& model_;
        void on_start_state_(const UserAction_t action);
        void on_moving_state_(const UserAction_t &action);
        void on_pause_state_(const UserAction_t &action);
        void on_lost_state_(const UserAction_t action);
        void on_won_state_(const UserAction_t action);
    public:
        explicit fsm(GameModel& model);
        void sigact(const UserAction_t &action);
        void tick();
    };
    

} // namespace s21


#endif // S21_SNAKE_FSM_H