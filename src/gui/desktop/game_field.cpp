#include "game_field.h"

#include <QFont>
#include <QLabel>
#include <QPainter>
#include <QString>
#include <QVBoxLayout>

GameField::GameField() { this->setFixedSize(500, 1000); }

void GameField::setGameInfo(const GameInfo_t& info) {
  status_ = info.pause;
  isTetris_ = info.next != nullptr;

  if (info.field != nullptr) {
    for (int y = 0; y < FIELD_HEIGHT; ++y) {
      for (int x = 0; x < FIELD_WIDTH; ++x) {
        field_[y][x] = info.field[y][x];
      }
    }
  }

  update();
}

void GameField::paintEvent(QPaintEvent* e) {
  Q_UNUSED(e);

  QPainter painter;
  painter.begin(this);

  painter.drawRect(0, 0, width() - 1, height() - 1);  // рамка

  int cellWidth = width() / FIELD_WIDTH;
  int cellHeight = height() / FIELD_HEIGHT;

  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      int x = j * cellWidth;
      int y = i * cellHeight;
      QRect cellRect(x, y, cellWidth, cellHeight);

      if (!isTetris_ && field_[i][j] == 2) {
        painter.setBrush(QColor(Qt::red));
        painter.setPen(QColor(210, 210, 210));
        painter.drawRect(cellRect);
      } else {
        painter.setBrush(field_[i][j] == 0 ? QColor(Qt::white)
                                           : QColor(Qt::green));
        painter.setPen(QColor(210, 210, 210));
        painter.drawRect(cellRect);
      }
    }
  }

  QString message;
  switch (status_) {
    case 1:
      message = "PAUSED\nPress P to resume";
      break;
    case 2:
      message = "GAME OVER\nPress S to restart";
      break;
    case 3:
      message = "YOU WIN!\nPress S to restart";
      break;
    default:
      break;
  }

  if (!message.isEmpty()) {
    painter.fillRect(rect(), QColor(0, 0, 0, 160));

    QFont font = painter.font();
    font.setPointSize(22);
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.drawText(rect().adjusted(16, 16, -16, -16), Qt::AlignCenter,
                     message);
  }

  painter.end();
}

SideField::SideField() {
  setFixedSize(200, 1000);
  setStyleSheet("SideField { background-color: #f2f5f4; }");

  auto* layout = new QVBoxLayout(this);
  layout->setContentsMargins(16, 24, 16, 20);
  layout->setSpacing(18);

  titleLabel_ = new QLabel("SNAKE", this);
  QFont titleFont = titleLabel_->font();
  titleFont.setPointSize(20);
  titleFont.setBold(true);
  titleLabel_->setFont(titleFont);
  titleLabel_->setAlignment(Qt::AlignCenter);
  titleLabel_->setStyleSheet("color: #193b35; padding-bottom: 12px;");

  scoreLabel_ = new QLabel("SCORE\n0", this);
  QFont scoreFont = scoreLabel_->font();
  scoreFont.setPointSize(24);
  scoreFont.setBold(true);
  scoreLabel_->setFont(scoreFont);
  scoreLabel_->setAlignment(Qt::AlignCenter);
  scoreLabel_->setMinimumHeight(100);
  scoreLabel_->setStyleSheet(
      "QLabel { color: #ffffff; background-color: #287a62; "
      "border-radius: 8px; padding: 12px; }");

  highScoreLabel_ = new QLabel("BEST\n0", this);
  levelLabel_ = new QLabel("LEVEL     1", this);
  speedLabel_ = new QLabel("SPEED     1 ms", this);
  nextTitleLabel_ = new QLabel("NEXT", this);
  nextTitleLabel_->setAlignment(Qt::AlignCenter);
  nextPreview_ = new QWidget(this);
  nextPreview_->setFixedSize(112, 112);
  auto* previewLayout = new QGridLayout(nextPreview_);
  previewLayout->setContentsMargins(8, 8, 8, 8);
  previewLayout->setSpacing(2);
  for (int row = 0; row < 4; ++row) {
    for (int col = 0; col < 4; ++col) {
      const int index = row * 4 + col;
      nextCells_[index] = new QLabel(nextPreview_);
      nextCells_[index]->setFixedSize(22, 22);
      nextCells_[index]->setStyleSheet(
          "QLabel { background: transparent; border: 1px solid #e0e6e3; }");
      previewLayout->addWidget(nextCells_[index], row, col);
    }
  }

  const QString statStyle =
      "QLabel { color: #263b36; background-color: #ffffff; "
      "border: 1px solid #d5dfdc; border-radius: 6px; "
      "padding: 10px; }";
  highScoreLabel_->setAlignment(Qt::AlignCenter);
  highScoreLabel_->setMinimumHeight(72);
  highScoreLabel_->setStyleSheet(statStyle);
  levelLabel_->setStyleSheet(statStyle);
  speedLabel_->setStyleSheet(statStyle);

  QFont statFont = levelLabel_->font();
  statFont.setPointSize(14);
  levelLabel_->setFont(statFont);
  speedLabel_->setFont(statFont);
  highScoreLabel_->setFont(statFont);

  layout->addWidget(titleLabel_);
  layout->addWidget(scoreLabel_);
  layout->addWidget(highScoreLabel_);
  layout->addWidget(levelLabel_);
  layout->addWidget(speedLabel_);
  layout->addWidget(nextTitleLabel_);
  layout->addWidget(nextPreview_, 0, Qt::AlignHCenter);
  layout->addStretch();
}

void SideField::setGameInfo(const GameInfo_t& info) {
  const bool isTetris = info.next != nullptr;
  titleLabel_->setText(isTetris ? "TETRIS" : "SNAKE");
  scoreLabel_->setText(QString("SCORE\n%1").arg(info.score));
  highScoreLabel_->setText(QString("BEST\n%1").arg(info.high_score));
  levelLabel_->setText(QString("LEVEL     %1").arg(info.level));
  speedLabel_->setText(QString("SPEED     %1 ms").arg(info.speed));

  if (isTetris) {
    for (int row = 0; row < 4; ++row) {
      for (int col = 0; col < 4; ++col) {
        const int index = row * 4 + col;
        nextCells_[index]->setStyleSheet(
            info.next[row][col] ? "QLabel { background-color: #4b83bd; border: "
                                  "1px solid #315f8d; }"
                                : "QLabel { background: transparent; border: "
                                  "1px solid #e0e6e3; }");
      }
    }
    nextTitleLabel_->show();
    nextPreview_->show();
  } else {
    nextTitleLabel_->hide();
    nextPreview_->hide();
  }
}
