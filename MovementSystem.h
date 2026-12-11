// Copyright (c) 2026 Carter Spangler
// Licensed under the MIT License. See LICENSE.txt in the project root for full license information.

#pragma once

#include "raylib.h"

#include "GameData.h"

void MoveHero(HeroData& hero, const GridData& grid);

void ResetHero(HeroData& hero, Texture2D& defaultTexture, int startX, int startY);

void DrawHero(const HeroData& hero, int cellSize);
