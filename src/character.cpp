#include "character.h"
#include "raylib.h"

bool isValidStartingPosition(const Character& character, const Map& map) {
    if (!isInsideMap(character.row, character.col)) {
        return false;
    }

    return map.cells[character.row][character.col] == TILE_EMPTY;
}

void drawCharacter(const Character& character, int tileSize, int offsetX, int offsetY) {
    const int padding = tileSize / 5;

    const int x = offsetX + character.col * tileSize + padding;
    const int y = offsetY + character.row * tileSize + padding;

    const int size = tileSize - 2 * padding;

    DrawRectangle(x, y, size, size, SKYBLUE);
}

void moveCharacter(Character& character, const Map& map,
                   int deltaRow, int deltaCol, char direction) {
    int newRow = character.row + deltaRow;
    int newCol = character.col + deltaCol;

    character.direction = direction;

    if (!isWalkable(map, newRow, newCol)) {
        return;
    }

    character.row = newRow;
    character.col = newCol;
}

void updateCharacter(Character& character, const Map& map, bool& moved) {
    int previousRow = character.row;
    int previousCol = character.col;

    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        moveCharacter(character, map, -1, 0, 'w');
    }
    else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        moveCharacter(character, map, 1, 0, 's');
    }
    else if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
        moveCharacter(character, map, 0, -1, 'a');
    }
    else if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
        moveCharacter(character, map, 0, 1, 'd');
    }

    moved = character.row != previousRow || character.col != previousCol;
}

void applyDamage(Character& character, int damage) {
    if (damage <= 0) {
        return;
    }

    if (damage >= character.energy) {
        character.energy = 0;
    } else {
        character.energy -= damage;
    }
}

void recoverEnergy(Character& character, int qntEnergy, int maxEnergy) {
    if (qntEnergy <= 0 || maxEnergy <= 0) {
        return;
    }

    if (character.energy >= maxEnergy) {
        return;
    }

    if (qntEnergy >= maxEnergy - character.energy) {
        character.energy = maxEnergy;
    } else {
        character.energy += qntEnergy;
    }
}

bool processLifeLoss(Character& character, int maxEnergy) {
    if (character.energy > 0 || character.lives <= 0 || maxEnergy <= 0) {
        return false;
    }

    character.lives -= 1;

    if (character.lives > 0) {
        character.energy = maxEnergy;
    }

    return true;
}

void addPoints(Character& character, int points) {
    if (points <= 0) {
        return;
    }

    character.points += points;
}
