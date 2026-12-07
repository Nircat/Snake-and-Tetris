#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QGridLayout>
#include <QKeyEvent>
#include <QMainWindow>
#include <QTimer>

#include "game_field.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

 private:
  SideField* m_sideField_;
  GameField* m_gameField_;

  QGridLayout* m_gridLayout;
  QWidget* m_centralWidget;

  QTimer* m_timer_;
  bool m_actionHeld_ = false;
  bool m_isTetris_ = false;

 public:
  MainWindow(QWidget* parent = nullptr);

 protected:
  void keyPressEvent(QKeyEvent* e) override;
  void keyReleaseEvent(QKeyEvent* e) override;

 private slots:
  void TimerSlot();
};

bool get_action(QKeyEvent* event, UserAction_t* action);

#endif