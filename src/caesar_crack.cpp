#include "caesar_crack.h"
#include "caesar.h"
#include "common.h"
#include <iostream>
#include <cctype>
using namespace std;

// ----------------------------------------------------------
// Function: crackCaesar
// Purpose: Attempt to recover the shift of a Caesar cipher using frequency analysis.
// ----------------------------------------------------------
void crackCaesar(char *text)
{
    int freq[26] = {0};

    for (char *ptr = text; *ptr != '\0'; ++ptr)
    {
        if (isalpha(*ptr))
        {
            char letter = toupper(*ptr);
            ++freq[letter - 'A'];
        }
    }

    int englishFreq[26] = {8, 1, 3, 4, 13, 2, 2, 3, 7, 0, 1, 4, 2, 7, 8, 2, 1, 2, 6, 6, 9, 2, 1, 2, 2, 1};

    int bestScore = 1000000;
    int bestShift = 0;

    for (int shift = 0; shift < 26; ++shift)
    {
        int score = 0;

        for (int i = 0; i < 26; ++i)
        {
            int actualCount = freq[(i + shift) % 26];
            int diff = actualCount - englishFreq[i];

            if (diff < 0)
            {
                diff = -diff;
            }

            score += diff;
        }

        if (score < bestScore)
        {
            bestScore = score;
            bestShift = shift;
        }
    }

    caesarTransform(text, bestShift, false);

    cout << "Likely Caesar shift used: " << bestShift << endl;
}