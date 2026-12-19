#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include "common.h"
#include "utils.h"
#include "caesar.h"
#include "vigenere.h"
#include "playfair.h"
#include "railfence.h"
#include "xor_cipher.h"
#include "caesar_crack.h"
using namespace std;
// ----------------------------------------------------------
// Function: main
// Purpose: Run the menu-driven cryptography toolkit.
// ----------------------------------------------------------
int main()
{
    char message[MAXLEN];
    char output[MAXLEN];
    char key[MAXLEN];
    char temp[MAXLEN];
    char keyword[MAXLEN];
    char grid[GRID_SIZE][GRID_SIZE];
    char hexOutput[MAXLEN];
    char decryptedXor[MAXLEN];
    char filename[100];
    bool fromFile = false;
    int pendingCipher = 0;
    int choice = 0;
    int mode = 0;
    int shift = 0;
    int rounds = 0;
    int rails = 0;

    message[0] = '\0';

    cout << "Welcome to the Cryptography & Cipher Toolkit!" << endl;

    do
    {
        if (pendingCipher != 0)
        {
            choice = pendingCipher;   // jump straight into the chosen cipher
            pendingCipher = 0;
        }
        else
        {
            displayMenu();
            cin >> choice;
            cin.ignore();

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                choice = 0;
            }
        }

        switch (choice)
        {
            case 1:
            {
                getMessage(message, fromFile);

                cout << "Enter shift number: ";
                cin >> shift;
                cin.ignore();

                askMode(mode);

                strcpy(output, message);
                caesarTransform(output, shift, (mode == 1));

                cout << "Result: " << output << endl;

                askSave(output, fromFile ? filename : "output.txt");
                appendToLog("Caesar Cipher used");
                break;
            }

            case 2:
            {
                getMessage(message, fromFile);

                cout << "Enter Vigenere keyword: ";
                cin.getline(keyword, MAXLEN);

                while (!isAlphaKey(keyword))
                {
                    cout << "Keyword must contain letters only. Try again: ";
                    cin.getline(keyword, MAXLEN);
                }

                cout << "Enter number of rounds (minimum 1): ";
                cin >> rounds;
                cin.ignore();

                while (rounds < 1)
                {
                    cout << "Rounds must be at least 1. Enter again: ";
                    cin >> rounds;
                    cin.ignore();
                }

                askMode(mode);

                strcpy(output, message);
                vigenereRounds(output, keyword, rounds, (mode == 1));

                cout << "Result: " << output << endl;

                askSave(output, fromFile ? filename : "output.txt");
                appendToLog("Vigenere Cipher used");
                break;
            }

            case 3:
            {
                getMessage(message, fromFile);

                cout << "Enter Playfair keyword: ";
                cin.getline(keyword, MAXLEN);

                while (!isAlphaKey(keyword))
                {
                    cout << "Keyword must contain letters only. Try again: ";
                    cin.getline(keyword, MAXLEN);
                }

                buildPlayfairGrid(keyword, grid);
                displayPlayfairGrid(grid);

                askMode(mode);

                strcpy(output, message);
                playfairTransform(output, grid, (mode == 1));

                cout << "Result: " << output << endl;

                askSave(output, fromFile ? filename : "output.txt");
                appendToLog("Playfair Cipher used");
                break;
            }

            case 4:
            {
                getMessage(message, fromFile);

                cout << "Enter number of rails (minimum 2): ";
                cin >> rails;
                cin.ignore();

                while (rails < 2)
                {
                    cout << "Rails must be 2 or greater. Enter again: ";
                    cin >> rails;
                    cin.ignore();
                }

                askMode(mode);

                strcpy(output, message);

                if (mode == 1)
                {
                    railFenceEncrypt(message, output, rails);
                }
                else
                {
                    railFenceDecrypt(message, output, rails);
                }

                cout << "Result: " << output << endl;

                askSave(output, fromFile ? filename : "output.txt");
                appendToLog("Rail Fence Cipher used");
                break;
            }

            case 5:
            {
                getMessage(message, fromFile);

                cout << "Enter XOR key: ";
                cin.getline(key, MAXLEN);

                while (!isAlphaKey(key))
                {
                    cout << "Key must contain letters only. Try again: ";
                    cin.getline(key, MAXLEN);
                }

                askMode(mode);

                strcpy(output, message);

                if (mode == 1)
                {
                    xorEncrypt(output, key, hexOutput);
                    cout << "Hex output: " << hexOutput << endl;
                    askSave(hexOutput, fromFile ? filename : "output.txt");
                    appendToLog("XOR encryption performed");
                }
                else
                {
                    if (fromFile)
                    {
                        strcpy(hexOutput, message);
                    }
                    else
                    {
                        cout << "Enter hex text to decrypt: ";
                        cin.getline(hexOutput, MAXLEN);
                    }

                    xorDecrypt(hexOutput, key, decryptedXor);
                    cout << "Decrypted result: " << decryptedXor << endl;
                    askSave(decryptedXor, fromFile ? filename : "output.txt");
                    appendToLog("XOR decryption performed");
                }

                break;
            }

            case 6:
            {
                getMessage(message, fromFile);

                cout << "Original message (before cracking): " << message << endl;
                crackCaesar(message);

                cout << "Cracked message: " << message << endl;
                askSave(message, fromFile ? filename : "output.txt");
                appendToLog("Caesar Cipher cracked using frequency analysis");
                break;
            }

            case 7:
            {
                cout << "Enter file name to load: ";
                cin.getline(filename, 100);

                loadTextFile(filename, message);

                if (message[0] == '\0')
                {
                    cout << "No text found in " << filename << endl;
                }
                else
                {
                    cout << "Loaded message: " << message << endl;
                    cout << "\nWhich cipher do you want to use?" << endl;
                    cout << "1. Caesar  2. Vigenere  3. Playfair" << endl;
                    cout << "4. Rail Fence  5. XOR  6. Crack Caesar" << endl;
                    cout << "Choose (1-6, or 0 to go back): ";
                    cin >> pendingCipher;

                    if (cin.fail())
                    {
                        cin.clear();
                        pendingCipher = 0;
                    }
                    cin.ignore(1000, '\n');

                    if (pendingCipher >= 1 && pendingCipher <= 6)
                    {
                        fromFile = true;
                    }
                    else
                    {
                        pendingCipher = 0;
                    }
                }
                break;
            }

            case 8:
            {
                cout << "Enter file name to save to: ";
                cin.getline(filename, 100);

                cout << "Enter message to save: ";
                cin.getline(message, MAXLEN);

                saveTextFile(filename, message);
                cout << "Message saved to " << filename << endl;
                break;
            }

            case 9:
            {
                cout << "Exiting the program. Goodbye!" << endl;
                break;
            }

            default:
            {
                cout << "Invalid choice. Please try again." << endl;
                break;
            }
        }

        if (choice >= 1 && choice <= 6)
        {
            fromFile = false;
        }

    } while (choice != 9);

    return 0;
}
