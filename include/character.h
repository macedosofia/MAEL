#ifndef CHARACTER_H
#define CHARACTER_H

#include "assets.h"
#include "map.h"

struct Character {
    int row;
    int col;
    int energy;
    int lives;
    int points;
    char direction;
    char status; // n = normal c = confused
};

bool isValidStartingPosition(const Character& character, const Map& map);

void drawCharacter(const Character& character, int tileSize, int offsetX, int offsetY, const GameAssets& assets);

void moveCharacter(Character& character, const Map& map, int deltaRow, int deltaCol, char direction);

void updateCharacter(Character& character, Map& map, bool& moved);

void applyDamage(Character& character, int damage);

void applyConfusion(Character& character);

void recoverEnergy(Character& character, int qntEnergy, int maxEnergy);

bool processLifeLoss(Character& character, int maxEnergy);

void addPoints(Character& character, int points);

void interact(Map& map, Character& character);

#endif
