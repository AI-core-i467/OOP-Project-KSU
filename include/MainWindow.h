#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "GameController.h"

class SudokuWidget;
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow
{
private:
    GameController controller;

    SudokuWidget* sudokuWidget;

    QLabel* statusLabel;

    QPushButton* newGameButton;
    QPushButton* resetButton;

    bool victoryShown;

    void updateGame();

    void checkVictory();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};

#endif
