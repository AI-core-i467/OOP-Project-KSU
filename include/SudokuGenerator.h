#ifndef SUDOKUGENERATOR_H
#define SUDOKUGENERATOR_H

#include "SudokuBoard.h"

class SudokuGenerator
{
public:
    SudokuGenerator();

    void generate(
        SudokuBoard& puzzle,
        SudokuBoard& solution
    );
};

#endif
