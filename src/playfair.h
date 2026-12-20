#ifndef PLAYFAIR_H
#define PLAYFAIR_H

#include "common.h"

void buildPlayfairGrid(const char *keyword, char grid[GRID_SIZE][GRID_SIZE]);
void displayPlayfairGrid(const char grid[GRID_SIZE][GRID_SIZE]);
void cleanPlayfairText(const char *source, char *result);
void preparePlayfairText(const char *source, char *result);
void findGridPosition(const char grid[GRID_SIZE][GRID_SIZE], char letter, int &row, int &col);
void playfairTransform(char *text, const char grid[GRID_SIZE][GRID_SIZE], bool encrypt);

#endif
