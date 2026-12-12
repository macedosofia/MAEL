#include "game.h"

#include "map.h"
#include "map_renderer.h"
#include "character.h"
#include "ui.h"

#include "raylib.h"

#include <iostream>

enum class GameState {
    Playing,
    PhaseCompleted,
    GameOver,
    Victory
};

int runGame() {
    constexpr int TILE_SIZE = 20;
    constexpr int PANEL_WIDTH = 200;

    constexpr int START_ROW = 1;
    constexpr int START_COL = 1;

    const int mapWidth = COLS * TILE_SIZE;
    const int windowWidth = mapWidth + PANEL_WIDTH;
    const int windowHeight = ROWS * TILE_SIZE;

    constexpr int MAX_ENERGY = 100;

    Map map{};

    if (!loadMap("data/fase1.txt", map)) {
        std::cerr << "Erro ao carregar o mapa!" << std::endl;
        return 1;
    }

    std::cout << "Mapa carregado com sucesso!" << std::endl;

    Character mael{START_ROW, START_COL, MAX_ENERGY, 3, 0};

    if (!isValidStartingPosition(mael, map)) {
        std::cerr << "Posição inicial inválida!" << std::endl;
        return 1;
    }

    InitWindow(windowWidth, windowHeight, "MAEL - O Despertar");

    SetTargetFPS(60);

    GameState gameState = GameState::Playing;

    while (!WindowShouldClose()) {
        if (gameState == GameState::Playing) {
            updateCharacter(mael, map);

            if (processLifeLoss(mael, MAX_ENERGY)) {
                if (mael.lives > 0) {
                    mael.row = START_ROW;
                    mael.col = START_COL;
                } else {
                    gameState = GameState::GameOver;
                }
            }

            if (gameState == GameState::Playing && isExit(map, mael.row, mael.col)) {
                gameState = GameState::PhaseCompleted;
            }
        }

        BeginDrawing();

        ClearBackground(BLACK);

        drawMap(map, TILE_SIZE, 0, 0);
        drawCharacter(mael, TILE_SIZE, 0, 0);

        drawSidePanel(mapWidth, 0, PANEL_WIDTH, windowHeight, 1, "O DESPERTAR");

        drawEnergyIndicator(mael.energy, MAX_ENERGY, mapWidth + 20, 140);

        drawLivesIndicator(mael.lives, mapWidth + 20, 240);

        drawPointsIndicator(mael.points, mapWidth + 20, 330);

        if (gameState == GameState::GameOver) {
            drawGameOverMessage(mapWidth + 20, windowHeight / 2);
        } else if (gameState == GameState::PhaseCompleted) {
            drawLevelCompletedMessage(mapWidth + 20, windowHeight / 2);
        } else if (gameState == GameState::Victory) {
            drawVictoryMessage(mapWidth + 20, windowHeight / 2);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
