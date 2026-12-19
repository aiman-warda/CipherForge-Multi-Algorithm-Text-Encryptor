#include "railfence.h"
#include "common.h"
#include <cstring>
using namespace std;

// ----------------------------------------------------------
// Function: railOf
// Purpose: Tell which rail (row) a letter falls on in the zigzag.
// ----------------------------------------------------------
int railOf(int position, int rails)
{
    if (rails < 2)
    {
        return 0;
    }

    int cycle = 2 * (rails - 1);    // the zigzag repeats every "cycle" letters
    int spot = position % cycle;    // where we are inside one zigzag

    if (spot < rails)
    {
        return spot;                // going down
    }

    return cycle - spot;            // coming back up
}

// ----------------------------------------------------------
// Function: railFenceEncrypt
// Purpose: Encrypt a message using the Rail Fence cipher.
// ----------------------------------------------------------
void railFenceEncrypt(const char *input, char *output, int rails)
{
    int length = strlen(input);
    int pos = 0;

    // Read the rails from top to bottom, taking the letters that sit on each rail
    for (int rail = 0; rail < rails; rail++)
    {
        for (int i = 0; i < length; i++)
        {
            if (railOf(i, rails) == rail)
            {
                output[pos++] = input[i];
            }
        }
    }

    output[pos] = '\0';
}

// ----------------------------------------------------------
// Function: railFenceDecrypt
// Purpose: Decrypt a Rail Fence message back into the original text.
// ----------------------------------------------------------
void railFenceDecrypt(const char *input, char *output, int rails)
{
    int length = strlen(input);
    int pos = 0;

    // Same walk as encrypt, but now we put each letter back in its place
    for (int rail = 0; rail < rails; rail++)
    {
        for (int i = 0; i < length; i++)
        {
            if (railOf(i, rails) == rail)
            {
                output[i] = input[pos++];
            }
        }
    }

    output[length] = '\0';
}
