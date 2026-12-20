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
    int total = 0;                                    // CHANGED: count the letters

    for (char *ptr = text; *ptr != '\0'; ++ptr)
    {
        if (isalpha(*ptr))
        {
            char letter = toupper(*ptr);
            ++freq[letter - 'A'];
            ++total;                                  // CHANGED
        }
    }

    if (total == 0)                                   // CHANGED: avoid dividing by zero
    {
        cout << "No letters to crack." << endl;
        return;
    }

    int englishFreq[26] = {8, 2, 3, 4, 13, 2, 2, 6, 7, 0, 1, 4, 2, 7, 8, 2, 0, 6, 6, 9, 3, 1, 2, 0, 2, 0};   // CHANGED: corrected values

    int bestScore = 1000000;
    int bestShift = 0;

    for (int shift = 0; shift < 26; ++shift)
    {
        int score = 0;

        for (int i = 0; i < 26; ++i)
        {
            int actualCount = freq[(i + shift) % 26] * 100 / total;   // CHANGED: percentage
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