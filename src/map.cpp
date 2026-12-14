#include "map.h"

#include <fstream>
#include <string>

bool loadMap(const char* filePath, Map& map) {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    for (int row = 0; row < ROWS; row++) {
        if (!std::getline(file, line)) {
            return false;
        }

        if (line.length() != COLS) {
            return false;
        }

        for (int col = 0; col < COLS; col++) {
            char character = line[col];

            if (character >= '0' && character <= '9') {
                map.cells[row][col] = character - '0';
            }
            else if (character >= 'a' && character <= 'z') {
                map.cells[row][col] = 10 + (character - 'a');
            }
            else {
                return false;
            }
        }
    }

    if (std::getline(file, line)) {
        return false;
    }

    bool hasExit = false;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (map.cells[row][col] == TILE_EXIT) {
                hasExit = true;
            }
        }
    }

    if (!hasExit) {
        return false;
    }

    return true;
}

bool isInsideMap(int row, int col) {
    return row >= 0 && row < ROWS &&
           col >= 0 && col < COLS;
}

bool isWalkable(const Map& map, int row, int col) {
    if (!isInsideMap(row, col)) {
        return false;
    }

    return map.cells[row][col] != TILE_WALL && map.cells[row][col] != TILE_STATION && map.cells[row][col] != TILE_OFF_STATION && map.cells[row][col] != TILE_BUTTON && map.cells[row][col] != TILE_CLOSE_DOOR && map.cells[row][col] != TILE_TOWER;
}

bool isExit(const Map& map, int row, int col) {
    if (!isInsideMap(row, col)) {
        return false;
    }

    return map.cells[row][col] == TILE_EXIT;
}

bool isEletricCamp(const Map& map, int row, int col){
    if(!isInsideMap(row, col)){
        return false;
    }

    return map.cells[row][col] == TILE_ELETRIC;
}

bool isGasLeak(const Map& map, int row, int col){
    if(!isInsideMap(row, col)){
        return false;
    }

    return map.cells[row][col] == TILE_GAS;
}

//usar a coordenada que o interaction usar
bool isRecoveryStation(const Map& map, int row, int col){
    if(!isInsideMap(row, col)){
        return false;
    }

    return map.cells[row][col] == TILE_STATION;
}

//usar a coordenada que o interaction usar
bool isButton(const Map& map, int row, int col){
    if(!isInsideMap(row, col)){
        return false;
    }

    return map.cells[row][col] == TILE_BUTTON;
}

void openDoor(Map& map, int row, int col){
    for(int i = 0; i < map.totalLinks; i++){
        if(map.links[i].col_btn == col && map.links[i].row_btn == row){
            map.cells[map.links[i].row_door][map.links[i].col_door] = TILE_OPEN_DOOR;
        }
    }
}
