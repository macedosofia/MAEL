#include "enemy_renderer.h"

#include "assets.h"
#include "raylib.h"

namespace {
    void drawPatrolEnemy(const PatrolEnemy& enemy,
                         int tileSize, int offsetX, int offsetY, const GameAssets& assets) {
        constexpr int PADDING = 3;

        int x = offsetX + enemy.col * tileSize;
        int y = offsetY + enemy.row * tileSize;

        DrawTexture(assets.patrol, x, y, WHITE);
    }

    void drawChaserEnemy(const ChaserEnemy& enemy,
                         int tileSize, int offsetX, int offsetY, const GameAssets& assets) {
        int x = offsetX + enemy.col * tileSize;
        int y = offsetY + enemy.row * tileSize;

        DrawTexture(assets.chaser, x, y, WHITE);
    }
}

void drawEnemies(const EnemySystem& enemies,
                 int tileSize, int offsetX, int offsetY, const GameAssets& assets) {
    for (int i = 0; i < enemies.patrolCount; i++) {
        drawPatrolEnemy(
            enemies.patrolEnemies[i],
            tileSize, offsetX, offsetY, assets
        );
    }

    for (int i = 0; i < enemies.chaserCount; i++) {
        drawChaserEnemy(
            enemies.chaserEnemies[i],
            tileSize, offsetX, offsetY, assets
        );
    }
}
