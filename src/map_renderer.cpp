#include "map_renderer.h"
#include "raylib.h"
#include "assets.h"

namespace {
    Color getCellColor(int cellType) {
        switch(cellType) {
            case 0:
                return Color{45, 48, 58, 255};
            case 1:
                return Color{100, 105, 115, 255};
            case 2:
                return YELLOW;
            case 3:
                return BLUE;
            case 4:
                return GREEN;
            case 5:
                return PURPLE;
            case 6:
                return RED;
            case 7:
                return BLACK;
            case 8:
                return Color{45, 48, 58, 255};
            case 9:
                return BROWN;
            case 10:
                return RED;
            default:
                return MAGENTA;
        }
    }
}


void drawMap(const Map& map, int tileSize, int offsetX, int offsetY, const GameAssets& assets) {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int screenX = offsetX + col * tileSize;
            int screenY = offsetY + row * tileSize;

            // 1. Camada base (chão em toda célula)
            DrawTexture(assets.floor, screenX, screenY, WHITE);

            // 2. Camada de objeto (desenhada por cima do chão)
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
                    DrawTexture(assets.electric, screenX, screenY, WHITE);
                    break;

                case TILE_GAS:
                    DrawTexture(assets.gas, screenX, screenY, WHITE);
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

                default:
                    // Ajuda a identificar visualmente se algum código no .txt ficou sem sprite
                    DrawRectangle(screenX, screenY, tileSize, tileSize, MAGENTA);
                    break;
            }
        }
    }
}



// void drawMap(const Map& map, int tileSize, int offsetX, int offsetY, const GameAssets& assets) {
//     for (int row = 0; row < ROWS; row++) {
//         for (int col = 0; col < COLS; col++) {

//             int cellType = map.cells[row][col];

//             int x = offsetX + col * tileSize;
//             int y = offsetY + row * tileSize;

//             Color color = getCellColor(cellType);

//             DrawRectangle(x, y, tileSize, tileSize, color);
//             DrawRectangleLines(x, y, tileSize, tileSize, DARKGRAY);
//         }
//     }
// }
