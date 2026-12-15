#include "map_renderer.h"
#include "raylib.h"
#include "assets.h"

void drawMap(const Map& map, int tileSize, int offsetX, int offsetY, const GameAssets& assets, bool par) {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int screenX = offsetX + col * tileSize;
            int screenY = offsetY + row * tileSize;

            DrawTexture(assets.floor, screenX, screenY, WHITE);

            switch (map.cells[row][col]) {
                case TILE_EMPTY:
                    DrawTexture(assets.floor, screenX, screenY, WHITE);
                    break;

                case TILE_STATION:
                    DrawTexture(assets.onStation, screenX, screenY, WHITE);
                    break;

                case TILE_OFF_STATION:
                    DrawTexture(assets.offStation, screenX, screenY, WHITE);
                    break;

                case TILE_WALL:
                    DrawTexture(assets.wall, screenX, screenY, WHITE);
                    break;

                case TILE_ELETRIC:
                    if(par){
                        DrawTexture(assets.electric, screenX, screenY, WHITE);
                    }else{
                        DrawTexture(assets.electric_weak, screenX, screenY, WHITE);
                    }
                    break;

                case TILE_GAS:
                    if(par){
                        DrawTexture(assets.gas, screenX, screenY, WHITE);
                    }else{
                        DrawTexture(assets.gas_off, screenX, screenY, WHITE);
                    }
                    break;

                case TILE_EXIT:
                    DrawTexture(assets.exit, screenX, screenY, WHITE);
                    break;

                case TILE_BUTTON:
                    DrawTexture(assets.button, screenX, screenY, WHITE);
                    break;

                case TILE_CLOSE_DOOR:
                    DrawTexture(assets.doorClosed, screenX, screenY, WHITE);
                    break;

                case TILE_OPEN_DOOR:
                    DrawTexture(assets.floor, screenX, screenY, WHITE);
                    break;

                // default:
                //     DrawRectangle(screenX, screenY, tileSize, tileSize, MAGENTA);
                //     break;
            }
        }
    }
}
