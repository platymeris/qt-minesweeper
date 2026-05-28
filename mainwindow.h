#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "minesweepergame.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNewGameButtonClicked();

private:
    QPushButton *newGameButton;
    MinesweeperGame *game;
};

#endif // MAINWINDOW_H
