#ifndef VIGENERE_H
#define VIGENERE_H

#include "common.h"

void vigenereTransform(char *text, char *key, bool encrypt);
void vigenereRounds(char *text, char *key, int rounds, bool encrypt);

#endif
