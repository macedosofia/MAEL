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
        map.totalLinks = 10;

        map.links[0] = {4, 26, 7, 3, false};
        map.links[1] = {4, 26, 7, 4, false};
        map.links[2] = {4, 26, 7, 5, false};

        map.links[3] = {5, 4, 3, 11, false};
        map.links[4] = {5, 4, 3, 12, false};
        map.links[5] = {5, 4, 3, 13, false};
        map.links[6] = {5, 4, 3, 14, false};
        map.links[7] = {5, 4, 3, 15, false};
        map.links[8] = {5, 4, 3, 16, false};
        map.links[9] = {5, 4, 3, 17, false};
        break;
        case 3:
        map.totalLinks = 7;
            map.links[0] = {14, 7, 11, 20, false};
            map.links[1] = {14, 7, 11, 21, false};

            map.links[2] = {4, 7, 7, 25, false};
            map.links[3] = {4, 7, 7, 26, false};
            map.links[4] = {4, 7, 7, 27, false};
            map.links[5] = {4, 7, 7, 28, false};

            map.links[6] = {5, 26, 2, 24, false};
        break;
    }
}


GameState getLevelCompletionState(int currentLevel, int totalLevels) {
    if (currentLevel == totalLevels) {
        return GameState::Victory;
    }

    return GameState::PhaseCompleted;
}
