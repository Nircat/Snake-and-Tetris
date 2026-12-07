#ifndef S21_SNAKE_GAME_TYPES_H
#define S21_SNAKE_GAME_TYPES_H

namespace s21{

    inline constexpr int kFieldWidth = 10;
    inline constexpr int kFieldHeight = 20;
    inline constexpr int kInitialSnakeLength = 4;
    inline constexpr int kMaxSnakeLength = 200;
    constexpr int kInitialIntervalMs = 500;
    constexpr int kLevelStepMs = 40;
    constexpr int kMinimumIntervalMs = 100;

    inline constexpr int center_x = kFieldWidth / 2;
    inline constexpr int center_y = kFieldHeight / 2;

    enum class GameState { kstart, klost, kmoving, kpause, kwon};

    enum class Direction {Up, Down, Right, Left};


    struct Point
    {
        int x;
        int y;

        bool operator==(const Point& other) const{
            return x == other.x && y == other.y;
        }
        
    };

} // namespace s21

#endif // S21_SNAKE_GAME_TYPES_H