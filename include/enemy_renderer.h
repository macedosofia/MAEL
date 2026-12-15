#ifndef ENEMY_RENDERER_H
#define ENEMY_RENDERER_H

#include "assets.h"
#include "enemy.h"

void drawEnemies(const EnemySystem& enemies,
                 int tileSize, int offsetX, int offsetY, const GameAssets& assets);

#endif
