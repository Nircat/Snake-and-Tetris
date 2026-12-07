#include "game_model.h"

namespace s21 {

    GameModel::GameModel():
        apple_{},
        snake_{},
        score_(0),
        level_(1),
        speed_(kInitialIntervalMs){
            this->spawn_apple();
    }

    // get, set
    Snake& GameModel::get_snake(){
        return snake_;
    }

    void GameModel::set_state(const GameState state){
        this->state_ = state;
    }

    GameState GameModel::get_state() const{
        return state_;
    }

    int GameModel::get_score() const{
        return score_;
    }

    void GameModel::set_pause(){
        if(state_ == GameState::kpause){
            this->pause_ = 0;
        }

        if(state_ == GameState::kmoving){
            this->pause_ = 1;
        }
    }

    void GameModel::set_lost(){
        this->pause_ = 2;
    }

    void GameModel::set_won()
    {
        this->pause_ = 3;
    }

    // get, set 

    void GameModel::spawn_apple(){
        do {
            apple_.x = rand() % kFieldWidth;
            apple_.y = rand() % kFieldHeight;
        } while (snake_.contains(apple_));
    }

    bool GameModel::is_crush(bool grow) const {
        const Point next = snake_.next_head();

        if (next.x < 0 || next.x >= kFieldWidth ||
            next.y < 0 || next.y >= kFieldHeight) {
            return true;
        }

        const auto& segments = snake_.get_segments();

        for (std::size_t i = 0; i < segments.size(); ++i) {
            if (!grow && i == segments.size() - 1)
                break;

            if (segments[i] == next)
                return true;
        }

        return false;
    }

    bool GameModel::is_collect_apple() const{
        if (this->snake_.next_head() == this->apple_){
            return true;
        }
        return false;
    }

    void GameModel::collect_apple() {
        ++score_;
        level_ = std::min(score_ / 5 + 1, 10);
        speed_ = std::max(kMinimumIntervalMs,
                      kInitialIntervalMs - (level_ - 1) * kLevelStepMs);
    }

    GameInfo_t GameModel::get_game_info(){
        for (auto& row : field_) {
            row.fill(0);
        }

        for (const Point& segment : snake_.get_segments()) {
            if (segment.x >= 0 && segment.x < kFieldWidth &&
                segment.y >= 0 && segment.y < kFieldHeight) {
                field_[segment.y][segment.x] = 1;
            }
        }
        field_[apple_.y][apple_.x] = 2;

        for (int y = 0; y < kFieldHeight; ++y) {
            field_rows_[y] = field_[y].data();
        }

        GameInfo_t info{};
        info.field = field_rows_.data();
        info.next = nullptr;
        info.score = score_;
        info.high_score = high_score_;
        info.level = level_;
        info.speed = speed_;
        info.pause = pause_;
        return info;
    }

    void GameModel::new_game() {
        snake_.reset();   
        this->spawn_apple();
        score_ = 0;
        level_ = 1;
        pause_ = 0;
        speed_ = kInitialIntervalMs;
    }

}  // namespace s21