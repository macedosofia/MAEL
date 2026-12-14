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

    bool canEnemyMove(const Map& map, int row, int col, const EnemySystem* enemies) {
        if (!isWalkable(map, row, col)) {
            return false;
        }

        if (enemies != nullptr && isEnemyAtPosition(*enemies, row, col)) {
            return false;
        }

        return true;
    }

    bool tryMoveChaser(ChaserEnemy& enemy, const Map& map,
                       int deltaRow, int deltaCol,
                       const EnemySystem* enemies) {
        if (deltaRow == 0 && deltaCol == 0) {
            return false;
        }

        int nextRow = enemy.row + deltaRow;
        int nextCol = enemy.col + deltaCol;

        if (!canEnemyMove(map, nextRow, nextCol, enemies)) {
            return false;
        }

        enemy.row = nextRow;
        enemy.col = nextCol;

        return true;
    }
}

bool isEnemyAtPosition(const EnemySystem& enemies, int row, int col) {
    for (int i = 0; i < enemies.patrolCount; i++) {
        if (enemies.patrolEnemies[i].row == row &&
            enemies.patrolEnemies[i].col == col) {
            return true;
        }
    }

    for (int i = 0; i < enemies.chaserCount; i++) {
        if (enemies.chaserEnemies[i].row == row &&
            enemies.chaserEnemies[i].col == col) {
            return true;
        }
    }

    return false;
}

void movePatrolEnemy(PatrolEnemy& enemy, const Map& map, const EnemySystem* enemies) {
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
        !canEnemyMove(map, nextRow, nextCol, enemies)) {

        enemy.direction = -enemy.direction;
        return;
    }

    enemy.row = nextRow;
    enemy.col = nextCol;
}

void updatePatrolEnemy(PatrolEnemy& enemy, const Map& map,
                       float deltaTime,
                       const EnemySystem* enemies) {
    if (isMoveReady(enemy.elapsedTime, enemy.moveInterval, deltaTime)) {
        movePatrolEnemy(enemy, map, enemies);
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

void moveChaserEnemy(ChaserEnemy& enemy, const Map& map,
                     int playerRow, int playerCol,
                     const EnemySystem* enemies) {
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
        if (!tryMoveChaser(enemy, map, 0, deltaCol, enemies)) {
            tryMoveChaser(enemy, map, deltaRow, 0, enemies);
        }
    } else {
        if (!tryMoveChaser(enemy, map, deltaRow, 0, enemies)) {
            tryMoveChaser(enemy, map, 0, deltaCol, enemies);
        }
    }
}

void updateChaserEnemy(ChaserEnemy& enemy, const Map& map,
                       int playerRow, int playerCol,
                       float deltaTime,
                       const EnemySystem* enemies) {
    if (isMoveReady(enemy.elapsedTime, enemy.moveInterval, deltaTime)) {
        moveChaserEnemy(enemy, map, playerRow, playerCol, enemies);
    }
}

bool checkEnemyCollision(const EnemySystem& enemies, Character& character) {
    if (character.energy <= 0 || character.lives <= 0) {
        return false;
    }

    if (!isEnemyAtPosition(enemies, character.row, character.col)) {
        return false;
    }

    applyDamage(character, character.energy);

    return true;
}

void updateEnemies(EnemySystem& enemies, const Map& map,
                   Character& character, float deltaTime) {
    if (character.energy <= 0 || character.lives <= 0) {
        return;
    }

    if (checkEnemyCollision(enemies, character)) {
        return;
    }

    for (int i = 0; i < enemies.patrolCount; i++) {
        updatePatrolEnemy(
            enemies.patrolEnemies[i],
            map,
            deltaTime,
            &enemies
        );

        if (checkEnemyCollision(enemies, character)) {
            return;
        }
    }

    for (int i = 0; i < enemies.chaserCount; i++) {
        updateChaserEnemy(
            enemies.chaserEnemies[i],
            map,
            character.row,
            character.col,
            deltaTime,
            &enemies
        );

        if (checkEnemyCollision(enemies, character)) {
            return;
        }
    }
}
