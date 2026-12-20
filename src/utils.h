#ifndef UTILS_H
#define UTILS_H

#include "common.h"

int readInt();
void askMode(int &mode);
void displayMenu();
void loadTextFile(const char *filename, char *buffer);
void getMessage(char *message, bool fromFile);
void saveTextFile(const char *filename, const char *text);
bool okToWrite(const char *path);
void askSave(const char *text, const char *defaultFile);
void appendToLog(const char *entry);
bool isAlphaKey(const char *key);

#endif
