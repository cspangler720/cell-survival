// Copyright (c) 2026 Carter Spangler
// Licensed under the MIT License. See LICENSE.txt in the project root for full license information.

#include "GridSystem.h"

#include <algorithm>

#include "raylib.h"

// Notes:
// per https://www.geeksforgeeks.org/cpp/const-reference-vs-normal-parameter-passing-in-cpp/
// use the const keyword for the pass by reference stuff where we want to not mutate the
// struct which we pass in.

// I use the Raylib random int generator instead of the standard lib's because
// for consistency


// encodes x-y position into an index in the one-dimensional grid vector
static int GetIndex(const GridData& grid, int x, int y) {
    return y * grid.cols + x;
}
// for a 4 x 3 grid:
// x/y | 1 | 2 | 3 | 4 |
// ----------------------
// 1   | c0  c1  c2  c3
// ----------------------
// 2   | c4  c5  c6  c7
// ----------------------
// 3   | c8  c9  c10 c11


// convert to bool for integration; eventually I will probably remove this and
// directly check the value against the enum.
// at this point though it appears to be embedded so deeply its easier to read
// to have this here.
static bool IsAlive(const Cell& cell) {
    return cell.state == CellState::ALIVE;
}

static bool ContainsCell(const std::vector<Index>& cells, int x, int y) {
    for (const Index& cell : cells) {
        if (cell.x == x && cell.y == y) {
            return true;
        }
    }
    return false;
}

static int CountNeighbors(const GridData& grid, int x, int y) {
    int neighbors = 0;

    // neighbor counting rules
    for (int offsetY = -1; offsetY <= 1; offsetY++) {
        for (int offsetX = -1; offsetX <= 1; offsetX++) {
            if (offsetX == 0 && offsetY == 0) {
                continue;
            }

            // toroidal edges for cells but not for player
            int neighborX = (x + offsetX + grid.cols) % grid.cols;
            int neighborY = (y + offsetY + grid.rows) % grid.rows;

            if (IsAlive(grid.currentGen[GetIndex(grid, neighborX, neighborY)])) {
                neighbors++;
            }
        } // end of columns loop
    } // end of rows loop

    return neighbors;
}

void InitializeGrid(GridData& grid, int width, int height, int cellSize, int seedProbability, int noiseProbability) {
    grid.rows = height / cellSize;
    grid.cols = width / cellSize;
    grid.cellSize = cellSize;
    grid.seedProbability = seedProbability;
    grid.noiseProbability = noiseProbability;

    // assign the size now so we don't have to change this during play
    int totalCells = grid.rows * grid.cols;
    grid.currentGen.assign(totalCells, Cell{});
    grid.nextGen.assign(totalCells, Cell{});
}

void SeedGrid(GridData& grid) {
    // introducing this line causes the entire program to crash after the but on
    grid.currentGen = grid.startingGrid;

    for (int y = 0; y < grid.rows; y++) {
        for (int x = 0; x < grid.cols; x++) {
            if (GetRandomValue(0, 99) < grid.seedProbability) {
                grid.currentGen[GetIndex(grid, x, y)].state = CellState::ALIVE;
            }
        } // end of columns loop
    } // end of rows loop
}

void ResetGrid(GridData& grid) {
    // nothing else is required other than seeding the grid because the grid
    // will overwrite any old data; if the grid is later only updating changed
    // cells then we need to add a clear grid in this function
    SeedGrid(grid);
}

void UpdateGrid(GridData& grid) {
    // Conway's Game of Life rules
    for (int y = 0; y < grid.rows; y++) {
        for (int x = 0; x < grid.cols; x++) {
            int index = GetIndex(grid, x, y);
            const Cell& current = grid.currentGen[index];
            Cell& next = grid.nextGen[GetIndex(grid, x, y)];
            int neighbors = CountNeighbors(grid, x, y);

            // next grid state
            bool wasAlive = IsAlive(current);
            bool willLive;
            if (wasAlive) {
                willLive = (neighbors == 2 || neighbors == 3);
            }
            else {
                willLive = (neighbors == 3);
            }

            next.state = CellState::DEAD;
            if (willLive) {
                next.state = CellState::ALIVE;
            }

            // cell aging for display
            if (wasAlive && willLive) {
                next.age = current.age + 1;
            }
            else {
                next.age = 0;
            }
        }
    }

    // the random noise makes the game 'feel' better; it only spawns fog in
    // cells that are dead after the rules, and skips exempt cells namely the hero
    for (int y = 0; y < grid.rows; y++) {
        for (int x = 0; x < grid.cols; x++) {
            if (ContainsCell(grid.noiseExempt, x, y)) {
                continue;
            }

            Cell& next = grid.nextGen[GetIndex(grid, x, y)];
            if (!IsAlive(next) && GetRandomValue(0, 99) < grid.noiseProbability) {
                next.state = CellState::ALIVE;
                next.age = 0;
            }
        } // end of columns loop
    } // end of rows loop

    // swap references to the vector instead of the copying
    std::swap(grid.currentGen, grid.nextGen);

    ClearProtectedCells(grid);
}

CellState GetCellState(const GridData& grid, int x, int y) {
    Cell cell = grid.currentGen[GetIndex(grid, x, y)];
    return cell.state;
}


void ClearCell(GridData& grid, int x, int y) {
    grid.currentGen[GetIndex(grid, x, y)] = Cell{};
    grid.nextGen[GetIndex(grid, x, y)] = Cell{};
}

void ClearProtectedCells(GridData& grid) {
    // for-each loop https://www.w3schools.com/cpp/cpp_for_loop_foreach.asp
    for (const Index& cell : grid.alwaysClear) {
        ClearCell(grid, cell.x, cell.y);
    }
}

void DrawGrid(const GridData& grid) {
    // draw Conway's Game of Life cells
    for (int y = 0; y < grid.rows; y++) {
        for (int x = 0; x < grid.cols; x++) {
            const Cell& cell = grid.currentGen[GetIndex(grid, x, y)];
            if (IsAlive(cell)) {
                // build log showed warning that this was being casted to unsigned char
                // from an int so now that is reflected in the code
                unsigned char shade = 155 - std::min(8 * cell.age, 155);
                DrawRectangle(x * grid.cellSize, y * grid.cellSize, grid.cellSize, grid.cellSize, Color{0, shade, 0, 255});
            }
        } // end of columns loop
    } // end of rows loop

    // draw grid lines
    // note that there is not +1 error here cause we actually do want to draw
    // on an extra index
    for (int x = 0; x <= grid.cols; x++) {
        DrawLine(x * grid.cellSize, 0, x * grid.cellSize, grid.rows * grid.cellSize, GRAY);
    }
    for (int y = 0; y <= grid.rows; y++) {
        DrawLine(0, y * grid.cellSize, grid.cols * grid.cellSize, y * grid.cellSize, GRAY);
    }
}
