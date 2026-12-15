#ifndef UI_H
#define UI_H

void drawSidePanel(int x, int y,
                   int width, int height,
                   int levelNumber, const char* levelName);

void drawLevelCompletedMessage(int x, int y);

void drawEnergyIndicator(int energy, int maxEnergy, int x, int y);

void drawLivesIndicator(int lives, int x, int y);

void drawGameOverMessage(int x, int y);

void drawPointsIndicator(int points, int x, int y);

void drawVictoryMessage(int x, int y);

#endif
