#ifndef GAME_H
#define GAME_H

#include "assets.h"

enum class GameOutcome {
    Victory,
    Defeat,
    Interrupted,
    Error
};

struct GameResult {
    GameOutcome outcome;
    int score;
    int completedLevels;
    const char* errorMessage = nullptr;
};

GameResult runGame(const GameAssets& assets);

#endif
