#include "utils.h"
#include "common.h"
#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <ctime>
using namespace std;

const int MAXLEN = 2100;
const int GRID_SIZE = 5;

// ----------------------------------------------------------
// Function: readInt
// Purpose: Read a whole number safely; ask again if the user types something else.
// ----------------------------------------------------------
int readInt()
{
    int value;

    while (!(cin >> value))
    {
        if (cin.eof())
        {
            exit(0);   // input ended (Ctrl+D / Ctrl+Z), so stop instead of looping forever
        }

        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a whole number: ";
    }

    cin.ignore(1000, '\n');
    return value;
}

// ----------------------------------------------------------
// Function: askMode
// Purpose: Ask the user to choose between encryption and decryption.
// ----------------------------------------------------------
void askMode(int &mode)
{
    do
    {
        cout << "1. Encrypt" << endl;
        cout << "2. Decrypt" << endl;
        cout << "Select mode: ";
        cin >> mode;
        cin.ignore();

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            mode = 0;
        }
    }
    while (mode != 1 && mode != 2);
}

// ----------------------------------------------------------
// Function: displayMenu
// Purpose: Show the main menu of the cryptography toolkit.
// ----------------------------------------------------------
void displayMenu()
{
    // ANSI colour codes
    const string CYAN    = "\033[1;96m"; // Bold Bright Cyan
    const string GOLD    = "\033[1;93m"; // Bold Bright Yellow/Gold
    const string GREEN   = "\033[1;92m"; // Bold Bright Green
    const string RESET   = "\033[0m";    // Reset to default

    cout << '\n';
    cout << CYAN << "===========================================\n";
    cout << CYAN << "=                                         =\n";
    cout << CYAN << "=    " << GOLD  << "CIPHERFORGE - CRYPTOGRAPHY TOOLKIT" << CYAN << "   =\n";
    cout << CYAN << "=    " << GREEN << "Secure Encryption/Decryption CLI"  << CYAN << "     =\n";
    cout << CYAN << "=                                         =\n";
    cout << CYAN << "===========================================\n" << RESET << '\n';

    // DISPLAYING OPTIONS
    cout << "1. Caesar Cipher" << endl;
    cout << "2. Vigenere Cipher" << endl;
    cout << "3. Playfair Cipher" << endl;
    cout << "4. Rail Fence Cipher" << endl;
    cout << "5. XOR Cipher" << endl;
    cout << "6. Crack Caesar Cipher" << endl;
    cout << "7. Load message from file" << endl;
    cout << "8. Save message to file" << endl;
    cout << "9. Exit" << endl;
    cout << "Choose an option: ";
}

// ----------------------------------------------------------
// Function: loadTextFile
// Purpose: Read text from a file into a character array.
// ----------------------------------------------------------
void loadTextFile(const char *filename, char *buffer)
{
    ifstream input(filename);

    if (!input)
    {
        cout << "Error: cannot open file " << filename << endl;
        buffer[0] = '\0';
        return;
    }

    int index = 0;
    char ch;

    while (input.get(ch) && index < MAXLEN - 1)
    {
        buffer[index++] = ch;
    }

    if (index >= MAXLEN - 1 && input.peek() != EOF)
    {
        cout << "Warning: " << filename << " is longer than " << (MAXLEN - 1)
             << " characters. Only the first " << (MAXLEN - 1)
             << " characters were loaded." << endl;
    }

    buffer[index] = '\0';
    input.close();
}

// ----------------------------------------------------------
// Function: getMessage
// Purpose: Ask for a message, unless one was already loaded from a file.
// ----------------------------------------------------------
void getMessage(char *message, bool fromFile)
{
    if (fromFile)
    {
        cout << "Using loaded message: " << message << endl;
        return;
    }

    cout << "Enter message: ";
    cin.getline(message, MAXLEN);

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(100000, '\n');
        cout << "Message too long. Only the first " << (MAXLEN - 1) << " characters are used." << endl;
    }

    if (message[0] == '\0')
    {
        loadTextFile("message.txt", message);
    }
}

// ----------------------------------------------------------
// Function: saveTextFile
// Purpose: Write a string to a file.
// ----------------------------------------------------------
void saveTextFile(const char *filename, const char *text)
{
    ofstream output(filename);

    if (!output)
    {
        cout << "Error: cannot open file " << filename << endl;
        return;
    }

    output << text;
    output.close();

    cout << "Saved to: " << filename << endl;
}

// ----------------------------------------------------------
// Function: okToWrite
// Purpose: If the file already exists, ask before replacing it.
// ----------------------------------------------------------
bool okToWrite(const char *path)
{
    ifstream test(path);

    if (!test)
    {
        return true;   // file does not exist yet
    }

    test.close();

    char answer = 'n';
    cout << path << " already exists. Replace it? (y/n): ";
    cin >> answer;
    cin.ignore(1000, '\n');

    return (answer == 'y' || answer == 'Y');
}

// ----------------------------------------------------------
// Function: askSave
// Purpose: Ask the user whether to save a result, and where.
// ----------------------------------------------------------
void askSave(const char *text, const char *defaultFile)
{
    char saveChoice = 'n';
    char savePath[100];

    cout << "Do you want to save the result? (y/n): ";
    cin >> saveChoice;
    cin.ignore(1000, '\n');

    if (saveChoice == 'y' || saveChoice == 'Y')
    {
        cout << "Enter path to save to (press Enter for " << defaultFile << "): ";
        cin.getline(savePath, 100);

        if (savePath[0] == '\0')
        {
            strcpy(savePath, defaultFile);
        }

        if (okToWrite(savePath))
        {
            saveTextFile(savePath, text);
        }
        else
        {
            cout << "Save cancelled." << endl;
        }
    }
}

// ----------------------------------------------------------
// Function: appendToLog
// Purpose: Append an operation to the cipher_log.txt file.
// ----------------------------------------------------------
void appendToLog(const char *entry)
{
    ofstream logFile("cipher_log.txt", ios::app);

    if (!logFile)
    {
        cout << "Error: cannot open cipher_log.txt" << endl;
        return;
    }

    time_t now = time(0);
    char *timeString = ctime(&now);

    // Remove trailing newline from ctime
    int len = strlen(timeString);
    if (len > 0 && timeString[len - 1] == '\n')
    {
        timeString[len - 1] = '\0';
    }

    logFile << "[" << timeString << "] " << entry << endl;
    logFile.close();
}

// ----------------------------------------------------------
// Function: isAlphaKey
// Purpose: Check whether the key contains only alphabetic characters.
// ----------------------------------------------------------
bool isAlphaKey(const char *key)
{
    if (key == NULL || key[0] == '\0')
    {
        return false;
    }

    while (*key != '\0')
    {
        if (!isalpha(*key))
        {
            return false;
        }
        ++key;
    }

    return true;
}
