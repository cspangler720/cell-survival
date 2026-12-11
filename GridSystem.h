// Copyright (c) 2026 Carter Spangler
// Licensed under the MIT License. See LICENSE.txt in the project root for full license information.

#pragma once

#include "GameData.h"

void InitializeGrid(GridData& grid, int width, int height, int cellSize, int seedProbability, int noiseProbability);

void SeedGrid(GridData& grid);

void ResetGrid(GridData& grid);

void UpdateGrid(GridData& grid);

void DrawGrid(const GridData& grid);

CellState GetCellState(const GridData& grid, int x, int y);

void ClearCell(GridData& grid, int x, int y);

void ClearProtectedCells(GridData& grid);
