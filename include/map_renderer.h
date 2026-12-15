#ifndef MAP_RENDERER_H
#define MAP_RENDERER_H

#include "assets.h"
#include "map.h"

void drawMap(const Map& map, int tileSize, int offsetX, int offsetY, const GameAssets& assets, bool par);

#endif
