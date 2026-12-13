#include "SudokuWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QFont>
#include <QRectF>

SudokuWidget::SudokuWidget(QWidget* parent)
    : QWidget(parent)
{
    board = nullptr;

    selectedRow = -1;
    selectedCol = -1;

    setMinimumSize(450, 450);

    setFocusPolicy(Qt::StrongFocus);

    setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );
}

void SudokuWidget::setBoard(SudokuBoard* newBoard)
{
    board = newBoard;
    update();
}

void SudokuWidget::setOnBoardChanged(
    std::function<void()> callback)
{
    onBoardChanged = callback;
}

void SudokuWidget::refresh()
{
    update();
}

void SudokuWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor("#FFFFFF"));

    if (board == nullptr)
        return;

    // Calculate board size
    int size = qMin(width(), height());

    int cellSize = size / 9;

    int boardSize = cellSize * 9;

    int startX = (width() - boardSize) / 2;
    int startY = (height() - boardSize) / 2;

    // Draw selected cell
    if (selectedRow >= 0 && selectedCol >= 0)
    {
        painter.fillRect(
            startX + selectedCol * cellSize,
            startY + selectedRow * cellSize,
            cellSize,
            cellSize,
            QColor("#DCEBFA")
        );
    }

    // Draw numbers
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            int value = board->getValue(r, c);

            if (value == 0)
                continue;

            QRectF cellRect(
                startX + c * cellSize,
                startY + r * cellSize,
                cellSize,
                cellSize
            );

            QFont font;

            font.setPixelSize(cellSize * 0.48);

            font.setBold(board->isFixed(r, c));

            painter.setFont(font);

            if (board->isFixed(r, c))
                painter.setPen(QColor("#263445"));
            else
                painter.setPen(QColor("#2563EB"));

            painter.drawText(
                cellRect,
                Qt::AlignCenter,
                QString::number(value)
            );
        }
    }

    // Draw grid lines
    for (int i = 0; i <= 9; i++)
    {
        int linePosition = i * cellSize;

        QPen pen;

        if (i % 3 == 0)
        {
            pen.setColor(QColor("#263445"));
            pen.setWidth(3);
        }
        else
        {
            pen.setColor(QColor("#CBD5E1"));
            pen.setWidth(1);
        }

        painter.setPen(pen);

        // Horizontal lines
        painter.drawLine(
            startX,
            startY + linePosition,
            startX + boardSize,
            startY + linePosition
        );

        // Vertical lines
        painter.drawLine(
            startX + linePosition,
            startY,
            startX + linePosition,
            startY + boardSize
        );
    }

    // Draw outer border
    painter.setPen(QPen(QColor("#263445"), 3));

    painter.drawRect(
        startX,
        startY,
        boardSize,
        boardSize
    );
}

void SudokuWidget::mousePressEvent(QMouseEvent* event)
{
    int size = qMin(width(), height());

    int cellSize = size / 9;

    int boardSize = cellSize * 9;

    int startX = (width() - boardSize) / 2;
    int startY = (height() - boardSize) / 2;

    int x = static_cast<int>(event->position().x()) - startX;
    int y = static_cast<int>(event->position().y()) - startY;

    if (x < 0 || y < 0 ||
        x >= boardSize || y >= boardSize)
        return;

    selectedCol = x / cellSize;
    selectedRow = y / cellSize;

    setFocus();

    update();
}

void SudokuWidget::keyPressEvent(QKeyEvent* event)
{
    if (board == nullptr ||
        selectedRow < 0 ||
        selectedCol < 0)
    {
        return;
    }

    int number = -1;

    if (event->key() >= Qt::Key_1 &&
        event->key() <= Qt::Key_9)
    {
        number = event->key() - Qt::Key_0;
    }
    else if (event->key() >= Qt::Key_0 &&
             event->key() <= Qt::Key_9)
    {
        number = 0;
    }
    else if (event->key() >= Qt::Key_1 &&
             event->key() <= Qt::Key_9)
    {
        number = event->key() - Qt::Key_0;
    }
    else if (event->key() == Qt::Key_Backspace ||
             event->key() == Qt::Key_Delete)
    {
        number = 0;
    }
    else
    {
        QWidget::keyPressEvent(event);
        return;
    }

    if (board->setValue(
        selectedRow,
        selectedCol,
        number))
    {
        update();

        if (onBoardChanged)
            onBoardChanged();
    }
}
