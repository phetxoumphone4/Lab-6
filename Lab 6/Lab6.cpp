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

// Precondition: The input file is open.
// Postcondition: Every line in the file is processed.
void processFile(ifstream& inFile);

// Precondition: The file is open and ch contains the first character.
// Postcondition: The binary number is converted.
void processLine(ifstream& inFile, char ch);

// Precondition: The values contain the results for one line.
// Postcondition: The answer or error message is displayed.
void displayResult(string binary, int decimal, bool badDigit);

int main()
{
    // Open the input file.
    ifstream inFile;
    inFile.open("BinaryIn.dat");

    // Check to see if the file opened successfully.
    if (!inFile)
    {
        cout << "Error opening file." << endl;
        return 1;
    }

    // Display the column headings.
    cout << setw(18) << "Binary Number"
        << setw(22) << "Decimal Equivalent" << endl;
    
    processFile(inFile);

    inFile.close();

    return 0;
}

void processFile(ifstream& inFile)
{
    // Read the first character from the file.
    char ch;

    // Process each line in the file.
    while (inFile.get(ch))
    {
        processLine(inFile, ch);
    }
}

void processLine(ifstream& inFile, char ch)
{
    // Initialize the variables for this line.
    int decimal = 0;
    string binary = "";
    bool started = false;
    bool badDigit = false;

    // Process the characters in the line.
    while (inFile && ch != '\n')
    {
        // If the character is a binary digit, update the decimal value and the binary string.
        if (ch == '0' || ch == '1')
        {
            started = true;

            if (!badDigit)
            {
                // Update the decimal value by multiplying by 2 and adding 1 if the digit is '1'.
                decimal = decimal * 2;

                if (ch == '1')
                    decimal++;
                
                binary += ch;
            }
        }
		// If the character is a space ignore it unless a binary digit has already been found.
        else if (ch != ' ' || started)
        {
            // If the character is not a binary digit or a space, set the badDigit flag.
            badDigit = true;
        }
		// Read the next character from the file.
        if (!inFile.get(ch))
            break;
    }
    // If no binary digits were found, set the badDigit flag.
    if (!started)
        badDigit = true;
    // If no binary digits were found, set the binary string to "0".
    if (binary == "")
        binary = "0";

    displayResult(binary, decimal, badDigit);
}

void displayResult(string binary, int decimal, bool badDigit)
{
    // Display the results for this line.
    if (badDigit)
    {
        cout << "Bad digit on input" << endl;
    }
    // Display the binary number and its decimal equivalent.
    else
    {
        cout << setw(18) << binary
            << setw(22) << decimal << endl;
    }
}

