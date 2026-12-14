#include "enemy.h"
#include "level_manager.h"

#include <cassert>
#include <cmath>
#include <iostream>

void testHorizontalMovement() {
    Map map{};

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.row == 5);
    assert(enemy.col == 6);
    assert(enemy.direction == 1);
}

void testVerticalMovement() {
    Map map{};

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Vertical,
        -1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.row == 4);
    assert(enemy.col == 5);
    assert(enemy.direction == -1);
}

void testMaximumPatrolLimit() {
    Map map{};

    PatrolEnemy enemy{
        5, 8,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.col == 8);
    assert(enemy.direction == -1);

    movePatrolEnemy(enemy, map);

    assert(enemy.col == 7);
}

void testMinimumPatrolLimit() {
    Map map{};

    PatrolEnemy enemy{
        2, 5,
        PatrolAxis::Vertical,
        -1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.row == 2);
    assert(enemy.direction == 1);

    movePatrolEnemy(enemy, map);

    assert(enemy.row == 3);
}

void testWallCollision() {
    Map map{};

    map.cells[5][6] = TILE_WALL;

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.row == 5);
    assert(enemy.col == 5);
    assert(enemy.direction == -1);

    movePatrolEnemy(enemy, map);

    assert(enemy.col == 4);

    assert(map.cells[5][6] == TILE_WALL);
}

void testMapBoundary() {
    Map map{};

    PatrolEnemy enemy{
        0, 5,
        PatrolAxis::Vertical,
        -1,
        -1, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.row == 0);
    assert(enemy.col == 5);
    assert(enemy.direction == 1);
}

void testMovementInterval() {
    Map map{};

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    updatePatrolEnemy(enemy, map, 0.25f);

    assert(enemy.col == 5);

    updatePatrolEnemy(enemy, map, 0.25f);

    assert(enemy.col == 6);
    assert(enemy.elapsedTime == 0.0f);
}

void testRemainingTime() {
    Map map{};

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    updatePatrolEnemy(enemy, map, 0.75f);

    assert(enemy.col == 6);
    assert(std::fabs(enemy.elapsedTime - 0.25f) < 0.0001f);

    updatePatrolEnemy(enemy, map, 0.25f);

    assert(enemy.col == 7);
}

void testLargeDeltaTime() {
    Map map{};

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    updatePatrolEnemy(enemy, map, 1.25f);

    assert(enemy.col == 6);
    assert(std::fabs(enemy.elapsedTime - 0.25f) < 0.0001f);
}

void testMultiplePatrolEnemies() {
    Map map{};

    PatrolEnemy enemies[2] = {
        {
            5, 5,
            PatrolAxis::Horizontal,
            1,
            2, 8,
            0.5f, 0.0f
        },
        {
            10, 10,
            PatrolAxis::Vertical,
            -1,
            7, 15,
            1.0f, 0.0f
        }
    };

    for (int i = 0; i < 2; i++) {
        updatePatrolEnemy(enemies[i], map, 0.5f);
    }

    assert(enemies[0].col == 6);
    assert(enemies[1].row == 10);

    for (int i = 0; i < 2; i++) {
        updatePatrolEnemy(enemies[i], map, 0.5f);
    }

    assert(enemies[0].col == 7);
    assert(enemies[1].row == 9);
}

void testManhattanDistance() {
    assert(calculateManhattanDistance(1, 1, 3, 4) == 5);
    assert(calculateManhattanDistance(3, 4, 1, 1) == 5);
    assert(calculateManhattanDistance(5, 5, 5, 5) == 0);
}

void testChaserDetection() {
    ChaserEnemy enemy{
        5, 5,
        5,
        0.4f, 0.0f
    };

    assert(isPlayerInRange(enemy, 5, 8));
    assert(isPlayerInRange(enemy, 7, 8));
    assert(!isPlayerInRange(enemy, 10, 10));
}

