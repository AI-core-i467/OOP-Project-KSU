#include "GameController.h"

GameController::GameController()
{
    newGame();
}

void GameController::newGame()
{
    generator.generate(board, solution);
}

void GameController::resetGame()
{
    board.reset();
}

bool GameController::enterNumber(
    int row,
    int col,
    int number)
{
    return board.setValue(row, col, number);
}

SudokuBoard& GameController::getBoard()
{
    return board;
}

bool GameController::checkWin() const
{
    return board.isSolved(solution);
}

