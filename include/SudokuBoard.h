#ifndef SUDOKUBOARD_H
#define SUDOKUBOARD_H

class SudokuBoard
{
private:
    int board[9][9];
    int initialBoard[9][9];
    bool fixed[9][9];

public:
    SudokuBoard();

    void loadPuzzle(const int puzzle[9][9]);

    int getValue(int row, int col) const;

    bool isFixed(int row, int col) const;

    bool isValid(int row, int col, int num) const;

    bool setValue(int row, int col, int value);

    void reset();

    bool isComplete() const;

    bool isSolved(const SudokuBoard& solution) const;
};

#endif
