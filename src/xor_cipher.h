#ifndef XOR_CIPHER_H
#define XOR_CIPHER_H

void xorEncrypt(const char *message, const char *key, char *hexOutput);
void xorDecrypt(const char *hexText, const char *key, char *result);

#endif
