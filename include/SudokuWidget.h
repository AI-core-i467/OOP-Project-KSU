#ifndef SUDOKUWIDGET_H
#define SUDOKUWIDGET_H

#include <QWidget>
#include <functional>

#include "SudokuBoard.h"

class SudokuWidget : public QWidget
{
private:
    SudokuBoard* board;

    int selectedRow;
    int selectedCol;

    std::function<void()> onBoardChanged;

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent* event) override;

    void keyPressEvent(QKeyEvent* event) override;

public:
    explicit SudokuWidget(QWidget* parent = nullptr);

    void setBoard(SudokuBoard* newBoard);

    void setOnBoardChanged(std::function<void()> callback);

    void refresh();
};

#endif
