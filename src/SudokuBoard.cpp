#include "SudokuBoard.h"

SudokuBoard::SudokuBoard()
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            board[r][c] = 0;
            initialBoard[r][c] = 0;
            fixed[r][c] = false;
        }
    }
}

void SudokuBoard::loadPuzzle(const int puzzle[9][9])
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            board[r][c] = puzzle[r][c];
            initialBoard[r][c] = puzzle[r][c];

            fixed[r][c] = (puzzle[r][c] != 0);
        }
    }
}

int SudokuBoard::getValue(int row, int col) const
{
    if (row < 0 || row >= 9 || col < 0 || col >= 9)
        return 0;

    return board[row][col];
}

bool SudokuBoard::isFixed(int row, int col) const
{
    if (row < 0 || row >= 9 || col < 0 || col >= 9)
        return false;

    return fixed[row][col];
}

bool SudokuBoard::isValid(int row, int col, int num) const
{
    if (row < 0 || row >= 9 ||
        col < 0 || col >= 9 ||
        num < 1 || num > 9)
        return false;

    // Check row
    for (int c = 0; c < 9; c++)
    {
        if (c != col && board[row][c] == num)
            return false;
    }

    // Check column
    for (int r = 0; r < 9; r++)
    {
        if (r != row && board[r][col] == num)
            return false;
    }

    // Check 3x3 box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    for (int r = startRow; r < startRow + 3; r++)
    {
        for (int c = startCol; c < startCol + 3; c++)
        {
            if ((r != row || c != col) &&
                board[r][c] == num)
                return false;
        }
    }

    return true;
}

bool SudokuBoard::setValue(int row, int col, int value)
{
    if (row < 0 || row >= 9 ||
        col < 0 || col >= 9)
        return false;

    if (fixed[row][col])
        return false;

    if (value == 0)
    {
        board[row][col] = 0;
        return true;
    }

    if (!isValid(row, col, value))
        return false;

    board[row][col] = value;

    return true;
}

void SudokuBoard::reset()
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            board[r][c] = initialBoard[r][c];
        }
    }
}

bool SudokuBoard::isComplete() const
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0)
                return false;
        }
    }

    return true;
}

bool SudokuBoard::isSolved(const SudokuBoard& solution) const
{
    if (!isComplete())
        return false;

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] != solution.getValue(r, c))
                return false;
        }
    }

    return true;
}
