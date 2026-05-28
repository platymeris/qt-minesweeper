#include "minesweepergame.h"
#include <QRandomGenerator>

MinesweeperGame::MinesweeperGame(QWidget *parent)
    : QWidget(parent), layout(new QGridLayout(this)), isGameOver(false)
{
    setupGrid();
    resetGame();
}

void MinesweeperGame::resetGame()
{
    isGameOver = false;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            buttons[row][col]->setText("");
            buttons[row][col]->setEnabled(true);
            grid[row][col] = 0;
        }
    }
    placeMines();
    calculateAdjacentMines();
}

void MinesweeperGame::setupGrid()
{
    buttons.resize(rows);
    grid.resize(rows);
    for (int row = 0; row < rows; ++row) {
        buttons[row].resize(cols);
        grid[row].resize(cols);
        for (int col = 0; col < cols; ++col) {
            buttons[row][col] = new QPushButton(this);
            buttons[row][col]->setFixedSize(30, 30);
            layout->addWidget(buttons[row][col], row, col);
            connect(buttons[row][col], &QPushButton::clicked, [this, row, col]() {
                handleButtonClick(row, col);
            });
        }
    }
    setLayout(layout);
}

void MinesweeperGame::placeMines()
{
    int placedMines = 0;
    while (placedMines < minesCount) {
        int row = QRandomGenerator::global()->bounded(rows);
        int col = QRandomGenerator::global()->bounded(cols);
        if (grid[row][col] == 0) {
            grid[row][col] = -1;
            ++placedMines;
        }
    }
}

void MinesweeperGame::calculateAdjacentMines()
{
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (grid[row][col] != -1) {
                grid[row][col] = countAdjacentMines(row, col);
            }
        }
    }
}

int MinesweeperGame::countAdjacentMines(int row, int col)
{
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int newRow = row + i;
            int newCol = col + j;
            if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols && grid[newRow][newCol] == -1) {
                ++count;
            }
        }
    }
    return count;
}

void MinesweeperGame::handleButtonClick(int row, int col)
{
    if (isGameOver) return;

    if (grid[row][col] == -1) {
        revealAllMines();
        QMessageBox::information(this, "Game Over", "You clicked on a mine! Game Over.");
        isGameOver = true;
    } else {
        revealCell(row, col);
    }
}

void MinesweeperGame::revealCell(int row, int col)
{
    if (!buttons[row][col]->isEnabled()) return;

    buttons[row][col]->setEnabled(false);
    int adjacentMines = grid[row][col];
    if (adjacentMines > 0) {
        buttons[row][col]->setText(QString::number(adjacentMines));
    } else {
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                int newRow = row + i;
                int newCol = col + j;
                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                    revealCell(newRow, newCol);
                }
            }
        }
    }
}

void MinesweeperGame::revealAllMines()
{
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (grid[row][col] == -1) {
                buttons[row][col]->setText("M");
                buttons[row][col]->setEnabled(false);
            }
        }
    }
}

