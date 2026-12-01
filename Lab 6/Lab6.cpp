/*****
Linden Phetxoumphone
Computer Science Fall 2026
December 1, 2026
*****/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

// Function Prototypes
void processFile();
void processLine(ifstream& inFile);
int convertDigit(int decimal, char digit);
void displayResult(string binary, int decimal, bool badDigit);

int main()
{
    processFile();

    return 0;
}

// Preconditions:
// 1. BinaryIn.dat must exist.
// 2. The file must contain binary numbers.
//
// Postconditions:
// 1. All input lines are processed.
// 2. The input file is closed.

void processFile()
{
    ifstream inFile;

    inFile.open("BinaryIn.dat");

    if (!inFile)
    {
        cout << "Error opening file." << endl;
        return;
    }

    cout << left << setw(20) << "Binary Number"
        << "Decimal Equivalent" << endl;

    processLine(inFile);

    inFile.close();
}

// Preconditions:
// 1. The input file must be open.
// 2. The file contains one number per line.
//
// Postconditions:
// 1. Each line is checked and processed.
// 2. Valid results or error messages are displayed.

void processLine(ifstream& inFile)
{
    char digit;
    int decimal;
    string binary;
    bool badDigit;
    bool started;
    bool spaceAfterDigit;

    inFile.get(digit);

    while (inFile)
    {
        decimal = 0;
        binary = "";
        badDigit = false;
        started = false;
        spaceAfterDigit = false;

        while (inFile && digit != '\n')
        {
            if (digit == ' ' || digit == '\t')
            {
                if (started)
                    spaceAfterDigit = true;
            }
            else if (digit == '0' || digit == '1')
            {
                started = true;

                if (spaceAfterDigit)
                    badDigit = true;

                if (!badDigit)
                {
                    decimal = convertDigit(decimal, digit);
                    binary = binary + digit;
                }
            }
            else
                badDigit = true;

            inFile.get(digit);
        }

        displayResult(binary, decimal, badDigit || !started);

        inFile.get(digit);
    }
}

int convertDigit(int decimal, char digit)
{
    decimal = decimal * 2 + (digit - '0');

    return decimal;
}

// Preconditions:
// 1. The binary string and decimal value are provided.
// 2. badDigit indicates whether the input is invalid.
//
// Postconditions:
// 1. Valid input is displayed in two columns.
// 2. Invalid input displays an error message.

void displayResult(string binary, int decimal, bool badDigit)
{
    if (badDigit)
    {
        cout << "Bad digit on input" << endl;
    }
    else
    {
        cout << left << setw(20) << binary
            << decimal << endl;
    }
}

