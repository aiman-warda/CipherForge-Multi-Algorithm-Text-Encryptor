#include "xor_cipher.h"
#include "common.h"
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

// ----------------------------------------------------------
// Function: xorEncrypt
// Purpose: Encrypt a character array using XOR and save the result in hex format.
// ----------------------------------------------------------
void xorEncrypt(const char *message, const char *key, char *hexOutput)
{
    int keyLength = strlen(key);
    if (keyLength == 0)
    {
        hexOutput[0] = '\0';
        return;
    }

    char *outPtr = hexOutput;
    const char *msgPtr = message;
    int keyIndex = 0;

    while (*msgPtr != '\0')
    {
        int value = (unsigned char)(*msgPtr) ^ (unsigned char)key[keyIndex];
        sprintf(outPtr, "%02X", value);
        outPtr += 2;
        ++msgPtr;

        ++keyIndex;
        if (keyIndex >= keyLength)
        {
            keyIndex = 0;
        }
    }

    *outPtr = '\0';
}

// ----------------------------------------------------------
// Function: xorDecrypt
// Purpose: Convert hex data back to characters by XORing with the key.
// ----------------------------------------------------------
void xorDecrypt(const char *hexText, const char *key, char *result)
{
    int keyLength = strlen(key);
    if (keyLength == 0)
    {
        result[0] = '\0';
        return;
    }

    int index = 0;
    int i = 0;

    // Stop at the first pair that is not two hex digits (line breaks, spaces, typos)
    while (isxdigit((unsigned char)hexText[i]) && isxdigit((unsigned char)hexText[i + 1]))
    {
        char pair[3];
        pair[0] = hexText[i];
        pair[1] = hexText[i + 1];
        pair[2] = '\0';

        int value = 0;
        sscanf(pair, "%x", &value);

        result[index] = (char)(value ^ (unsigned char)key[index % keyLength]);
        i += 2;
        ++index;
    }

    result[index] = '\0';
}
