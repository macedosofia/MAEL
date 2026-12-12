#include <cassert>
#include <iostream>

#include "level_manager.h"

void testResetLevel() {
    Map initialMap{};

    initialMap.cells[4][5] = TILE_WALL;

    Map currentMap = initialMap;

    currentMap.cells[4][5] = TILE_EMPTY;

    Character mael{10, 12, 100, 2, 150};

    resetLevel(currentMap, initialMap, mael, 1, 1);

    assert(currentMap.cells[4][5] == TILE_WALL);

    assert(mael.row == 1);
    assert(mael.col == 1);

    assert(mael.energy == 100);
    assert(mael.lives == 2);
    assert(mael.points == 150);

    std::cout << "Teste de reinicio da fase aprovado!" << std::endl;
}

int main() {
    testResetLevel();

    return 0;
}
