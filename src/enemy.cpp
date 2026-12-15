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

namespace {
    bool isValidEnemySpawn(const EnemySystem& enemies,
                           const Map& map,
                           int row, int col,
                           int playerRow, int playerCol) {
        if (!isInsideMap(row, col)) {
            return false;
        }

        if (map.cells[row][col] != TILE_EMPTY) {
            return false;
        }

        if (row == playerRow && col == playerCol) {
            return false;
        }

        return !isEnemyAtPosition(enemies, row, col);
    }

    bool addPatrolEnemy(EnemySystem& enemies, const Map& map,
                        const PatrolEnemy& enemy,
                        int playerRow, int playerCol) {
        if (enemies.patrolCount >= MAX_PATROL_ENEMIES) {
            return false;
        }

        if (!isValidEnemySpawn(enemies, map,
                               enemy.row, enemy.col,
                               playerRow, playerCol)) {
            return false;
        }

        int position;
        int axisLimit;

        if (enemy.axis == PatrolAxis::Horizontal) {
            position = enemy.col;
            axisLimit = COLS;
        } else {
            position = enemy.row;
            axisLimit = ROWS;
        }

        if (enemy.minLimit < 0 ||
            enemy.maxLimit >= axisLimit ||
            enemy.minLimit >= enemy.maxLimit ||
            position < enemy.minLimit ||
            position > enemy.maxLimit) {
            return false;
        }

        if (enemy.direction != 1 && enemy.direction != -1) {
            return false;
        }

        if (enemy.moveInterval <= 0.0f) {
            return false;
        }

        enemies.patrolEnemies[enemies.patrolCount] = enemy;
        enemies.patrolCount++;

        return true;
    }

    bool addChaserEnemy(EnemySystem& enemies, const Map& map,
                        const ChaserEnemy& enemy,
                        int playerRow, int playerCol) {
        if (enemies.chaserCount >= MAX_CHASER_ENEMIES) {
            return false;
        }

        if (!isValidEnemySpawn(enemies, map,
                               enemy.row, enemy.col,
                               playerRow, playerCol)) {
            return false;
        }

        if (enemy.detectionRange <= 0 ||
            enemy.moveInterval <= 0.0f) {
            return false;
        }

        enemies.chaserEnemies[enemies.chaserCount] = enemy;
        enemies.chaserCount++;

        return true;
    }
}

bool initializeEnemies(EnemySystem& enemies, const Map& map,
                       int level, int playerRow, int playerCol) {
    constexpr float PATROL_MOVE_INTERVAL = 0.5f;
    constexpr float CHASER_MOVE_INTERVAL = 0.4f;
    constexpr int CHASER_DETECTION_RANGE = 5;

    EnemySystem initialEnemies{};

    if (level == 1) {
        enemies = initialEnemies;
        return true;
    }

    if (level == 2) {
        if (!addPatrolEnemy(
                initialEnemies, map,
                {8, 1, PatrolAxis::Horizontal, 1,
                 1, 8, PATROL_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addPatrolEnemy(
                initialEnemies, map,
                {14, 9, PatrolAxis::Vertical, 1,
                 14, 17, PATROL_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addPatrolEnemy(
                initialEnemies, map,
                {5, 9, PatrolAxis::Horizontal, 1,
                 9, 19, PATROL_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }
    } else if (level == 3) {
        if (!addPatrolEnemy(
                initialEnemies, map,
                {26, 14, PatrolAxis::Horizontal, 1,
                 14, 28, PATROL_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addPatrolEnemy(
                initialEnemies, map,
                {20, 1, PatrolAxis::Horizontal, 1,
                 1, 13, PATROL_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addChaserEnemy(
                initialEnemies, map,
                {20, 25, CHASER_DETECTION_RANGE,
                 CHASER_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addChaserEnemy(
                initialEnemies, map,
                {14, 18, CHASER_DETECTION_RANGE,
                 CHASER_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addChaserEnemy(
                initialEnemies, map,
                {3, 7, CHASER_DETECTION_RANGE,
                 CHASER_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }

        if (!addChaserEnemy(
                initialEnemies, map,
                {4, 27, CHASER_DETECTION_RANGE,
                 CHASER_MOVE_INTERVAL, 0.0f},
                playerRow, playerCol)) {
            return false;
        }
    } else {
        return false;
    }

    enemies = initialEnemies;

    return true;
}
