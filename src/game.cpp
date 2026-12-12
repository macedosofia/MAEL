#include "game.h"

#include "map.h"
#include "map_renderer.h"
#include "character.h"
#include "ui.h"

#include "raylib.h"

#include <iostream>

int runGame() {
    constexpr int TILE_SIZE = 20;
    constexpr int PANEL_WIDTH = 200;

    constexpr int START_ROW = 1;
    constexpr int START_COL = 1;

    const int mapWidth = COLS * TILE_SIZE;
    const int windowWidth = mapWidth + PANEL_WIDTH;
    const int windowHeight = ROWS * TILE_SIZE;

    constexpr int MAX_ENERGY = 100;
    constexpr int ELETRIC_DAMAGE = 20;

    Map map{};

    if (!loadMap("data/fase1.txt", map)) {
        std::cerr << "Error loading map!" << std::endl;
        return 1;
    }

    std::cout << "Map loaded successfully!" << std::endl;

    Character mael{START_ROW, START_COL, MAX_ENERGY, 3, 0, 'w'};

    if (!isValidStartingPosition(mael, map)) {
        std::cerr << "Invalid starting position!" << std::endl;
        return 1;
    }

    InitWindow(windowWidth, windowHeight, "MAEL - O Despertar");

    SetTargetFPS(60);

    bool levelCompleted = false;
    bool new_move = false;
    int frame = 0;

    while (!WindowShouldClose()) {
        frame++;
        if(frame > 60){
            frame = 0;
        }

        if (!levelCompleted) {
            if (mael.energy <= 0) {
                if(processLifeLoss(mael, MAX_ENERGY)){
                    mael.col = START_COL;
                    mael.row = START_ROW;
                }
            }else{
                updateCharacter(mael, map, new_move);
            }

            if (isExit(map, mael.row, mael.col)) {
                levelCompleted = true;
            }
            if (isEletricCamp(map, mael.row, mael.col) && (frame == 0 || new_move)){
                applyDamage(mael, ELETRIC_DAMAGE);
            }
            new_move = false;
        }

        BeginDrawing();

        ClearBackground(BLACK);

        drawMap(map, TILE_SIZE, 0, 0);
        drawCharacter(mael, TILE_SIZE, 0, 0);

        drawSidePanel(mapWidth, 0, PANEL_WIDTH, windowHeight, 1, "O DESPERTAR",  mael.energy, mael.lives);

        drawEnergyIndicator(mael.energy, MAX_ENERGY, mapWidth + 20, 140);
        if (levelCompleted) {
            drawLevelCompletedMessage(mapWidth + 20, windowHeight / 2);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
