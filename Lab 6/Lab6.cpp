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

// Preconditions:
// 1. BinaryIn.dat must exist to access the file.
// Postconditions:
// 1. The file is processed and results are displayed
void processFile();

int convertDigit(int decimal, char digit);

// Preconditions:
// 1. The binary string and decimal value are provided.
// Postconditions:
// 1. Valid input is displayed in two columns.
void displayResult(string binary, int decimal, bool badDigit);

int main()
{
    processFile();

    return 0;
}

void processFile()
{
	// Declare variables
    ifstream inFile;
    char digit;
    int decimal;
    string binary;
    bool badDigit;
    bool started;
    bool spaceAfterDigit;

    inFile.open("BinaryIn.dat");

	// Check if the file opened successfully
    if (!inFile)
    {
        cout << "Error opening file." << endl;
        return;
    }

    cout << left << setw(20) << "Binary Number"
        << "Decimal Equivalent" << endl;

    inFile.get(digit);

	// Process each line in the file
    while (inFile)
    {
		// Reset variables for each line
        decimal = 0;
        binary = "";
        badDigit = false;
        started = false;
        spaceAfterDigit = false;

		// Process each character in the line
        while (inFile && digit != '\n')
        {
			// Check for spaces or tabs after a digit
            if (digit == ' ' || digit == '\t')
            {
                if (started)
                    spaceAfterDigit = true;
            }
            else if (digit == '0' || digit == '1')
            {
                started = true;
				// If a space or tab was found after a digit, mark as bad input
                if (spaceAfterDigit)
                    badDigit = true;
				// If the input is valid, convert the digit and update the binary string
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
		// Display the result for the current line
        displayResult(binary, decimal, badDigit || !started);

        inFile.get(digit);
    }

    inFile.close();
}
// Convert a binary digit to decimal
int convertDigit(int decimal, char digit)
{
    decimal = decimal * 2 + (digit - '0');

    return decimal;
}
// Display the result of the conversion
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
