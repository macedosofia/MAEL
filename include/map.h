#ifndef MAP_H
#define MAP_H

const int ROWS = 30;
const int COLS = 30;
const int BUTTONS = 30;

// 0 - 9
// a - z   a = 10 z = 35
constexpr int TILE_EMPTY = 0;
constexpr int TILE_WALL = 1;
constexpr int TILE_ELETRIC = 2;
constexpr int TILE_STATION = 3;
constexpr int TILE_EXIT = 4;
constexpr int TILE_BUTTON = 5;
constexpr int TILE_OFF_STATION = 6;
constexpr int TILE_CLOSE_DOOR = 7;
constexpr int TILE_OPEN_DOOR = 8;
constexpr int TILE_GAS = 9;
constexpr int TILE_TOWER = 10;

struct LinkBtnDoor{
    int row_btn, col_btn;
    int row_door, col_door;
    bool isOpen;
};

struct Map {
    int cells[ROWS][COLS];
    LinkBtnDoor links[BUTTONS];
    int totalLinks;
};

bool loadMap(const char* filePath, Map& map);

bool isInsideMap(int row, int col);

bool isWalkable(const Map& map, int row, int col);

bool isExit(const Map& map, int row, int col);

bool isEletricCamp(const Map& map, int row, int col);

bool isGasLeak(const Map& map, int row, int col);

bool isRecoveryStation(const Map& map, int row, int col);

bool isButton(const Map& map, int row, int col);

void openDoor(Map& map, int row, int col);

#endif
