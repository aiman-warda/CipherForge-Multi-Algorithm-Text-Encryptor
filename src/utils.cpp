#include "utils.h"
#include "common.h"
#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <ctime>
using namespace std;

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
    cout << "\n====================================" << endl;
    cout << "   CRYPTOGRAPHY & CIPHER TOOLKIT" << endl;
    cout << "====================================" << endl;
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

    buffer[index] = '\0';
    input.close();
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

// ----------------------------------------------------------
// Function: fileExists
// Purpose: Check whether a file exists and can be opened for reading.
// ----------------------------------------------------------
bool fileExists(const char *filename)
{
    ifstream file(filename);
    return file.good();
}

// ----------------------------------------------------------
// Function: cleanPath
// Purpose: Trim spaces and remove surrounding quotes, which appear
//          when a path is pasted or dragged into the terminal.
// ----------------------------------------------------------
string cleanPath(const string &path)
{
    size_t start = path.find_first_not_of(" \t\r\n");

    if (start == string::npos)
    {
        return "";
    }

    size_t end = path.find_last_not_of(" \t\r\n");
    string result = path.substr(start, end - start + 1);

    if (result.size() >= 2 &&
        ((result.front() == '"' && result.back() == '"') ||
         (result.front() == '\'' && result.back() == '\'')))
    {
        result = result.substr(1, result.size() - 2);
    }

    return result;
}