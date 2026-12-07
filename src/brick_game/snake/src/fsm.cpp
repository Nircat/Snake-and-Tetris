#include "fsm.h"
#include "game_model.h"

namespace s21{

    fsm::fsm(GameModel& model) : model_(model) {}

    // get, set metods

    void fsm::sigact(const UserAction_t &action)
    {
        switch (model_.get_state())
        {
            case GameState::kstart:
                on_start_state_(action);
                break;
            case GameState::kmoving:
                on_moving_state_(action);
                break;
            case GameState::kpause:
                on_pause_state_(action);
                break;
            case GameState::klost:
                on_lost_state_(action);
                break;
            case GameState::kwon:
                on_won_state_(action);
                break;
            default:
                break;
        }
    }

    void fsm::on_start_state_(const UserAction_t action){
        if(action == UserAction_t::Start){
            model_.set_state(GameState::kmoving);
        }
    }

    void fsm::on_moving_state_(const UserAction_t &action){
        if(action == UserAction_t::Pause){
            model_.set_pause();
            model_.set_state(GameState::kpause);
        }
        this->model_.get_snake().set_direction(action);
    }

    void fsm::on_pause_state_(const UserAction_t &action){
        if(action == UserAction_t::Pause){
            model_.set_pause();
            model_.set_state(GameState::kmoving);
        }
    }

    void fsm::on_lost_state_(const UserAction_t action){
        if(action == UserAction_t::Start){
            model_.new_game();
            model_.set_state(GameState::kstart);
        }
    }

    void fsm::on_won_state_(const UserAction_t action) {
        if(action == UserAction_t::Start){
            model_.new_game();
            model_.set_state(GameState::kstart);
        }
    }

    void fsm::tick() {
        if (model_.get_state() != GameState::kmoving)
            return;

        const bool grow = model_.is_collect_apple();

        if (model_.is_crush(grow)) {
            model_.set_lost();
            model_.set_state(GameState::klost);
            return;
        }

        model_.get_snake().move(grow);

        if (grow){
            model_.collect_apple();
            model_.spawn_apple();
            if(model_.get_score() >= kMaxSnakeLength){
                model_.set_won();
                model_.set_state(GameState::kwon);
                return;
            }
        }
        
    }

} // namespace s21