/*
 * Author:
 * Carter Spangler
 *
 * Purpose:
 * A game where a hero survives
 *
 * Copyright:
 * (C) 2026 Carter Spangler
 * Licensed under the MIT License. See LICENSE.txt in the project root for full license information.
 *
 * Acknowledgements:
 * Based on a Java assignment at the University of Mount Union as
 * part of CSC120: Programming and Problem Solving I. This project
 * contains no assignment solutions as the pure-OOP style of the
 * course became cumbersome in c++.
 *
 */

#include <ctime>

#include "raylib.h"

#include "GameData.h"
#include "GridSystem.h"
#include "MovementSystem.h"
#include "AssetLoader.h"

// window and grid settings
const int GRID_WIDTH = 1000;
const int GRID_HEIGHT = 800;
const int CELL_SIZE = 30;
const int WIDTH = 1100;
const int HEIGHT = 950;


enum class GameState {
    MENU,
    ACTIVE,
    WON,
    LOST
};


// full-screen tinted overlay with centered message text
// supposedly this is supposed to have a static keyword
static void DrawOverlay(const char* message, Color tint) {
    int fontSize = 50;
    int textWidth = MeasureText(message, fontSize);

    DrawRectangle(0, 0, WIDTH, HEIGHT, tint);
    DrawText(message, (WIDTH - textWidth) / 2, HEIGHT / 4, fontSize, BLACK);
}

// draws a button with hover feedback and a centered label; returns true on click
// supposedly this is supposed to have a static keyword
static bool DrawButton(Rectangle rect, const char* label, int fontSize = 20) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);

    DrawRectangleRec(rect, LIGHTGRAY);
    DrawRectangleLinesEx(rect, 2, DARKGRAY);

    int textWidth = MeasureText(label, fontSize);
    DrawText(label,rect.x + (rect.width - textWidth) / 2,
             rect.y + (rect.height - fontSize) / 2, fontSize, BLACK);

    return hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void ResetGame(GridData& grid, HeroData& hero, GameState& currentState, Texture2D& defaultTexture, float& timer) {
                  // all these need to be passed by reference
    ResetGrid(grid);
    ResetHero(hero, defaultTexture, grid.startX, grid.startY);
    ClearProtectedCells(grid);

    currentState = GameState::ACTIVE;
    timer = 0.0f;
}

int main() {
    // Initialization
    InitWindow(WIDTH, HEIGHT, "Cell Survivor");
    SetTargetFPS(30);
    SetRandomSeed(static_cast<unsigned int>(std::time(nullptr)));
    const float updateTime = 0.25f;

    GameState currentState = GameState::MENU;
    // grid for the menu screen
    GridData menuGrid;
    // the + CELL_SIZE makes sure the grid covers the entire screen
    InitializeGrid(menuGrid, WIDTH+CELL_SIZE, HEIGHT+CELL_SIZE, CELL_SIZE, 30, 3);
    // the following line is here because otherwise the starting grid never gets
    // initialized causes a silent failure of the program copying over the empty
    // vector in the ResetGrid(menuGrid).
    menuGrid.startingGrid = menuGrid.currentGen;
    ResetGrid(menuGrid);
    float menuTimer = 0.0f;

    // grid you play on
    // should probably implement a way of selecting levels but I haven't
    GridData grid = LoadGridData("assets/level1.txt");
    ResetGrid(grid);
    float timer = 0.0f;

    // initialize hero graphics
    Texture2D heroDefaultTexture = LoadTexture("assets/hero.png");
    Texture2D heroMagicTexture = LoadTexture("assets/magicHero.png");
    Texture2D heroSmooshTexture = LoadTexture("assets/smoosh.png");
    HeroData hero;
    hero.texture = heroDefaultTexture;
    ResetHero(hero, heroDefaultTexture, grid.startX, grid.startY);

    // hero should not have noise randomly spawn on them program
    // should track the hero x-y and continue this noise exemption
    grid.noiseExempt.push_back({ hero.x, hero.y });

    // buttons
    const float menuButtonW = 240.0f;
    const float menuButtonH = 60.0f;
    Rectangle startButton = { (WIDTH - menuButtonW) / 2.0f, HEIGHT / 2.0f - 40, menuButtonW, menuButtonH };
    Rectangle exitButton  = { (WIDTH - menuButtonW) / 2.0f, HEIGHT / 2.0f + 40, menuButtonW, menuButtonH };
    Rectangle resetButton = { 10, HEIGHT - 60, 100, 40 };
    Rectangle menuButton  = { 120, HEIGHT - 60, 100, 40 };

    // main loop
    bool done = false; // would like to have done directly integrated into the game state enum
    while (!done && !WindowShouldClose()) {
        // ********************************************************************
        // update
        // ********************************************************************
        if (currentState == GameState::ACTIVE) {
            timer += GetFrameTime();

            if (timer >= updateTime) {
                timer = 0.0f;

                // the hero may have moved since the last tick
                grid.noiseExempt[0] = { hero.x, hero.y };
                UpdateGrid(grid);

                // fog cells can reach the player even when they do not move
                if (GetCellState(grid, hero.x, hero.y)  == CellState::ALIVE) {
                    hero.isAlive = false;
                }
            }

            MoveHero(hero, grid);

            if (!hero.isAlive) {
                currentState = GameState::LOST;
                hero.texture = heroSmooshTexture;
            }
            else if (hero.x == grid.targetX && hero.y == grid.targetY) {
                currentState = GameState::WON;
                hero.texture = heroMagicTexture;
            }
        }

        // ********************************************************************
        // draw
        // ********************************************************************
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // need to manage the win loose game state so I don't have the weird branch
        if (currentState == GameState::MENU) {
            // menu background
            menuTimer += GetFrameTime();

            if (menuTimer >= updateTime) {
                menuTimer = 0.0f;
                UpdateGrid(menuGrid);
            }

            DrawGrid(menuGrid);

            // menu buttons
            const char* title = "CELL SURVIVOR";
            int titleWidth = MeasureText(title, 60);
            DrawText(title, (WIDTH - titleWidth) / 2, HEIGHT / 4, 60, BLACK);

            if (DrawButton(startButton, "START GAME", 24)) {
                ResetGame(grid, hero, currentState, heroDefaultTexture, timer);
            }
            if (DrawButton(exitButton, "EXIT", 24)) {
                done = true;
            }
        }
        else {
            DrawGrid(grid);

            // draw end cell over top of the grid
            DrawRectangle(grid.targetX * CELL_SIZE, grid.targetY * CELL_SIZE, CELL_SIZE, CELL_SIZE, GOLD);

            DrawHero(hero, CELL_SIZE);

            DrawText("MOVE: WASD", 240, HEIGHT - 52, 20, DARKGRAY);
            DrawText("Reach the gold tile and avoid the fog", 400, HEIGHT - 52, 20, DARKGRAY);

            // win/lose overlays
            switch (currentState) {
                case GameState::WON:
                    DrawOverlay("YOU WON", Color{40, 170, 90, 150});
                    break;
                case GameState::LOST:
                    DrawOverlay("YOU LOST", Color{190, 33, 55, 128});
                    break;
                default:
                    break;
            }

            if (DrawButton(resetButton, "RESET")) {
                ResetGame(grid, hero, currentState, heroDefaultTexture, timer);
            }
            if (DrawButton(menuButton, "MENU")) {
                currentState = GameState::MENU;
            }
        }

        EndDrawing();
    } // end of game loop

    // DE-INITIALIZATION
    CloseWindow();

    return 0;
} // end of main()
