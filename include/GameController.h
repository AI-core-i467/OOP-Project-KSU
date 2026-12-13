#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "SudokuBoard.h"
#include "SudokuGenerator.h"

class GameController
{
private:
    SudokuBoard board;
    SudokuBoard solution;
    SudokuGenerator generator;

public:
    GameController();

    void newGame();
    void resetGame();

    bool enterNumber(int row, int col, int number);

    SudokuBoard& getBoard();
    const SudokuBoard& getBoard() const;

    bool checkWin() const;
};

#endif
