#include "snake.h"

namespace s21 {

Snake::Snake() {
  for (int i = 0; i < kInitialSnakeLength; ++i) {
    segments_.push_back({center_x + kInitialSnakeLength - 1 - i, center_y});
  }
  direction_ = Direction::Up;
}
const std::deque<Point>& Snake::get_segments() const { return segments_; }

void Snake::set_direction(const UserAction_t action) {
  if (turned_since_move_) return;

  Direction requested_direction = direction_;
  if (action == UserAction_t::Up)
    requested_direction = Direction::Up;
  else if (action == UserAction_t::Down)
    requested_direction = Direction::Down;
  else if (action == UserAction_t::Left)
    requested_direction = Direction::Left;
  else if (action == UserAction_t::Right)
    requested_direction = Direction::Right;
  else
    return;

  const bool is_reverse =
      (direction_ == Direction::Up && requested_direction == Direction::Down) ||
      (direction_ == Direction::Down && requested_direction == Direction::Up) ||
      (direction_ == Direction::Left &&
       requested_direction == Direction::Right) ||
      (direction_ == Direction::Right &&
       requested_direction == Direction::Left);
  if (is_reverse || requested_direction == direction_) return;

  direction_ = requested_direction;
  turned_since_move_ = true;
}

Point Snake::next_head() const {
  const Point head = segments_.front();

  switch (this->direction_) {
    case Direction::Up:
      return {head.x, head.y - 1};
    case Direction::Down:
      return {head.x, head.y + 1};
    case Direction::Left:
      return {head.x - 1, head.y};
    case Direction::Right:
      return {head.x + 1, head.y};
  }
  return head;
}

void Snake::move(bool grow) {
  segments_.push_front(next_head());
  if (!grow) segments_.pop_back();

  turned_since_move_ = false;
}

void Snake::reset() {
  this->direction_ = Direction::Up;
  turned_since_move_ = false;
  this->segments_.resize(kInitialSnakeLength);
  for (int i = 0; i < kInitialSnakeLength; ++i) {
    segments_[i] = {center_x + kInitialSnakeLength - 1 - i, center_y};
  }
}

bool Snake::contains(const Point& point) const {
  for (const Point& seg : segments_) {
    if (seg == point) {
      return true;
    }
  }
  return false;
}

}  // namespace s21