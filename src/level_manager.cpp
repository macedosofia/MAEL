#include "level_manager.h"

void resetLevel(Map& map, const Map& initialMap,
                Character& character, int startRow, int startCol) {
    map = initialMap;

    character.row = startRow;
    character.col = startCol;
}
