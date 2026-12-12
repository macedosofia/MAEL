#ifndef LEVEL_MANAGER_H
#define LEVEL_MANAGER_H

#include "game_state.h"
#include "character.h"
#include "map.h"

void resetLevel(Map& map, const Map& initialMap,
    Character& character, int startRow, int startCol);

GameState getLevelCompletionState(int currentLevel, int totalLevels);

#endif
