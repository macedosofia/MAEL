#ifndef CHARACTER_H
#define CHARACTER_H

#include "map.h"

struct Character {
    int row;
    int col;
    int energy;
    int lives;
    int points;
    char direction;
};

bool isValidStartingPosition(const Character& character, const Map& map);

void drawCharacter(const Character& character, int tileSize, int offsetX, int offsetY);

void moveCharacter(Character& character, const Map& map, int deltaRow, int deltaCol, char direction);

void updateCharacter(Character& character, const Map& map, bool& moved);

void zeroEnergy(Character& character, const Map& map, int col, int row);

#endif
