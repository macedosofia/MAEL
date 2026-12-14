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

void movePatrolEnemy(PatrolEnemy& enemy, const Map& map);

void updatePatrolEnemy(PatrolEnemy& enemy, const Map& map, float deltaTime);

#endif
