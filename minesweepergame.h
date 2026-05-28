#ifndef MINESWEEPERGAME_H
#define MINESWEEPERGAME_H

#include <QWidget>
#include <QVector>
#include <QPushButton>
#include <QGridLayout>
#include <QMessageBox>

class MinesweeperGame : public QWidget
{
    Q_OBJECT

public:
    explicit MinesweeperGame(QWidget *parent = nullptr);
    void resetGame();

private slots:
    void handleButtonClick(int row, int col);

private:
    void setupGrid();
    void placeMines();
    void calculateAdjacentMines();
    int countAdjacentMines(int row, int col);
    void revealCell(int row, int col);
    void revealAllMines();
    bool isGameOver;

    QVector<QVector<QPushButton*>> buttons;
    QVector<QVector<int>> grid;
    QGridLayout *layout;

    const int rows = 10;
    const int cols = 10;
    const int minesCount = 10;
};

#endif // MINESWEEPERGAME_H