void testChaserOutsideRange() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 10, 10);

    assert(enemy.row == 5);
    assert(enemy.col == 5);
}

void testChaserHorizontalMovement() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 5, 8);

    assert(enemy.row == 5);
    assert(enemy.col == 6);

    moveChaserEnemy(enemy, map, 5, 3);

    assert(enemy.row == 5);
    assert(enemy.col == 5);
}

void testChaserVerticalMovement() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 2, 5);

    assert(enemy.row == 4);
    assert(enemy.col == 5);

    moveChaserEnemy(enemy, map, 7, 5);

    assert(enemy.row == 5);
    assert(enemy.col == 5);
}

void testChaserAxisPriority() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 7, 8);

    assert(enemy.row == 5);
    assert(enemy.col == 6);
}

void testChaserAxisTie() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 7, 7);

    assert(enemy.row == 5);
    assert(enemy.col == 6);
}

void testChaserAlternativeMovement() {
    Map map{};

    map.cells[5][6] = TILE_WALL;

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 7, 8);

    assert(enemy.row == 6);
    assert(enemy.col == 5);
    assert(map.cells[5][6] == TILE_WALL);
}

void testChaserBlocked() {
    Map map{};

    map.cells[5][6] = TILE_WALL;
    map.cells[6][5] = TILE_WALL;

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 7, 8);

    assert(enemy.row == 5);
    assert(enemy.col == 5);
}

void testChaserAtPlayerPosition() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, 5, 5);

    assert(enemy.row == 5);
    assert(enemy.col == 5);
}

void testChaserMapBoundary() {
    Map map{};

    ChaserEnemy enemy{0, 5, 5, 0.4f, 0.0f};

    moveChaserEnemy(enemy, map, -1, 5);

    assert(enemy.row == 0);
    assert(enemy.col == 5);
}

void testChaserMovementInterval() {
    Map map{};

    ChaserEnemy enemy{5, 5, 5, 0.4f, 0.0f};

    updateChaserEnemy(enemy, map, 5, 9, 0.2f);

    assert(enemy.col == 5);

    updateChaserEnemy(enemy, map, 5, 9, 0.2f);

    assert(enemy.col == 6);
}

void testMultipleChaserEnemies() {
    Map map{};

    ChaserEnemy enemies[2] = {
        {5, 5, 5, 0.4f, 0.0f},
        {10, 10, 5, 0.4f, 0.0f}
    };

    for (int i = 0; i < 2; i++) {
        updateChaserEnemy(enemies[i], map, 5, 8, 0.4f);
    }

    assert(enemies[0].row == 5);
    assert(enemies[0].col == 6);

    assert(enemies[1].row == 10);
    assert(enemies[1].col == 10);
}

