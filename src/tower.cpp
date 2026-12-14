#include "tower.h"

#include "raylib.h"

#include <cstdlib>

bool initializeTowers(TowerSystem& system, const Map& map) {
    system.count = 0;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (map.cells[row][col] != TILE_TOWER) {
                continue;
            }

            if (system.count >= MAX_TOWERS) {
                return false;
            }

            system.towers[system.count] = Tower{row, col, TOWER_RANGE, 0.0f};
            system.count++;
        }
    }

    return true;
}

void updateTowers(TowerSystem& system, Character& character, float deltaTime) {
    for (int i = 0; i < system.count; i++) {
        Tower& tower = system.towers[i];

        bool inRange =
            std::abs(character.row - tower.row) <= tower.range &&
            std::abs(character.col - tower.col) <= tower.range;

        if (inRange) {
            tower.timer += deltaTime;

            if (tower.timer >= TOWER_TRIGGER_TIME) {
                applyDamage(character, TOWER_DAMAGE);
                tower.timer = 0.0f;
            }
        } else {
            tower.timer = 0.0f;
        }
    }
}

void drawTowers(const TowerSystem& system, int tileSize, int offsetX, int offsetY) {
    for (int i = 0; i < system.count; i++) {
        const Tower& tower = system.towers[i];

        // área de alcance
        int rangeX = offsetX + (tower.col - tower.range) * tileSize;
        int rangeY = offsetY + (tower.row - tower.range) * tileSize;
        int rangeSize = (tower.range * 2 + 1) * tileSize;
        DrawRectangle(rangeX, rangeY, rangeSize, rangeSize, Fade(RED, 0.15f));
        DrawRectangleLines(rangeX, rangeY, rangeSize, rangeSize, Fade(RED, 0.5f));

        // a torre
        int x = offsetX + tower.col * tileSize;
        int y = offsetY + tower.row * tileSize;
        DrawRectangle(x, y, tileSize, tileSize, ORANGE);
        DrawRectangleLines(x, y, tileSize, tileSize, DARKGRAY);

        // barra de carga do timer
        if (tower.timer > 0.0f) {
            float progress = tower.timer / TOWER_TRIGGER_TIME;
            DrawRectangle(x, y - 5, (int)(tileSize * progress), 3, YELLOW);
        }
    }
}
