#ifndef TOWER_H
#define TOWER_H

#include "character.h"
#include "map.h"
#include "assets.h"

constexpr int MAX_TOWERS = 16;
constexpr int TOWER_RANGE = 2;                 // 2 tiles em cada direção (5x5)
constexpr float TOWER_TRIGGER_TIME = 2.0f;     // segundos no raio até causar dano
constexpr int TOWER_DAMAGE = 10;

struct Tower {
    int row;
    int col;
    int range;
    float timer;   // segundos com o jogador dentro do raio
};

struct TowerSystem {
    Tower towers[MAX_TOWERS];
    int count;
};

// Procura os tiles TILE_TOWER no mapa. Retorna false se houver torres demais.
bool initializeTowers(TowerSystem& system, const Map& map);

void updateTowers(TowerSystem& system, Character& character, float deltaTime);

void drawTowers(const TowerSystem& system, int tileSize, int offsetX, int offsetY, const GameAssets& assets);

#endif
