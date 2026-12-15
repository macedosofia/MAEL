#include "character.h"
#include "assets.h"
#include "raylib.h"

bool isValidStartingPosition(const Character& character, const Map& map) {
    if (!isInsideMap(character.row, character.col)) {
        return false;
    }

    return map.cells[character.row][character.col] == TILE_EMPTY;
}

void drawCharacter(const Character& character, int tileSize, int offsetX, int offsetY, const GameAssets& assets) {
    float rotation = 0.0f;
    switch (character.direction) { 
        case 'd': rotation = 0.0f;  break;
        case 's': rotation = 90.0f; break;
        case 'a': rotation = 180.0f; break;
        case 'w': rotation = 270.0f;   break;
    }
    float halfTile = tileSize / 2.0f;
    Rectangle source = {
        0.0f,
        0.0f,
        static_cast<float>(assets.player.width),
        static_cast<float>(assets.player.height)
    };
    Rectangle dest = {
        offsetX + character.col * tileSize + halfTile,
        offsetY + character.row * tileSize + halfTile,
        static_cast<float>(tileSize),
        static_cast<float>(tileSize)
    };

    Vector2 origin = { halfTile, halfTile };

    DrawTexturePro(assets.player, source, dest, origin, rotation, WHITE);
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

void updateCharacter(Character& character, Map& map, bool& moved) {
    int previousRow = character.row;
    int previousCol = character.col;

    if(character.status == 'n'){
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
        else if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_Z)) {
            interact(map, character);
        }
    }
    else if(character.status == 'c'){
        if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
            moveCharacter(character, map, 1, 0, 's');
        }
        else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
            moveCharacter(character, map, -1, 0, 'w');
        }
        else if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
            moveCharacter(character, map, 0, 1, 'd');
        }
        else if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
            moveCharacter(character, map, 0, -1, 'a');
        }
        else if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_Z)) {
            interact(map, character);
        }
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

void applyConfusion(Character& character){
    character.status = 'c';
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

void interact(Map& map, Character& character){
    int row = character.row;
    int col = character.col;
    switch(character.direction){
        case 'w':
        row -= 1;
        break;
        case 's':
        row += 1;
        break;
        case 'a':
        col -= 1;
        break;
        case 'd':
        col += 1;
        break;
    }

    if(isRecoveryStation(map, row, col)){
        recoverEnergy(character, 50, 100);
        map.cells[row][col] = TILE_OFF_STATION;
    }
    else if(isButton(map, row, col)){
        openDoor(map, row, col);
    }

}
