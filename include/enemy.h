#ifndef ENEMY_H
#define ENEMY_H

#include "map.h"

enum class PatrolAxis {
    Horizontal,
    Vertical
};

struct PatrolEnemy {
    int row;
    int col;

    PatrolAxis axis;
    int direction;

    int minLimit;
    int maxLimit;

    float moveInterval;
    float elapsedTime;
};

struct ChaserEnemy {
    int row;
    int col;

    int detectionRange;

    float moveInterval;
    float elapsedTime;
};

void movePatrolEnemy(PatrolEnemy& enemy, const Map& map);

void updatePatrolEnemy(PatrolEnemy& enemy, const Map& map, float deltaTime);

int calculateManhattanDistance(int row1, int col1, int row2, int col2);

bool isPlayerInRange(const ChaserEnemy& enemy, int playerRow, int playerCol);

void moveChaserEnemy(ChaserEnemy& enemy, const Map& map, int playerRow, int playerCol);

void updateChaserEnemy(ChaserEnemy& enemy, const Map& map, int playerRow, int playerCol, float deltaTime);

#endif
