#include "vigenere.h"
#include "common.h"
#include <cctype>
#include <cstring>
using namespace std;

// ----------------------------------------------------------
// Function: vigenereTransform
// Purpose: Apply one round of Vigenere encryption or decryption.
// ----------------------------------------------------------
void vigenereTransform(char *text, char *key, bool encrypt)
{
    char *msgPtr = text;
    char *keyPtr = key;

    while (*msgPtr != '\0')
    {
        if (isalpha(*msgPtr))
        {
            char base = isupper(*msgPtr) ? 'A' : 'a';
            int messagePos = *msgPtr - base;
            int keyPos = toupper(*keyPtr) - 'A';

            if (encrypt)
            {
                messagePos = (messagePos + keyPos) % 26;
            }
            else
            {
                messagePos = (messagePos - keyPos + 26) % 26;
            }

            *msgPtr = base + messagePos;

            ++keyPtr;
            if (*keyPtr == '\0')
            {
                keyPtr = key;
            }
        }

        ++msgPtr;
    }
}

// ----------------------------------------------------------
// Function: vigenereRounds
// Purpose: Use recursion to repeat Vigenere encryption or decryption.
// ----------------------------------------------------------
void vigenereRounds(char *text, char *key, int rounds, bool encrypt)
{
    if (rounds <= 0)
    {
        return;
    }

    vigenereTransform(text, key, encrypt);
    vigenereRounds(text, key, rounds - 1, encrypt);
}
