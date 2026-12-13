#include "SudokuGenerator.h"
#include <algorithm>
#include <array>
#include <random>
#include <vector>

SudokuGenerator::SudokuGenerator()
{
}

void SudokuGenerator::generate(
    SudokuBoard& puzzle,
    SudokuBoard& solution)
{
    std::mt19937 rng(std::random_device{}());

    int solved[9][9];

    // Shuffle numbers
    std::vector<int> digits = {1,2,3,4,5,6,7,8,9};

    std::shuffle(digits.begin(), digits.end(), rng);

    // Shuffle row groups
    std::vector<int> bands = {0, 1, 2};
    std::shuffle(bands.begin(), bands.end(), rng);

    std::vector<int> rows;

    for (int band : bands)
    {
        std::vector<int> group = {
            band * 3,
            band * 3 + 1,
            band * 3 + 2
        };

        std::shuffle(group.begin(), group.end(), rng);

        for (int row : group)
            rows.push_back(row);
    }

    // Shuffle column groups
    std::vector<int> stacks = {0, 1, 2};
    std::shuffle(stacks.begin(), stacks.end(), rng);

    std::vector<int> cols;

    for (int stack : stacks)
    {
        std::vector<int> group = {
            stack * 3,
            stack * 3 + 1,
            stack * 3 + 2
        };

        std::shuffle(group.begin(), group.end(), rng);

        for (int col : group)
            cols.push_back(col);
    }

    // Generate a valid solved board
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            int baseRow = rows[r];
            int baseCol = cols[c];

            int pattern = (baseRow * 3 + baseRow / 3 + baseCol) % 9;

            solved[r][c] = digits[pattern];
        }
    }

    // Save complete solution
    solution.loadPuzzle(solved);

    // Copy solution to puzzle
    int puzzleData[9][9];

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            puzzleData[r][c] = solved[r][c];
        }
    }

    // Remove 40 cells
    std::vector<int> positions;

    for (int i = 0; i < 81; i++)
        positions.push_back(i);

    std::shuffle(positions.begin(), positions.end(), rng);

    for (int i = 0; i < 40; i++)
    {
        int position = positions[i];

        int row = position / 9;
        int col = position % 9;

        puzzleData[row][col] = 0;
    }

    puzzle.loadPuzzle(puzzleData);
}
