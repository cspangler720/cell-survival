// Copyright (c) 2026 Carter Spangler
// Licensed under the MIT License. See LICENSE.txt in the project root for full license information.

#pragma once

#include "raylib.h"

#include <cstdint>
#include <vector>


enum class CellState {
    DEAD,
    ALIVE,
    WALL
};

struct Cell {
    CellState state = CellState::DEAD;
    int age = 0;
};

struct Index {
    int x = 0;
    int y = 0;
};

struct GridData {
    int rows = 0;
    int cols = 0;
    int cellSize = 0;

    int seedProbability = 0;
    int noiseProbability = 0;

    // cells with special behaviors
    int startX = 0;
    int startY = 0;
    int targetX = 0;
    int targetY = 0;

    std::vector<Index> noiseExempt;
    std::vector<Index> alwaysClear;
    std::vector<Index> wall;

    // initial grid; make once and avoid touching
    std::vector<Cell> startingGrid;

    // grid datas which get initialized, mutated, and swapped
    std::vector<Cell> currentGen;
    std::vector<Cell> nextGen;
};

struct HeroData {
    int x = 0;
    int y = 0;
    bool isAlive = true;

    Texture2D texture;
};
