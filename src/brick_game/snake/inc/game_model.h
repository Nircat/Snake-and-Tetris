#ifndef S21_SNAKE_GAME_MODEL_H
#define S21_SNAKE_GAME_MODEL_H

#include "snake.h"
#include "game_types.h"
#include "game_api.h"
#include <random>
#include <array>

namespace s21{

    class GameModel
    {      
    private:
        Point apple_;
        Snake snake_;
        GameState state_ = GameState::kstart;
        int score_ = 0;
        int high_score_ = 0;
        int level_ = 1;
        int speed_ = kInitialIntervalMs;
        int pause_ = 0;
        std::array<std::array<int, kFieldWidth>, kFieldHeight> field_{};
        std::array<int*, kFieldHeight> field_rows_{};

    public:
        GameModel();
        bool is_collect_apple() const;
        bool is_crush(bool grow) const;
        void spawn_apple();
        void collect_apple();

        Snake &get_snake();
        GameState get_state() const;
        void set_state(const GameState state);
        int get_score() const;
        GameInfo_t get_game_info();

        void set_pause();
        void set_lost();
        void set_won();

        void new_game();
        
    };

    
}// namespace s21

#endif // S21_SNAKE_GAME_MODEL_H