void testEnemyPosition() {
    EnemySystem enemies{};

    enemies.patrolCount = 1;
    enemies.chaserCount = 1;

    enemies.patrolEnemies[0] = {
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    enemies.chaserEnemies[0] = {
        10, 10, 5, 0.4f, 0.0f
    };

    assert(isEnemyAtPosition(enemies, 5, 5));
    assert(isEnemyAtPosition(enemies, 10, 10));
    assert(!isEnemyAtPosition(enemies, 3, 3));
}

void testEmptyEnemySystem() {
    Map map{};
    EnemySystem enemies{};

    Character mael{5, 5, 100, 3, 0, 'w'};

    updateEnemies(enemies, map, mael, 1.0f);

    assert(!isEnemyAtPosition(enemies, 5, 5));
    assert(mael.energy == 100);
    assert(mael.lives == 3);
}

void testPatrolEnemyBlockedByEnemy() {
    Map map{};
    EnemySystem enemies{};

    enemies.patrolCount = 2;

    enemies.patrolEnemies[0] = {
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    enemies.patrolEnemies[1] = {
        5, 6,
        PatrolAxis::Horizontal,
        -1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemies.patrolEnemies[0], map, &enemies);

    assert(enemies.patrolEnemies[0].col == 5);
    assert(enemies.patrolEnemies[0].direction == -1);
    assert(enemies.patrolEnemies[1].col == 6);
}

void testChaserAlternativeMovementBlockedByEnemy() {
    Map map{};
    EnemySystem enemies{};

    enemies.patrolCount = 1;
    enemies.chaserCount = 1;

    enemies.patrolEnemies[0] = {
        5, 6,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    enemies.chaserEnemies[0] = {
        5, 5, 5, 0.4f, 0.0f
    };

    moveChaserEnemy(
        enemies.chaserEnemies[0],
        map,
        7, 8,
        &enemies
    );

    assert(enemies.chaserEnemies[0].row == 6);
    assert(enemies.chaserEnemies[0].col == 5);
}

void testEnemySystemUpdate() {
    Map map{};
    EnemySystem enemies{};

    enemies.patrolCount = 1;
    enemies.chaserCount = 1;

    enemies.patrolEnemies[0] = {
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    enemies.chaserEnemies[0] = {
        10, 10, 5, 0.4f, 0.0f
    };

    Character mael{10, 13, 100, 3, 0, 'w'};

    updateEnemies(enemies, map, mael, 0.5f);

    assert(enemies.patrolEnemies[0].col == 6);
    assert(enemies.chaserEnemies[0].col == 11);
    assert(mael.energy == 100);
    assert(mael.lives == 3);
}

void testNoEnemyCollision() {
    EnemySystem enemies{};

    enemies.chaserCount = 1;
    enemies.chaserEnemies[0] = {
        5, 5, 5, 0.4f, 0.0f
    };

    Character mael{5, 6, 100, 3, 0, 'w'};

    assert(!checkEnemyCollision(enemies, mael));
    assert(mael.energy == 100);
    assert(mael.lives == 3);
}

void testPlayerMovesIntoEnemy() {
    Map map{};
    EnemySystem enemies{};

    enemies.patrolCount = 1;

    enemies.patrolEnemies[0] = {
        5, 6,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    Character mael{5, 5, 75, 3, 0, 'd'};

    moveCharacter(mael, map, 0, 1, 'd');

    updateEnemies(enemies, map, mael, 0.5f);

    assert(mael.energy == 0);
    assert(mael.lives == 3);

    // The collision must be detected before the enemy moves.
    assert(enemies.patrolEnemies[0].col == 6);
}

void testPatrolEnemyMovesIntoPlayer() {
    Map map{};
    EnemySystem enemies{};

    enemies.patrolCount = 1;

    enemies.patrolEnemies[0] = {
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    Character mael{5, 6, 100, 3, 0, 'w'};

    updateEnemies(enemies, map, mael, 0.5f);

    assert(enemies.patrolEnemies[0].col == 6);
    assert(mael.energy == 0);
    assert(mael.lives == 3);
}

void testChaserEnemyMovesIntoPlayer() {
    Map map{};
    EnemySystem enemies{};

    enemies.chaserCount = 1;

    enemies.chaserEnemies[0] = {
        5, 5, 5, 0.4f, 0.0f
    };

    Character mael{5, 6, 100, 3, 0, 'w'};

    updateEnemies(enemies, map, mael, 0.4f);

    assert(enemies.chaserEnemies[0].col == 6);
    assert(mael.energy == 0);
    assert(mael.lives == 3);
}

void testLethalCollisionCausesLifeLoss() {
    EnemySystem enemies{};

    enemies.chaserCount = 1;

    enemies.chaserEnemies[0] = {
        5, 5, 5, 0.4f, 0.0f
    };

    Character mael{5, 5, 25, 3, 0, 'w'};

    assert(checkEnemyCollision(enemies, mael));
    assert(mael.energy == 0);

    assert(processLifeLoss(mael, 100));

    assert(mael.lives == 2);
    assert(mael.energy == 100);
}

void testLethalCollisionOnLastLife() {
    EnemySystem enemies{};

    enemies.chaserCount = 1;

    enemies.chaserEnemies[0] = {
        5, 5, 5, 0.4f, 0.0f
    };

    Character mael{5, 5, 100, 1, 0, 'w'};

    assert(checkEnemyCollision(enemies, mael));
    assert(processLifeLoss(mael, 100));

    assert(mael.energy == 0);
    assert(mael.lives == 0);
}

void testLethalCollisionStopsEnemyUpdate() {
    Map map{};
    EnemySystem enemies{};

    enemies.patrolCount = 1;
    enemies.chaserCount = 1;

    enemies.patrolEnemies[0] = {
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    enemies.chaserEnemies[0] = {
        5, 8, 5, 0.4f, 0.0f
    };

    Character mael{5, 6, 100, 3, 0, 'w'};

    updateEnemies(enemies, map, mael, 0.5f);

    assert(mael.energy == 0);
    assert(enemies.patrolEnemies[0].col == 6);

    // The chaser must not move after the lethal collision.
    assert(enemies.chaserEnemies[0].col == 8);

    updateEnemies(enemies, map, mael, 0.5f);

    assert(enemies.chaserEnemies[0].col == 8);
    assert(mael.lives == 3);
}

void testEnemiesRespectEnergyStations() {
    Map map{};

    map.cells[5][6] = TILE_STATION;
    map.cells[5][4] = TILE_OFF_STATION;

    PatrolEnemy enemy{
        5, 5,
        PatrolAxis::Horizontal,
        1,
        2, 8,
        0.5f, 0.0f
    };

    movePatrolEnemy(enemy, map);

    assert(enemy.col == 5);
    assert(enemy.direction == -1);

    movePatrolEnemy(enemy, map);

    assert(enemy.col == 5);
    assert(enemy.direction == 1);

    assert(map.cells[5][6] == TILE_STATION);
    assert(map.cells[5][4] == TILE_OFF_STATION);
}

void testEnemyInitialization() {
    Map map{};
    EnemySystem enemies{};

    assert(loadMap("data/fase1.txt", map));
    assert(initializeEnemies(enemies, map, 1, 1, 1));

    assert(enemies.patrolCount == 0);
    assert(enemies.chaserCount == 0);

    assert(loadMap("data/fase2.txt", map));
    assert(initializeEnemies(enemies, map, 2, 1, 1));

    assert(enemies.patrolCount == 2);
    assert(enemies.chaserCount == 0);

    assert(loadMap("data/fase3.txt", map));
    assert(initializeEnemies(enemies, map, 3, 1, 1));

    assert(enemies.patrolCount == 2);
    assert(enemies.chaserCount == 2);

    assert(!isEnemyAtPosition(enemies, 1, 1));

    for (int i = 0; i < enemies.patrolCount; i++) {
        assert(isWalkable(
            map,
            enemies.patrolEnemies[i].row,
            enemies.patrolEnemies[i].col
        ));

        assert(enemies.patrolEnemies[i].elapsedTime == 0.0f);
    }

    for (int i = 0; i < enemies.chaserCount; i++) {
        assert(isWalkable(
            map,
            enemies.chaserEnemies[i].row,
            enemies.chaserEnemies[i].col
        ));

        assert(enemies.chaserEnemies[i].elapsedTime == 0.0f);
    }

    assert(initializeEnemies(enemies, map, 1, 1, 1));

    assert(enemies.patrolCount == 0);
    assert(enemies.chaserCount == 0);
}

void testInvalidEnemyInitialization() {
    Map map{};
    EnemySystem enemies{};

    assert(initializeEnemies(enemies, map, 2, 1, 1));

    assert(!initializeEnemies(enemies, map, 4, 1, 1));

    map.cells[8][6] = TILE_WALL;

    assert(!initializeEnemies(enemies, map, 3, 1, 1));

    assert(enemies.patrolCount == 2);
    assert(enemies.chaserCount == 0);

    map.cells[8][6] = TILE_EMPTY;

    assert(!initializeEnemies(enemies, map, 3, 8, 6));

    assert(enemies.patrolCount == 2);
    assert(enemies.chaserCount == 0);
}

void testEnemyResetAfterLifeLoss() {
    Map map{};
    EnemySystem enemies{};

    assert(loadMap("data/fase3.txt", map));
    assert(initializeEnemies(enemies, map, 3, 1, 1));

    const Map initialMap = map;
    const EnemySystem initialEnemies = enemies;

    Character mael{1, 1, 100, 3, 0, 'w'};

    updateEnemies(enemies, map, mael, 0.75f);

    assert(enemies.patrolEnemies[0].col !=
           initialEnemies.patrolEnemies[0].col);

    enemies.patrolEnemies[0].direction = -1;

    enemies.chaserEnemies[0].row++;
    enemies.chaserEnemies[0].elapsedTime = 0.2f;

    // Force a lethal collision.
    mael.row = enemies.patrolEnemies[0].row;
    mael.col = enemies.patrolEnemies[0].col;

    assert(checkEnemyCollision(enemies, mael));
    assert(processLifeLoss(mael, 100));

    resetLevel(map, initialMap, mael, 1, 1);
    enemies = initialEnemies;

    assert(mael.row == 1);
    assert(mael.col == 1);
    assert(mael.energy == 100);
    assert(mael.lives == 2);

    assert(enemies.patrolCount == 2);
    assert(enemies.chaserCount == 2);

    for (int i = 0; i < enemies.patrolCount; i++) {
        assert(enemies.patrolEnemies[i].row ==
               initialEnemies.patrolEnemies[i].row);

        assert(enemies.patrolEnemies[i].col ==
               initialEnemies.patrolEnemies[i].col);

        assert(enemies.patrolEnemies[i].direction ==
               initialEnemies.patrolEnemies[i].direction);

        assert(enemies.patrolEnemies[i].elapsedTime == 0.0f);
    }

    for (int i = 0; i < enemies.chaserCount; i++) {
        assert(enemies.chaserEnemies[i].row ==
               initialEnemies.chaserEnemies[i].row);

        assert(enemies.chaserEnemies[i].col ==
               initialEnemies.chaserEnemies[i].col);

        assert(enemies.chaserEnemies[i].elapsedTime == 0.0f);
    }

    assert(!checkEnemyCollision(enemies, mael));
}

int main() {
    testHorizontalMovement();
    testVerticalMovement();

    testMaximumPatrolLimit();
    testMinimumPatrolLimit();

    testWallCollision();
    testMapBoundary();

    testMovementInterval();
    testRemainingTime();
    testLargeDeltaTime();

    testMultiplePatrolEnemies();

    testManhattanDistance();
    testChaserDetection();
    testChaserOutsideRange();

    testChaserHorizontalMovement();
    testChaserVerticalMovement();

    testChaserAxisPriority();
    testChaserAxisTie();
    testChaserAlternativeMovement();
    testChaserBlocked();
    testChaserAtPlayerPosition();
    testChaserMapBoundary();

    testChaserMovementInterval();
    testMultipleChaserEnemies();

    testEnemyPosition();
    testEmptyEnemySystem();
    testPatrolEnemyBlockedByEnemy();
    testChaserAlternativeMovementBlockedByEnemy();
    testEnemySystemUpdate();

    testNoEnemyCollision();
    testPlayerMovesIntoEnemy();
    testPatrolEnemyMovesIntoPlayer();
    testChaserEnemyMovesIntoPlayer();
    testLethalCollisionCausesLifeLoss();
    testLethalCollisionOnLastLife();
    testLethalCollisionStopsEnemyUpdate();

    testEnemiesRespectEnergyStations();

    testEnemyInitialization();
    testInvalidEnemyInitialization();
    testEnemyResetAfterLifeLoss();

    std::cout << "All enemy integration tests passed!\n";

    return 0;
}
