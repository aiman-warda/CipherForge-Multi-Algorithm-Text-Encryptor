#include "caesar.h"
#include "common.h"
#include <cctype>
using namespace std;

// ----------------------------------------------------------
// Function: caesarTransform
// Purpose: Encrypt or decrypt a message using a Caesar shift.
// ----------------------------------------------------------
void caesarTransform(char *text, int shift, bool encrypt)
{
    // Make sure shift stays between 0 and 25
    shift = (shift % 26 + 26) % 26;

    // Decrypting is the same as shifting backwards
    if (!encrypt)
    {
        shift = 26 - shift;
    }

    // Go through each character by its index (0, 1, 2...)
    for (int i = 0; text[i] != '\0'; i++)
    {
        // Only change letters
        if (isalpha(text[i]))
        {
            // Pick the starting letter: 'A' for uppercase, 'a' for lowercase
            char base = isupper(text[i]) ? 'A' : 'a';

            text[i] = (text[i] - base + shift) % 26 + base;
        }
        // Spaces, numbers and punctuation stay the same
    }
}