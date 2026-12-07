#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include <qwidget.h>

#include <QGridLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <array>

#include "game_api.h"

class GameField : public QWidget {
  Q_OBJECT

 private:
  std::array<std::array<int, FIELD_WIDTH>, FIELD_HEIGHT> field_{};
  int status_ = 0;
  bool isTetris_ = false;

 public:
  GameField();
  void setGameInfo(const GameInfo_t& info);

 protected:
  void paintEvent(QPaintEvent* e) override;
};

class SideField : public QWidget {
  Q_OBJECT

 private:
  QLabel* scoreLabel_;
  QLabel* highScoreLabel_;
  QLabel* levelLabel_;
  QLabel* speedLabel_;
  QLabel* nextTitleLabel_;
  QLabel* titleLabel_;
  QWidget* nextPreview_;
  std::array<QLabel*, 16> nextCells_{};

 public:
  SideField();
  void setGameInfo(const GameInfo_t& info);
};

#endif  // GAME_FIELD_H