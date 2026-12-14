#include "level_manager.h"

void resetLevel(Map& map, const Map& initialMap,
                Character& character, int startRow, int startCol) {
    map = initialMap;

    character.row = startRow;
    character.col = startCol;
}

void linkButtonDoor(Map& map, int currentLevel){
    switch(currentLevel){
        case 1:
        map.totalLinks = 4;
        //rowbtn colbtn rowdoor coldoor isOpen
        map.links[0] = {9, 25, 5, 13, false};
        map.links[1] = {9, 25, 5, 14, false};
        map.links[2] = {9, 25, 5, 15, false};
        map.links[3] = {9, 25, 5, 16, false};
        break;
        case 2:
        break;
        case 3:
        break;
    }
}


GameState getLevelCompletionState(int currentLevel, int totalLevels) {
    if (currentLevel == totalLevels) {
        return GameState::Victory;
    }

    return GameState::PhaseCompleted;
}
