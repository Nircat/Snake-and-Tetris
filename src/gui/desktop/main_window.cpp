#include "main_window.h"

#include <algorithm>

#include "game_api.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  this->setFixedSize(720, 1040);

  // поля
  m_gameField_ = new GameField();
  m_sideField_ = new SideField();

  // grid
  m_gridLayout = new QGridLayout();
  m_centralWidget = new QWidget();
  m_gridLayout->addWidget(m_gameField_, 0, 0);
  m_gridLayout->addWidget(m_sideField_, 0, 1);
  m_centralWidget->setLayout(m_gridLayout);
  setCentralWidget(m_centralWidget);

  m_timer_ = new QTimer(this);
  connect(m_timer_, &QTimer::timeout, this, &MainWindow::TimerSlot);

  setFocusPolicy(Qt::StrongFocus);
  setFocus();
  const GameInfo_t info = updateCurrentState();
  m_isTetris_ = info.next != nullptr;
  m_gameField_->setGameInfo(info);
  m_sideField_->setGameInfo(info);
  m_timer_->start(info.speed > 0 ? info.speed : 1000);
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
  if (event->key() == Qt::Key_Q) {
    close();
    return;
  }

  if (event->key() == Qt::Key_Space) {
    if (event->isAutoRepeat()) {
      event->accept();
      return;
    }

    const GameInfo_t currentInfo = updateCurrentState();
    m_isTetris_ = currentInfo.next != nullptr;
    if (m_isTetris_) {
      userInput(Action, false);
    } else if (!m_actionHeld_) {
      m_actionHeld_ = true;
      userInput(Action, true);
    }

    const GameInfo_t info = updateCurrentState();
    m_gameField_->setGameInfo(info);
    m_sideField_->setGameInfo(info);
    m_timer_->setInterval(m_actionHeld_ && !m_isTetris_
                              ? std::max(50, info.speed / 4)
                              : (info.speed > 0 ? info.speed : 1000));
    event->accept();
    return;
  }

  UserAction_t action;
  if (!get_action(event, &action)) {
    QMainWindow::keyPressEvent(event);
    return;
  }

  userInput(action, false);
  const GameInfo_t info = updateCurrentState();
  m_gameField_->setGameInfo(info);
  m_sideField_->setGameInfo(info);
  event->accept();
}

void MainWindow::TimerSlot() {
  OnTimer();

  const GameInfo_t info = updateCurrentState();
  m_gameField_->setGameInfo(info);
  m_sideField_->setGameInfo(info);

  m_isTetris_ = info.next != nullptr;
  m_timer_->setInterval(m_actionHeld_ && !m_isTetris_
                            ? std::max(50, info.speed / 4)
                            : (info.speed > 0 ? info.speed : 1000));
}

void MainWindow::keyReleaseEvent(QKeyEvent* event) {
  if (event->key() == Qt::Key_Space && !event->isAutoRepeat()) {
    m_actionHeld_ = false;
    const GameInfo_t info = updateCurrentState();
    m_timer_->setInterval(info.speed > 0 ? info.speed : 1000);
    event->accept();
    return;
  }
  QMainWindow::keyReleaseEvent(event);
}

bool get_action(QKeyEvent* event, UserAction_t* action) {
  switch (event->key()) {
    case Qt::Key_Left:
      *action = Left;
      return true;
    case Qt::Key_Right:
      *action = Right;
      return true;
    case Qt::Key_Down:
      *action = Down;
      return true;
    case Qt::Key_Up:
      *action = Up;
      return true;
    case Qt::Key_Space:
      *action = Action;
      return true;
    case Qt::Key_S:
      *action = Start;
      return true;
    case Qt::Key_P:
      *action = Pause;
      return true;
    default:
      return false;
  }
}
