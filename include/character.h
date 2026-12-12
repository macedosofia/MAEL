#ifndef CHARACTER_H
#define CHARACTER_H

#include "map.h"

struct Character {
    int row;
    int col;
    int energy;
    int lives;
    int points;
};

bool isValidStartingPosition(const Character& character, const Map& map);

void drawCharacter(const Character& character, int tileSize, int offsetX, int offsetY);

void moveCharacter(Character& character, const Map& map, int deltaRow, int deltaCol);

void updateCharacter(Character& character, const Map& map);

void applyDamage(Character& character, int damage);

void recoverEnergy(Character& character, int qntEnergy, int maxEnergy);

bool processLifeLoss(Character& character, int maxEnergy);

void addPoints(Character& character, int points);

#endif
