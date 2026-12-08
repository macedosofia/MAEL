#include <cassert>
#include <iostream>

#include "character.h"

void testLifeLoss() {
    Character mael{1, 1, 0, 3, 0};

    bool lostLife = processLifeLoss(mael, 100);

    assert(lostLife == true);
    assert(mael.lives == 2);
    assert(mael.energy == 100);

    std::cout << "Teste de perda de vida aprovado!" << std::endl;
}

void testLastLifeLoss() {
    Character mael{1, 1, 0, 1, 100};

    bool lostLife = processLifeLoss(mael, 100);

    assert(lostLife == true);
    assert(mael.lives == 0);
    assert(mael.energy == 0);
    assert(mael.points == 100);

    std::cout << "Teste da última vida aprovado!" << std::endl;
}

void testNoDuplicateLifeLoss() {
    Character mael{1, 1, 0, 1, 100};

    processLifeLoss(mael, 100);

    bool lostLifeAgain = processLifeLoss(mael, 100);

    assert(lostLifeAgain == false);
    assert(mael.lives == 0);
    assert(mael.energy == 0);

    std::cout << "Teste de perda duplicada aprovado!" << std::endl;
}

void testNoLifeLossWithEnergy() {
    Character mael{1, 1, 50, 3, 100};

    bool lostLife = processLifeLoss(mael, 100);

    assert(lostLife == false);
    assert(mael.lives == 3);
    assert(mael.energy == 50);
    assert(mael.points == 100);

    std::cout << "Teste de energia restante aprovado!" << std::endl;
}

void testInvalidMaxEnergy() {
    Character mael{1, 1, 0, 3, 100};

    bool lostLife = processLifeLoss(mael, 0);

    assert(lostLife == false);
    assert(mael.lives == 3);
    assert(mael.energy == 0);
    assert(mael.points == 100);

    std::cout << "Teste de energia máxima inválida aprovado!" << std::endl;
}

int main() {
    testLifeLoss();
    testLastLifeLoss();
    testNoDuplicateLifeLoss();
    testNoLifeLossWithEnergy();
    testInvalidMaxEnergy();

    return 0;
}
