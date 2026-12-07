#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QGridLayout>
#include <QTimer>
#include <QKeyEvent>
#include "game_field.h"


class MainWindow: public QMainWindow
{
    Q_OBJECT

    private:
        SideField *m_sideField_;
        GameField *m_gameField_;

        QGridLayout *m_gridLayout;
        QWidget *m_centralWidget;

        QTimer *m_timer_;

    public:
        MainWindow(QWidget *parent = nullptr);

    protected:
        void keyPressEvent(QKeyEvent *e) override;

    private slots:
        void TimerSlot();


};


UserAction_t get_action(QKeyEvent *e);


#endif