#include "MainWindow.h"
#include "SudokuWidget.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    victoryShown = false;

    setWindowTitle("Sudoku Game");

    setMinimumSize(600, 700);

    resize(750, 800);

    // Main central widget
    QWidget* centralWidget = new QWidget(this);

    setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout =
        new QVBoxLayout(centralWidget);

    mainLayout->setContentsMargins(25, 20, 25, 20);

    mainLayout->setSpacing(15);

    // Title
    QLabel* title = new QLabel("SUDOKU");

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #263445;"
        "letter-spacing: 4px;"
    );

    mainLayout->addWidget(title);

    // Description
    QLabel* description =
        new QLabel("Challenge Your Mind");

    description->setAlignment(Qt::AlignCenter);

    description->setStyleSheet(
        "font-size: 14px;"
        "color: #64748B;"
    );

    mainLayout->addWidget(description);

    // Sudoku board
    sudokuWidget = new SudokuWidget(this);

sudokuWidget->setBoard(&controller.getBoard());

    mainLayout->addWidget(
        sudokuWidget,
        1
    );

    // Buttons layout
    QHBoxLayout* buttonsLayout = new QHBoxLayout();

    newGameButton = new QPushButton("New Game");

    resetButton = new QPushButton("Reset");

    newGameButton->setMinimumHeight(45);

    resetButton->setMinimumHeight(45);

    newGameButton->setStyleSheet(
        "QPushButton {"
        "background-color: #2563EB;"
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "background-color: #1D4ED8;"
        "}"
    );

    resetButton->setStyleSheet(
        "QPushButton {"
        "background-color: #64748B;"
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "background-color: #475569;"
        "}"
    );

    buttonsLayout->addWidget(newGameButton);

    buttonsLayout->addWidget(resetButton);

    mainLayout->addLayout(buttonsLayout);

    // Status label
    statusLabel = new QLabel(
        "Select a cell and enter a number from 1 to 9"
    );

    statusLabel->setAlignment(Qt::AlignCenter);

    statusLabel->setStyleSheet(
        "font-size: 13px;"
        "color: #64748B;"
        "padding: 8px;"
    );

    mainLayout->addWidget(statusLabel);

    // Main window background
    centralWidget->setStyleSheet(
        "background-color: #F8FAFC;"
    );

    // Connect New Game button
    connect(
        newGameButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            controller.newGame();

            victoryShown = false;

            updateGame();

            statusLabel->setText("New game started!");

            sudokuWidget->setFocus();
        }
    );

    // Connect Reset button
    connect(
        resetButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            controller.resetGame();

            victoryShown = false;

            updateGame();

            statusLabel->setText("Game has been reset!");

            sudokuWidget->setFocus();
        }
    );

    // Detect changes in the board
    sudokuWidget->setOnBoardChanged(
        [this]()
        {
            checkVictory();
        }
    );
}

void MainWindow::updateGame()
{
    sudokuWidget->refresh();
}

void MainWindow::checkVictory()
{
    if (controller.checkWin())
    {
        if (!victoryShown)
        {
            victoryShown = true;

            statusLabel->setText(
                "Congratulations! You Won!"
            );

            statusLabel->setStyleSheet(
                "font-size: 17px;"
                "font-weight: bold;"
                "color: #16A34A;"
                "padding: 8px;"
            );

            QMessageBox::information(
                this,
                "Congratulations!",
                "Congratulations! You Won!"
            );
        }
    }
    else
    {
        statusLabel->setText(
            "Keep going! You can do it."
        );

        statusLabel->setStyleSheet(
            "font-size: 13px;"
            "color: #64748B;"
            "padding: 8px;"
        );
    }
}
