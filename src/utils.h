#ifndef UTILS_H
#define UTILS_H

#include "common.h"

void askMode(int &mode);
void displayMenu();
void loadTextFile(const char *filename, char *buffer);
void saveTextFile(const char *filename, const char *text);
void appendToLog(const char *entry);
bool isAlphaKey(const char *key);

#endif