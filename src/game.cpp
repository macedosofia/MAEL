#include "game.h"

#include "character.h"
#include "enemy.h"
#include "enemy_renderer.h"
#include "game_state.h"
#include "level_manager.h"
#include "map.h"
#include "map_renderer.h"
#include "ui.h"
#include "tower.h"
#include "assets.h"

#include "raylib.h"

#include <iostream>

int runGame(const GameAssets& assets) {
    constexpr int TILE_SIZE = 32;
    constexpr int PANEL_WIDTH = 200;

    constexpr int START_ROW = 28;
    constexpr int START_COL = 15;

    constexpr int MAX_ENERGY = 100;
    constexpr int ELECTRIC_DAMAGE = 20;
    constexpr int GAS_DAMAGE = 10;
    constexpr int GAS_TIME = 5;
    constexpr int TOTAL_LEVELS = 3;

    const int mapWidth = COLS * TILE_SIZE;
    const int windowWidth = mapWidth + PANEL_WIDTH;
    const int windowHeight = ROWS * TILE_SIZE;

    const int messageX = mapWidth + 20;
    const int messageY = windowHeight - 160;

    const char* levelFiles[TOTAL_LEVELS] = {
        "data/fase1.txt",
        "data/fase2.txt",
        "data/fase3.txt"
    };

    const char* levelNames[TOTAL_LEVELS] = {
        "O DESPERTAR",
        "FASE 2 - TESTE",
        "FASE 3 - TESTE"
    };

    SetWindowSize(windowWidth, windowHeight);

    int currentLevel = 1;

    Map map{};

    if (!loadMap(levelFiles[currentLevel - 1], map)) {
        std::cerr << "Erro ao carregar o mapa!" << std::endl;
        SetWindowSize(800, 600);
        return 1;
    }

    std::cout << "Mapa carregado com sucesso!" << std::endl;

    linkButtonDoor(map, currentLevel);

    Map initialLevelMap = map;

    Character mael{START_ROW, START_COL, MAX_ENERGY, 3, 0, 'w', 'n'};

    if (!isValidStartingPosition(mael, map)) {
        std::cerr << "Posição inicial inválida!" << std::endl;
        SetWindowSize(800, 600);
        return 1;
    }

    EnemySystem enemies{};

    if (!initializeEnemies(enemies, map, currentLevel,
                           START_ROW, START_COL)) {
        std::cerr << "Erro ao inicializar os inimigos!" << std::endl;
        SetWindowSize(800, 600);
        return 1;
    }

    EnemySystem initialLevelEnemies = enemies;

    TowerSystem towers{};

    if (!initializeTowers(towers, map)) {
        std::cerr << "Erro ao inicializar as torres!" << std::endl;
        return 1;
    }

    TowerSystem initialLevelTowers = towers;

    GameState gameState = GameState::Playing;

    int frame = 0;
    int seconds = 0;
    int delta_sec = 0;
    bool par = true;

    // ESC volta ao menu; fechar a janela (X) encerra o programa
    while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE)) {
        frame++;

        if (frame >= 60) {
            frame = 0;
            seconds++;
        }
        if(seconds - delta_sec == GAS_TIME && mael.status == 'c'){
            mael.status = 'n';
            delta_sec = 0;
        }

        if (gameState == GameState::Playing) {
            bool moved = false;

            updateCharacter(mael, map, moved);

            updateEnemies(enemies, map, mael, GetFrameTime());

            if (mael.energy > 0) {
                updateTowers(towers, mael, GetFrameTime());
            }

            if (mael.energy > 0 &&
                isEletricCamp(map, mael.row, mael.col) &&
                moved) {
                applyDamage(mael, ELECTRIC_DAMAGE);
            }

            if(isGasLeak(map, mael.row, mael.col) && (moved || frame == 0)){
                applyDamage(mael, GAS_DAMAGE);
                delta_sec = seconds;
                applyConfusion(mael);
            }

            if (processLifeLoss(mael, MAX_ENERGY)) {
                if (mael.lives > 0) {
                    resetLevel(map, initialLevelMap, mael,
                               START_ROW, START_COL);

                    enemies = initialLevelEnemies;
                    towers = initialLevelTowers;
                } else {
                    gameState = GameState::GameOver;
                }
            }

            if (gameState == GameState::Playing &&
                isExit(map, mael.row, mael.col)) {
                gameState = getLevelCompletionState(
                    currentLevel, TOTAL_LEVELS
                );
            }
        }
        else if (gameState == GameState::PhaseCompleted) {
            if (IsKeyPressed(KEY_ENTER)) {
                int nextLevel = currentLevel + 1;

                Map nextMap{};

                if (!loadMap(levelFiles[nextLevel - 1], nextMap)) {
                    std::cerr << "Erro ao carregar a próxima fase!"
                              << std::endl;
                    SetWindowSize(800, 600);
                    return 1;
                }

                Character nextCharacter = mael;

                nextCharacter.row = START_ROW;
                nextCharacter.col = START_COL;

                if (!isValidStartingPosition(nextCharacter, nextMap)) {
                    std::cerr << "Posição inicial inválida na fase "
                              << nextLevel << "!" << std::endl;
                    SetWindowSize(800, 600);
                    return 1;
                }

                EnemySystem nextEnemies{};

                if (!initializeEnemies(nextEnemies, nextMap, nextLevel,
                                       START_ROW, START_COL)) {
                    std::cerr << "Erro ao inicializar os inimigos da fase "
                              << nextLevel << "!" << std::endl;
                    SetWindowSize(800, 600);
                    return 1;
                }


                TowerSystem nextTowers{};

                if (!initializeTowers(nextTowers, nextMap)) {
                    std::cerr << "Erro ao inicializar as torres da fase " << nextLevel << "!" << std::endl;
                    return 1;

                }

                currentLevel = nextLevel;

                map = nextMap;
                linkButtonDoor(map, currentLevel);
                initialLevelMap = nextMap;

                enemies = nextEnemies;
                initialLevelEnemies = nextEnemies;

                towers = nextTowers;
                initialLevelTowers = nextTowers;

                mael.row = START_ROW;
                mael.col = START_COL;

                gameState = GameState::Playing;

                std::cout << "Fase " << currentLevel
                          << " carregada com sucesso!" << std::endl;
            }
        }

        BeginDrawing();

        ClearBackground(BLACK);

        if(seconds % 2 == 0){
            par = true;
        }else{
            par = false;
        }
        drawMap(map, TILE_SIZE, 0, 0, assets, par);
        drawTowers(towers, TILE_SIZE, 0, 0, assets);
        drawEnemies(enemies, TILE_SIZE, 0, 0, assets);
        drawCharacter(mael, TILE_SIZE, 0, 0, assets);

        drawSidePanel(
            mapWidth,
            0,
            PANEL_WIDTH,
            windowHeight,
            currentLevel,
            levelNames[currentLevel - 1]
        );

        drawEnergyIndicator(
            mael.energy,
            MAX_ENERGY,
            mapWidth + 20,
            140
        );

        drawLivesIndicator(
            mael.lives,
            mapWidth + 20,
            240
        );

        drawPointsIndicator(
            mael.points,
            mapWidth + 20,
            330
        );

        if (gameState == GameState::GameOver) {
            drawGameOverMessage(messageX, messageY);
        }
        else if (gameState == GameState::PhaseCompleted) {
            drawLevelCompletedMessage(messageX, messageY);

            DrawText(
                "ENTER: proxima fase",
                messageX,
                messageY + 35,
                14,
                LIGHTGRAY
            );
        }
        else if (gameState == GameState::Victory) {
            drawVictoryMessage(messageX, messageY);
        }

        EndDrawing();
    }
    SetWindowSize(800, 600);
    return 0;
}
