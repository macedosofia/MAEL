#ifndef ENEMY_H
#define ENEMY_H

#include "map.h"
#include "character.h"

constexpr int MAX_PATROL_ENEMIES = 10;
constexpr int MAX_CHASER_ENEMIES = 10;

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

struct EnemySystem {
    PatrolEnemy patrolEnemies[MAX_PATROL_ENEMIES];
    ChaserEnemy chaserEnemies[MAX_CHASER_ENEMIES];

    int patrolCount;
    int chaserCount;
};

bool isEnemyAtPosition(const EnemySystem& enemies, int row, int col);

void movePatrolEnemy(PatrolEnemy& enemy, const Map& map,
                     const EnemySystem* enemies = nullptr);

void updatePatrolEnemy(PatrolEnemy& enemy, const Map& map,
                       float deltaTime,
                       const EnemySystem* enemies = nullptr);

int calculateManhattanDistance(int row1, int col1, int row2, int col2);

bool isPlayerInRange(const ChaserEnemy& enemy, int playerRow, int playerCol);

void moveChaserEnemy(ChaserEnemy& enemy, const Map& map,
                     int playerRow, int playerCol,
                     const EnemySystem* enemies = nullptr);

void updateChaserEnemy(ChaserEnemy& enemy, const Map& map,
                       int playerRow, int playerCol,
                       float deltaTime,
                       const EnemySystem* enemies = nullptr);

bool checkEnemyCollision(const EnemySystem& enemies, Character& character);

void updateEnemies(EnemySystem& enemies, const Map& map,
                   Character& character, float deltaTime);

bool initializeEnemies(EnemySystem& enemies, const Map& map,
                       int level, int playerRow, int playerCol);

#endif
