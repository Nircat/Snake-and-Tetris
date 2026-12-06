#ifndef S21_SNAKE_SNAKE_H
#define S21_SNAKE_SNAKE_H

#include "game_types.h"
#include "game_api.h"
#include <deque>


namespace s21{

    class Snake{

        private:
            std::deque<Point> segments_;
            Direction direction_;
            bool turned_since_move_ = false;

        public:
            Snake();
            // get, set metods
            void set_direction(const UserAction_t action);
            const std::deque<Point>& get_segments() const;

            Point next_head() const;
            void move(bool grow);
            void reset();
            bool contains(const Point& point) const;
       
            
    };


} //namespace s21

#endif // S21_SNAKE_SNAKE_H