#include "enemy.h"

#include <cmath>
#include <cstdlib>

namespace {
    bool isMoveReady(float& elapsedTime, float moveInterval, float deltaTime) {
        if (deltaTime <= 0.0f || moveInterval <= 0.0f) {
            return false;
        }

        elapsedTime += deltaTime;

        if (elapsedTime < moveInterval) {
            return false;
        }

        elapsedTime = std::fmod(elapsedTime, moveInterval);

        return true;
    }

    bool tryMoveChaser(ChaserEnemy& enemy, const Map& map, int deltaRow, int deltaCol) {
        if (deltaRow == 0 && deltaCol == 0) {
            return false;
        }

        int nextRow = enemy.row + deltaRow;
        int nextCol = enemy.col + deltaCol;

        if (!isWalkable(map, nextRow, nextCol)) {
            return false;
        }

        enemy.row = nextRow;
        enemy.col = nextCol;

        return true;
    }
}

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
    if (isMoveReady(enemy.elapsedTime, enemy.moveInterval, deltaTime)) {
        movePatrolEnemy(enemy, map);
    }
}

int calculateManhattanDistance(int row1, int col1, int row2, int col2) {
    return std::abs(row1 - row2) + std::abs(col1 - col2);
}

bool isPlayerInRange(const ChaserEnemy& enemy, int playerRow, int playerCol) {
    int distance = calculateManhattanDistance(
        enemy.row, enemy.col,
        playerRow, playerCol
    );

    return distance <= enemy.detectionRange;
}

void moveChaserEnemy(ChaserEnemy& enemy, const Map& map, int playerRow, int playerCol) {
    if (!isPlayerInRange(enemy, playerRow, playerCol)) {
        return;
    }

    int rowDifference = playerRow - enemy.row;
    int colDifference = playerCol - enemy.col;

    int deltaRow = 0;
    int deltaCol = 0;

    if (rowDifference > 0) {
        deltaRow = 1;
    } else if (rowDifference < 0) {
        deltaRow = -1;
    }

    if (colDifference > 0) {
        deltaCol = 1;
    } else if (colDifference < 0) {
        deltaCol = -1;
    }

    if (std::abs(colDifference) >= std::abs(rowDifference)) {
        if (!tryMoveChaser(enemy, map, 0, deltaCol)) {
            tryMoveChaser(enemy, map, deltaRow, 0);
        }
    } else {
        if (!tryMoveChaser(enemy, map, deltaRow, 0)) {
            tryMoveChaser(enemy, map, 0, deltaCol);
        }
    }
}

void updateChaserEnemy(ChaserEnemy& enemy, const Map& map, int playerRow, int playerCol, float deltaTime) {
    if (isMoveReady(enemy.elapsedTime, enemy.moveInterval, deltaTime)) {
        moveChaserEnemy(enemy, map, playerRow, playerCol);
    }
}
