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

    std::cout << "Teste de reinício da fase aprovado!" << std::endl;
}

void testLevelCompletionState() {
    assert(getLevelCompletionState(1, 3) == GameState::PhaseCompleted);

    assert(getLevelCompletionState(2, 3) == GameState::PhaseCompleted);

    assert(getLevelCompletionState(3, 3) == GameState::Victory);

    std::cout << "Teste de conclusão de fases aprovado!" << std::endl;
}

int main() {
    testResetLevel();
    testLevelCompletionState();

    return 0;
}
