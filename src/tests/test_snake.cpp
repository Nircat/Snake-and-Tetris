#include <gtest/gtest.h>

#include <cstdlib>
#include <memory>

#include "fsm.h"
#include "game_model.h"
#include "snake.h"

namespace s21 {
namespace {

Point head(const Snake& snake) { return snake.get_segments().front(); }

void start_game(GameModel& model, fsm& controller) {
  EXPECT_EQ(model.get_state(), GameState::kstart);
  controller.sigact(UserAction_t::Start);
  EXPECT_EQ(model.get_state(), GameState::kmoving);
}

TEST(SnakeTest, StartsWithRequiredLengthAndInField) {
  Snake snake;

  ASSERT_EQ(snake.get_segments().size(), kInitialSnakeLength);
  for (const Point& segment : snake.get_segments()) {
    EXPECT_GE(segment.x, 0);
    EXPECT_LT(segment.x, kFieldWidth);
    EXPECT_GE(segment.y, 0);
    EXPECT_LT(segment.y, kFieldHeight);
  }
}

TEST(SnakeTest, NormalMoveKeepsLengthAndGrowthAddsOneSegment) {
  Snake snake;
  const std::size_t initial_length = snake.get_segments().size();
  const Point initial_head = head(snake);

  snake.move(false);
  EXPECT_EQ(snake.get_segments().size(), initial_length);
  EXPECT_EQ(head(snake), (Point{initial_head.x, initial_head.y - 1}));

  snake.move(true);
  EXPECT_EQ(snake.get_segments().size(), initial_length + 1);
}

TEST(SnakeTest, RejectingReverseTurnDoesNotConsumeTurnForCurrentTick) {
  Snake snake;
  const Point initial_head = head(snake);

  snake.set_direction(UserAction_t::Down);
  snake.set_direction(UserAction_t::Left);

  EXPECT_EQ(snake.next_head(), (Point{initial_head.x - 1, initial_head.y}));
}

TEST(SnakeTest, AcceptsAtMostOneDirectionChangePerMove) {
  Snake snake;
  const Point initial_head = head(snake);

  snake.set_direction(UserAction_t::Left);
  snake.set_direction(UserAction_t::Down);
  EXPECT_EQ(snake.next_head(), (Point{initial_head.x - 1, initial_head.y}));

  snake.move(false);
  snake.set_direction(UserAction_t::Down);
  EXPECT_EQ(snake.next_head(), (Point{initial_head.x - 1, initial_head.y + 1}));
}

TEST(GameModelTest, SnapshotHasFieldAndAppleOutsideSnake) {
  GameModel model;
  const GameInfo_t info = model.get_game_info();

  ASSERT_NE(info.field, nullptr);
  EXPECT_EQ(info.next, nullptr);
  EXPECT_EQ(info.score, 0);
  EXPECT_EQ(info.level, 1);
  EXPECT_EQ(info.speed, kInitialIntervalMs);

  int snake_cells = 0;
  int apple_cells = 0;
  for (int y = 0; y < kFieldHeight; ++y) {
    for (int x = 0; x < kFieldWidth; ++x) {
      snake_cells += info.field[y][x] == 1;
      apple_cells += info.field[y][x] == 2;
    }
  }
  EXPECT_EQ(snake_cells, kInitialSnakeLength);
  EXPECT_EQ(apple_cells, 1);
}

TEST(GameModelTest, SpawnedAppleNeverOverlapsSnake) {
  std::srand(17);
  GameModel model;

  for (int attempt = 0; attempt < 100; ++attempt) {
    model.spawn_apple();
    const GameInfo_t info = model.get_game_info();
    int apple_cells = 0;
    for (int y = 0; y < kFieldHeight; ++y) {
      for (int x = 0; x < kFieldWidth; ++x) {
        if (info.field[y][x] == 2) {
          ++apple_cells;
          EXPECT_FALSE(model.get_snake().contains({x, y}));
        }
      }
    }
    EXPECT_EQ(apple_cells, 1);
  }
}

TEST(GameModelTest, CollisionAllowsVacatingTailButDetectsBody) {
  GameModel model;
  Snake& snake = model.get_snake();

  snake.move(false);
  snake.set_direction(UserAction_t::Left);
  snake.move(false);
  snake.set_direction(UserAction_t::Down);

  EXPECT_FALSE(model.is_crush(false));
  EXPECT_TRUE(model.is_crush(true));
}

TEST(GameModelTest, CollisionDetectsNonTailBodySegment) {
  GameModel model;
  Snake& snake = model.get_snake();

  snake.move(true);
  snake.set_direction(UserAction_t::Left);
  snake.move(true);
  snake.set_direction(UserAction_t::Down);

  EXPECT_TRUE(model.is_crush(false));
}

TEST(GameModelFsmTest, SelfCollisionTransitionsToLost) {
  GameModel model;
  fsm controller(model);
  start_game(model, controller);
  Snake& snake = model.get_snake();

  snake.move(true);
  snake.set_direction(UserAction_t::Left);
  snake.move(true);
  snake.set_direction(UserAction_t::Down);

  controller.tick();
  EXPECT_EQ(model.get_state(), GameState::klost);
  EXPECT_EQ(model.get_game_info().pause, 2);
}

TEST(GameModelFsmTest, EatingAppleGrowsSnakeAndAddsOnePoint) {
  std::unique_ptr<GameModel> model;
  constexpr Point next_head{center_x + kInitialSnakeLength - 1, center_y - 1};

  for (unsigned int seed = 0; seed < 10000 && !model; ++seed) {
    std::srand(seed);
    auto candidate = std::make_unique<GameModel>();
    const GameInfo_t info = candidate->get_game_info();
    if (info.field[next_head.y][next_head.x] == 2) {
      model = std::move(candidate);
    }
  }

  ASSERT_NE(model, nullptr)
      << "Could not seed an apple directly ahead of Snake";
  fsm controller(*model);
  start_game(*model, controller);

  controller.tick();

  EXPECT_EQ(model->get_score(), 1);
  EXPECT_EQ(model->get_snake().get_segments().size(), kInitialSnakeLength + 1);
}

TEST(GameModelTest, FivePointsIncreaseLevelAndSpeed) {
  GameModel model;
  for (int apple = 0; apple < 5; ++apple) {
    model.collect_apple();
  }

  const GameInfo_t info = model.get_game_info();
  EXPECT_EQ(model.get_score(), 5);
  EXPECT_EQ(info.level, 2);
  EXPECT_EQ(info.speed, kInitialIntervalMs - kLevelStepMs);
}

TEST(GameModelTest, LevelIsCappedAndSpeedHasMinimum) {
  GameModel model;
  for (int apple = 0; apple < 100; ++apple) {
    model.collect_apple();
  }

  const GameInfo_t info = model.get_game_info();
  EXPECT_EQ(info.level, 10);
  EXPECT_GE(info.speed, kMinimumIntervalMs);
  EXPECT_EQ(info.speed, kInitialIntervalMs - 9 * kLevelStepMs);
}

TEST(GameModelFsmTest, StartPauseResumeAndPausedTick) {
  GameModel model;
  fsm controller(model);
  start_game(model, controller);

  controller.sigact(UserAction_t::Pause);
  EXPECT_EQ(model.get_state(), GameState::kpause);
  EXPECT_EQ(model.get_game_info().pause, 1);
  const Point paused_head = head(model.get_snake());

  controller.tick();
  EXPECT_EQ(head(model.get_snake()), paused_head);

  controller.sigact(UserAction_t::Pause);
  EXPECT_EQ(model.get_state(), GameState::kmoving);
  EXPECT_EQ(model.get_game_info().pause, 0);
}

TEST(GameModelFsmTest, TickMovesSnakeOnlyAfterStart) {
  GameModel model;
  fsm controller(model);
  const Point initial_head = head(model.get_snake());

  controller.tick();
  EXPECT_EQ(head(model.get_snake()), initial_head);

  start_game(model, controller);
  controller.tick();
  EXPECT_EQ(head(model.get_snake()),
            (Point{initial_head.x, initial_head.y - 1}));
}

TEST(GameModelFsmTest, WallCollisionSetsLostStateAndCanRestart) {
  GameModel model;
  fsm controller(model);
  start_game(model, controller);

  for (int tick = 0; tick < kFieldHeight / 2 + 1; ++tick) {
    controller.tick();
  }

  EXPECT_EQ(model.get_state(), GameState::klost);
  EXPECT_EQ(model.get_game_info().pause, 2);

  controller.sigact(UserAction_t::Start);
  EXPECT_EQ(model.get_state(), GameState::kstart);
  EXPECT_EQ(model.get_score(), 0);
  EXPECT_EQ(model.get_snake().get_segments().size(), kInitialSnakeLength);
  EXPECT_EQ(model.get_game_info().pause, 0);
}

TEST(GameModelTest, NewGameResetsScoreLevelAndSpeed) {
  GameModel model;
  for (int apple = 0; apple < 10; ++apple) {
    model.collect_apple();
  }
  model.set_state(GameState::klost);
  model.set_lost();

  model.new_game();
  const GameInfo_t info = model.get_game_info();

  EXPECT_EQ(model.get_score(), 0);
  EXPECT_EQ(info.level, 1);
  EXPECT_EQ(info.speed, kInitialIntervalMs);
  EXPECT_EQ(info.pause, 0);
  EXPECT_EQ(model.get_snake().get_segments().size(), kInitialSnakeLength);
}

}  // namespace
}  // namespace s21
