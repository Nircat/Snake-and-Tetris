#include <gtest/gtest.h>

#include "game_model.h"

namespace s21::snake {

TEST(GameModelFsmTest, StartMovesFromReadyToRunning) {
  GTEST_SKIP() << "TODO(student): создать модель и проверить переход Start.";
}

TEST(GameModelFsmTest, PauseAndResumeChangeState) {
  GTEST_SKIP() << "TODO(student): проверить оба перехода паузы.";
}

TEST(GameModelTest, EatingAppleAddsOnePointAndSegment) {
  GTEST_SKIP() << "TODO(student): подготовить состояние и проверить рост/счёт.";
}

TEST(GameModelTest, WallOrSelfCollisionLoses) {
  GTEST_SKIP() << "TODO(student): проверить оба варианта поражения.";
}

TEST(GameModelTest, ReachingMaximumLengthWins) {
  GTEST_SKIP() << "TODO(student): проверить победу при длине 200.";
}

}  // namespace s21::snake