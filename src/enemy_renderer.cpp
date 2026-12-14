#include "enemy_renderer.h"

#include "raylib.h"

namespace {
    void drawPatrolEnemy(const PatrolEnemy& enemy,
                         int tileSize, int offsetX, int offsetY) {
        constexpr int PADDING = 3;

        int x = offsetX + enemy.col * tileSize;
        int y = offsetY + enemy.row * tileSize;

        DrawRectangle(
            x + PADDING,
            y + PADDING,
            tileSize - 2 * PADDING,
            tileSize - 2 * PADDING,
            ORANGE
        );
    }

    void drawChaserEnemy(const ChaserEnemy& enemy,
                         int tileSize, int offsetX, int offsetY) {
        int centerX = offsetX + enemy.col * tileSize + tileSize / 2;
        int centerY = offsetY + enemy.row * tileSize + tileSize / 2;

        float radius = tileSize * 0.4f;

        DrawCircle(
            centerX,
            centerY,
            radius,
            MAGENTA
        );
    }
}

void drawEnemies(const EnemySystem& enemies,
                 int tileSize, int offsetX, int offsetY) {
    for (int i = 0; i < enemies.patrolCount; i++) {
        drawPatrolEnemy(
            enemies.patrolEnemies[i],
            tileSize, offsetX, offsetY
        );
    }

    for (int i = 0; i < enemies.chaserCount; i++) {
        drawChaserEnemy(
            enemies.chaserEnemies[i],
            tileSize, offsetX, offsetY
        );
    }
}
