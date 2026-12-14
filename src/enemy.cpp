#include "enemy.h"

 #include <cmath>

void movePatrolEnemy(PatrolEnemy& enemy, const Map& map) {
    int nextRow = enemy.row;
    int nextCol = enemy.col;

    if (enemy.axis == PatrolAxis::Horizontal) {
        nextCol += enemy.direction;
    } else {
        nextRow += enemy.direction;
    }

    int nextPosition;

    if (enemy.axis == PatrolAxis::Horizontal) {
        nextPosition = nextCol;
    } else {
        nextPosition = nextRow;
    }

    if (nextPosition < enemy.minLimit ||
        nextPosition > enemy.maxLimit ||
        !isWalkable(map, nextRow, nextCol)) {

        enemy.direction = -enemy.direction;
        return;
    }

    enemy.row = nextRow;
    enemy.col = nextCol;
}

void updatePatrolEnemy(PatrolEnemy& enemy, const Map& map, float deltaTime) {
    if (deltaTime <= 0.0f || enemy.moveInterval <= 0.0f) {
        return;
    }

    enemy.elapsedTime += deltaTime;

    if (enemy.elapsedTime >= enemy.moveInterval) {
        enemy.elapsedTime = std::fmod(
            enemy.elapsedTime,
            enemy.moveInterval
        );

        movePatrolEnemy(enemy, map);
    }
}
