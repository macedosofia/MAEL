#include "enemy.h"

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

    std::cout << "All enemy tests passed!\n";

    return 0;
}
