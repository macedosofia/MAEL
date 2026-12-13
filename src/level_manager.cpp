#include "level_manager.h"

void resetLevel(Map& map, const Map& initialMap,
                Character& character, int startRow, int startCol) {
    map = initialMap;

    character.row = startRow;
    character.col = startCol;
}

GameState getLevelCompletionState(int currentLevel, int totalLevels) {
    if (currentLevel == totalLevels) {
        return GameState::Victory;
    }

    return GameState::PhaseCompleted;
}
