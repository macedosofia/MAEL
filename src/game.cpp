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

GameResult runGame(const GameAssets& assets) {
    constexpr int TILE_SIZE = 32;
    constexpr int PANEL_WIDTH = 200;

    constexpr int START_ROW = 28;
    constexpr int START_COL = 15;

    constexpr int MAX_ENERGY = 100;
    constexpr int ELECTRIC_DAMAGE = 20;
    constexpr int GAS_DAMAGE = 10;
    constexpr int GAS_TIME = 5;
    constexpr int TOTAL_LEVELS = 3;

    constexpr int LEVEL_POINTS[TOTAL_LEVELS] = {
        100, 200, 300
    };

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
        "INVASÃO",
        "A DESCOBERTA"
    };

    SetWindowSize(windowWidth, windowHeight);

    int currentLevel = 1;
    int completedLevels = 0;

    Map map{};

    if (!loadMap(levelFiles[currentLevel - 1], map)) {
        std::cerr << "Erro ao carregar o mapa!" << std::endl;

        return {
            GameOutcome::Error, 0, 0,
            "Erro ao carregar o mapa!"
        };
    }

    std::cout << "Mapa carregado com sucesso!" << std::endl;

    linkButtonDoor(map, currentLevel);

    Map initialLevelMap = map;

    Character mael{START_ROW, START_COL, MAX_ENERGY, 3, 0, 'w', 'n'};

    if (!isValidStartingPosition(mael, map)) {
        std::cerr << "Posição inicial inválida!" << std::endl;

        return {
            GameOutcome::Error, 0, 0,
            "Posicao inicial invalida!"
        };
    }

    EnemySystem enemies{};

    if (!initializeEnemies(enemies, map, currentLevel,
                           START_ROW, START_COL)) {
        std::cerr << "Erro ao inicializar os inimigos!" << std::endl;

        return {
            GameOutcome::Error, 0, 0,
            "Erro ao inicializar os inimigos!"
        };
    }

    EnemySystem initialLevelEnemies = enemies;

    TowerSystem towers{};

    if (!initializeTowers(towers, map)) {
        std::cerr << "Erro ao inicializar as torres!" << std::endl;

        return {
            GameOutcome::Error, 0, 0,
            "Erro ao inicializar as torres!"
        };
    }

    TowerSystem initialLevelTowers = towers;

    GameState gameState = GameState::Playing;

    int frame = 0;
    int seconds = 0;
    int delta_sec = 0;
    bool par = true;


    constexpr int TOTAL_DIALOGUES = 3;
    DialogueLine introDialogue[TOTAL_DIALOGUES] = {
        {"Dr. Perestroika", "Calma, Mael... Voce esta a salvo no abrigo subterraneo da resistencia.\nVoce sobreviveu a explosao no ataque das maquinas, mas perdeu parte da memoria."},
        {"Dr. Perestroika", "Para salva-lo, reconstrui seu corpo com proteses e implantes experimentais.\nEles garantem reflexos sobre-humanos, alta resistencia e pouco cansaco."},
        {"Dr. Perestroika", "O mundo la fora esta em ruinas. Siga pela saida deste abrigo ate a cidade.\nTodos os sobreviventes precisam de voce agora. Tome cuidado!"}
    };

    int currentDialogue = 0;
    gameState = GameState::Dialogue;

    // ESC returns the game result; closing the window exits the program.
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
        if(gameState == GameState::Dialogue){
            if (IsKeyPressed(KEY_ENTER)) {
                currentDialogue++;
                if (currentDialogue >= TOTAL_DIALOGUES) {
                    gameState = GameState::Playing;
                }
            }
        }
        else if (gameState == GameState::Playing) {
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

                completedLevels++;

                addPoints(mael, LEVEL_POINTS[currentLevel - 1]);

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

                    return {
                        GameOutcome::Error, 0, 0,
                        "Erro ao carregar a proxima fase!"
                    };
                }

                Character nextCharacter = mael;

                nextCharacter.row = START_ROW;
                nextCharacter.col = START_COL;

                if (!isValidStartingPosition(nextCharacter, nextMap)) {
                    std::cerr << "Posição inicial inválida na fase "
                              << nextLevel << "!" << std::endl;

                    return {
                        GameOutcome::Error, 0, 0,
                        "Posicao inicial inválida na próxima fase!"
                    };
                }

                EnemySystem nextEnemies{};

                if (!initializeEnemies(nextEnemies, nextMap, nextLevel,
                                       START_ROW, START_COL)) {
                    std::cerr << "Erro ao inicializar os inimigos da fase "
                              << nextLevel << "!" << std::endl;

                    return {
                        GameOutcome::Error, 0, 0,
                        "Erro ao inicializar os inimigos da proxima fase!"
                    };
                }

                TowerSystem nextTowers{};

                if (!initializeTowers(nextTowers, nextMap)) {
                    std::cerr << "Erro ao inicializar as torres da fase " << nextLevel << "!" << std::endl;

                    return {
                        GameOutcome::Error, 0, 0,
                        "Erro ao inicializar as torres da proxima fase!"
                    };
                }

                currentLevel = nextLevel;

                map = nextMap;
                linkButtonDoor(map, currentLevel);
                initialLevelMap = map;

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

        if (gameState == GameState::Dialogue) {
            drawDialogueBox(mapWidth, windowHeight, introDialogue[currentDialogue], assets);
        }

        if (gameState == GameState::GameOver) {
            drawGameOverMessage(messageX, messageY);

            DrawText(
                "ESC: estatisticas",
                messageX,
                messageY + 35,
                14,
                LIGHTGRAY
            );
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

            DrawText(
                "ESC: estatisticas",
                messageX,
                messageY + 35,
                14,
                LIGHTGRAY
            );
        }

        EndDrawing();
    }

    GameOutcome outcome = GameOutcome::Interrupted;

    if (gameState == GameState::Victory) {
        outcome = GameOutcome::Victory;
    }
    else if (gameState == GameState::GameOver) {
        outcome = GameOutcome::Defeat;
    }

    return {
        outcome,
        mael.points,
        completedLevels
    };
}
