#include "main_window.h"
#include "game_api.h"
#include "game_types.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent)
{
    this->setFixedSize(720, 1040);
    
    // поля
    m_gameField_ = new GameField();
    m_sideField_ = new SideField();

    // grid
    m_gridLayout = new QGridLayout();
    m_centralWidget = new QWidget();
    m_gridLayout->addWidget(m_gameField_,0,0);
    m_gridLayout->addWidget(m_sideField_,0,1);
    m_centralWidget->setLayout(m_gridLayout);
    setCentralWidget(m_centralWidget);

    // таймер
    m_timer_ = new QTimer();
    connect(m_timer_, &QTimer::timeout, this, &MainWindow::TimerSlot);
    m_timer_->start(s21::kInitialIntervalMs);

    // клавиши
    setFocusPolicy(Qt::StrongFocus);
    setFocus();


}

void MainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Space) {
        userInput(Action, true);

        const GameInfo_t info = updateCurrentState();
        m_gameField_->setGameInfo(info);
        m_sideField_->setGameInfo(info);

        e->accept();
        return;
    }

    userInput(get_action(e), false);
    e->accept();
}

void MainWindow::TimerSlot() {
    OnTimer();

    const GameInfo_t info = updateCurrentState();
    m_gameField_->setGameInfo(info);
    m_sideField_->setGameInfo(info);

    m_timer_->setInterval(info.speed);
}

UserAction_t get_action(QKeyEvent *e) {
  switch (e->key()) {
    case Qt::Key_Left:  return Left;
    case Qt::Key_Right: return Right;
    case Qt::Key_Down:  return Down;
    case Qt::Key_Up:    return Up;
    case Qt::Key_Space:       return Action;
    case Qt::Key_S:       return Start;
    case Qt::Key_P:       return Pause;
    case Qt::Key_Q:       return Terminate;
    default:        return Action;
  }
}
