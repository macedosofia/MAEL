#pragma once
#include "raylib.h"

struct GameAssets {
    Texture2D floor;
    Texture2D wall;
    Texture2D electric;
    Texture2D electric_weak;
    Texture2D onStation;
    Texture2D offStation;
    Texture2D button;
    Texture2D doorClosed;
    Texture2D exit;
    Texture2D player;
    Texture2D gas;
    Texture2D gas_off;
    Texture2D tower;
    Texture2D patrol;
    Texture2D chaser;
    Texture2D doctor;
};

bool loadGameAssets(GameAssets& assets);

void unloadGameAssets(GameAssets& assets);
