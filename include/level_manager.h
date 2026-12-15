#ifndef LEVEL_MANAGER_H
#define LEVEL_MANAGER_H

#include "game_state.h"
#include "character.h"
#include "map.h"

void resetLevel(Map& map, const Map& initialMap,
    Character& character, int startRow, int startCol);

void linkButtonDoor(Map& map, int currentLevel);

GameState getLevelCompletionState(int currentLevel, int totalLevels);

#endif
