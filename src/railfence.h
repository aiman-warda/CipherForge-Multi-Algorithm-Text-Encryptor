#ifndef RAILFENCE_H
#define RAILFENCE_H

#include "common.h"

int railOf(int position, int rails);
void railFenceEncrypt(const char *input, char *output, int rails);
void railFenceDecrypt(const char *input, char *output, int rails);

#endif