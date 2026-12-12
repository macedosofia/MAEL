#ifndef UI_H
#define UI_H

void drawSidePanel(int x, int y,
    int width, int height,
    int levelNumber, const char* levelName, int& energy, int& lives);

void drawLevelCompletedMessage(int x, int y);

void drawEnergyIndicator(int energy, int maxEnergy, int x, int y);

#endif
