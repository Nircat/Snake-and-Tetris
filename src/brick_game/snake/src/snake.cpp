#include "snake.h"

namespace s21{

    Snake::Snake(){
        for (int i = 0; i < kInitialSnakeLength; ++i) {
            segments_.push_back({center_x + kInitialSnakeLength - 1 - i,
                                 center_y});
        }
        direction_ = Direction::Up;
    }
    const std::deque<Point>& Snake::get_segments() const{
        return segments_;
    }

    void Snake::set_direction(const UserAction_t action){
        if (turned_since_move_)
            return;

        if (action == UserAction_t::Up && direction_ != Direction::Down)
            this->direction_ = Direction::Up;
        else if (action == UserAction_t::Down && direction_ != Direction::Up)
            this->direction_ = Direction::Down;
        else if (action == UserAction_t::Left && direction_ != Direction::Right)
            this->direction_ = Direction::Left;
        else if (action == UserAction_t::Right && direction_ != Direction::Left)
            this->direction_ = Direction::Right;

        turned_since_move_ = true;
    }

    Point Snake::next_head() const{
        const Point head = segments_.front();

        switch (this->direction_) {
            case Direction::Up: return {head.x, head.y - 1};
            case Direction::Down: return {head.x, head.y + 1};
            case Direction::Left: return {head.x - 1, head.y};
            case Direction::Right: return {head.x + 1, head.y};
        }
        return head;
    }

    void Snake::move(bool grow){
        segments_.push_front(next_head());
        if (!grow) segments_.pop_back();

        turned_since_move_ = false;
    }

    void Snake::reset(){
        this->direction_ = Direction::Up;
        turned_since_move_ = false;
        this->segments_.resize(kInitialSnakeLength);
        for (int i = 0; i < kInitialSnakeLength; ++i) {
            segments_[i] = {center_x + kInitialSnakeLength - 1 - i, center_y};
        }
    }

    bool Snake::contains(const Point& point) const{
        for(const Point& seg: segments_){
            if(seg == point){
                return true;
            }
        }
        return false;
    }

}  // namespace s21