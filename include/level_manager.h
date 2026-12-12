#ifndef LEVEL_MANAGER_H
#define LEVEL_MANAGER_H

#include "character.h"
#include "map.h"

void resetLevel(Map& map, const Map& initialMap,
                Character& character, int startRow, int startCol);

#endif
