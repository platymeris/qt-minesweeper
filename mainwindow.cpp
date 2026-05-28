#include "mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), game(new MinesweeperGame(this))
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    newGameButton = new QPushButton("New Game", this);
    layout->addWidget(newGameButton);
    layout->addWidget(game);

    connect(newGameButton, &QPushButton::clicked, this, &MainWindow::onNewGameButtonClicked);

    setCentralWidget(centralWidget);
    setWindowTitle("Minesweeper");
}

MainWindow::~MainWindow() { }

void MainWindow::onNewGameButtonClicked()
{
    game->resetGame();
}
