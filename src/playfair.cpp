#include "playfair.h"
#include "common.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
using namespace std;

// ----------------------------------------------------------
// Function: buildPlayfairGrid
// Purpose: Build the 5x5 Playfair alphabet grid from a keyword.
// ----------------------------------------------------------
void buildPlayfairGrid(const char *keyword, char grid[GRID_SIZE][GRID_SIZE])
{
    char letters[MAXLEN + 30];                  // keyword followed by the alphabet (no J)
    strcpy(letters, keyword);
    strcat(letters, "ABCDEFGHIKLMNOPQRSTUVWXYZ");

    bool used[26] = {false};
    int count = 0;

    for (int i = 0; letters[i] != '\0'; i++)
    {
        if (!isalpha(letters[i]))
        {
            continue;
        }

        char letter = toupper(letters[i]);

        if (letter == 'J')
        {
            letter = 'I';
        }

        // Put each letter in the grid only the first time we see it
        if (!used[letter - 'A'])
        {
            used[letter - 'A'] = true;
            grid[count / GRID_SIZE][count % GRID_SIZE] = letter;
            count++;
        }
    }
}

// ----------------------------------------------------------
// Function: displayPlayfairGrid
// Purpose: Print the Playfair grid on the screen.
// ----------------------------------------------------------
void displayPlayfairGrid(const char grid[GRID_SIZE][GRID_SIZE])
{
    cout << "Playfair Grid:" << endl;

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            cout << setw(3) << grid[row][col];
        }
        cout << endl;
    }
}

// ----------------------------------------------------------
// Function: cleanPlayfairText
// Purpose: Keep letters only, in uppercase, with J changed to I.
// ----------------------------------------------------------
void cleanPlayfairText(const char *source, char *result)
{
    int length = 0;

    for (int i = 0; source[i] != '\0'; i++)
    {
        if (isalpha(source[i]))
        {
            char letter = toupper(source[i]);

            if (letter == 'J')
            {
                letter = 'I';
            }

            result[length++] = letter;
        }
    }

    result[length] = '\0';
}

// ----------------------------------------------------------
// Function: preparePlayfairText
// Purpose: Clean the message, then split it into pairs for encryption.
// ----------------------------------------------------------
void preparePlayfairText(const char *source, char *result)
{
    char clean[MAXLEN];
    cleanPlayfairText(source, clean);

    int length = 0;

    for (int i = 0; clean[i] != '\0'; i++)
    {
        // Same letter twice inside one pair: put an X between them
        if (length % 2 == 1 && result[length - 1] == clean[i])
        {
            result[length++] = 'X';
        }

        result[length++] = clean[i];
    }

    // Odd length: add a filler letter (Z if the last letter is already X)
    if (length % 2 == 1)
    {
        char filler = (result[length - 1] == 'X') ? 'Z' : 'X';
        result[length++] = filler;
    }

    result[length] = '\0';
}

// ----------------------------------------------------------
// Function: findGridPosition
// Purpose: Find the row and column of a letter in the grid (using references).
// ----------------------------------------------------------
void findGridPosition(const char grid[GRID_SIZE][GRID_SIZE], char letter, int &row, int &col)
{
    row = 0;
    col = 0;

    for (int r = 0; r < GRID_SIZE; r++)
    {
        for (int c = 0; c < GRID_SIZE; c++)
        {
            if (grid[r][c] == letter)
            {
                row = r;
                col = c;
                return;
            }
        }
    }
}

// ----------------------------------------------------------
// Function: playfairTransform
// Purpose: Encrypt or decrypt a message using Playfair rules.
// ----------------------------------------------------------
void playfairTransform(char *text, const char grid[GRID_SIZE][GRID_SIZE], bool encrypt)
{
    char prepared[MAXLEN * 2 + 2];

    if (encrypt)
    {
        preparePlayfairText(text, prepared);
    }
    else
    {
        cleanPlayfairText(text, prepared);
    }

    // +1 moves right/down (encrypt); +4 is the same as -1 on a 5-wide grid (decrypt)
    int step = encrypt ? 1 : GRID_SIZE - 1;
    int length = strlen(prepared);

    for (int i = 0; i + 1 < length; i += 2)
    {
        int rowA, colA, rowB, colB;
        findGridPosition(grid, prepared[i], rowA, colA);
        findGridPosition(grid, prepared[i + 1], rowB, colB);

        if (rowA == rowB)                 // same row: move along the row
        {
            prepared[i]     = grid[rowA][(colA + step) % GRID_SIZE];
            prepared[i + 1] = grid[rowB][(colB + step) % GRID_SIZE];
        }
        else if (colA == colB)            // same column: move along the column
        {
            prepared[i]     = grid[(rowA + step) % GRID_SIZE][colA];
            prepared[i + 1] = grid[(rowB + step) % GRID_SIZE][colB];
        }
        else                              // rectangle: swap the columns
        {
            prepared[i]     = grid[rowA][colB];
            prepared[i + 1] = grid[rowB][colA];
        }
    }

    strcpy(text, prepared);
}
