#include <cassert>
#include <iostream>

#include "character.h"

void testAddPoints() {
    Character mael{1, 1, 100, 3, 50};

    addPoints(mael, 100);

    assert(mael.points == 150);
    assert(mael.energy == 100);
    assert(mael.lives == 3);

    std::cout << "Teste de adição de pontos aprovado!" << std::endl;
}

void testNegativePoints() {
    Character mael{1, 1, 100, 3, 50};

    addPoints(mael, -30);

    assert(mael.points == 50);

    std::cout << "Teste de pontos negativos aprovado!" << std::endl;
}

void testZeroPoints() {
    Character mael{1, 1, 100, 3, 50};

    addPoints(mael, 0);

    assert(mael.points == 50);

    std::cout << "Teste de pontuação zero aprovado!" << std::endl;
}

void testPointsAfterLifeLoss() {
    Character mael{1, 1, 0, 3, 150};

    processLifeLoss(mael, 100);

    assert(mael.points == 150);
    assert(mael.lives == 2);
    assert(mael.energy == 100);

    std::cout << "Teste de preservação dos pontos aprovado!" << std::endl;
}

int main() {
    testAddPoints();
    testNegativePoints();
    testZeroPoints();
    testPointsAfterLifeLoss();

    return 0;
}
