// Copyright (c) 2026 Carter Spangler
// Licensed under the MIT License. See LICENSE.txt in the project root for full license information.

#include "AssetLoader.h"

#include <fstream>
#include <sstream>


GridData LoadGridData(const std::string& filepath) {
    GridData grid; // this grid data will be output at the end of the function

    std::ifstream file(filepath);

    if (!file.is_open()) {
        LogError("Failed to open level: " + filepath);
        return grid;
    }


    std::string line;

    // primary parsing
    while (std::getline(file, line)) {
        // https://www.geeksforgeeks.org/cpp/processing-strings-using-stdistringstream/
        // iss will sequentially return the substrings of the line string split
        // on the spaces.
        std::istringstream iss(line);
        std::string tag;
        iss >> tag;

        // allow for single line comments iff the comment is a full line
        // if (line[0] = '#') { continue; }

        if (tag == "START") { iss >> grid.startX; iss >> grid.startY; }
        else if (tag == "TARGET") { iss >> grid.targetX; iss >> grid.targetY; }
        else if (tag == "CELL_SIZE") { iss >> grid.cellSize; }
        else if (tag == "SEED_PROB") { iss >> grid.seedProbability; }
        else if (tag == "NOISE_PROB") { iss >> grid.noiseProbability; }

        // everything after the GRID tag
        else if (tag == "GRID") {
            // parse grid dimensions after tag
            iss >> grid.cols;
            iss >> grid.rows;

            if (iss.fail() || grid.cols <= 0 || grid.rows <= 0) {
                LogError("Invalid grid dimensions in: " + filepath);
                return GridData{};
            }

            // resize the vectors up front as opposed to during the game loop
            int totalCells = grid.cols * grid.rows;
            grid.startingGrid.resize(totalCells);
            grid.currentGen.resize(totalCells);
            grid.nextGen.resize(totalCells);

            // parse every cell
            for (int i = 0; i < totalCells; i++) {
                int tileValue;
                Cell cell;
                file >> tileValue;

                // file.fail() has a flag go to true when file >> tileValue
                // cannot be completed such as an out of bounds error or an
                // char or string in place of the tile value
                if (file.fail()) {
                    LogError("Value error on index: " + i);
                    tileValue = 0; // zero represents an empty cell
                    file.clear(); // chatgpt said this was needed to clear the error flags
                }

                if (tileValue == 0) { cell.state = CellState::DEAD; }
                if (tileValue == 1) { cell.state = CellState::ALIVE; }

                grid.startingGrid[i] = cell;
            }
        } // end grid parsing
    } // end while loop

    // post rules such as assigning the always clear and noise exempt cells
    grid.alwaysClear = { {grid.startX, grid.startY}, {grid.targetX, grid.targetY } };
    // this may contain coordinates such as those currently
    // occupied by the hero
    grid.noiseExempt.resize(2);

    return grid;
}


// placeholder function; does nothing atm
void LogError(std::string errStr) {
    std::string out = "";
}
