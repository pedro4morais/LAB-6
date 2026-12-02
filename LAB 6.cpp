// Lab 6 - Binary to Decimal Conversion

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

void displayHeader();
void convertBinary(ifstream& inFile);

int main()
{
    ifstream inFile;
    inFile.open("BinaryIn.dat");

    if (!inFile)
    {
        cout << "Error opening file." << endl;
        return 1;
    }

    displayHeader();
    convertBinary(inFile);

    inFile.close();
    return 0;
}

// Precondition: None.
// Postcondition: The column headings are displayed on the screen.
void displayHeader()
{
    cout << setw(15) << "Binary Number"
        << setw(22) << "Decimal Equivalent" << endl;
}

// Precondition: inFile is open and ready to read. Values fit in an int.
// Postcondition: Each binary number or error message is displayed.
void convertBinary(ifstream& inFile)
{
    char digit;

    // Read one binary number at a time.
    while (inFile.get(digit))
    {
        int decimalNumber = 0;
        string binaryNumber = "";
        bool started = false;
        bool badDigit = false;

        // Read each character until the end of the line.
        while (inFile && digit != '\n')
        {
            // Ignore spaces before the number starts.
            if (digit != ' ' || started)
            {
                started = true;

                if (digit == '0' || digit == '1')
                {
                    if (digit == '1')
                        decimalNumber = decimalNumber * 2 + 1;
                    else
                        decimalNumber = decimalNumber * 2;

                    // Do not save leading zeros.
                    if (digit == '1' || binaryNumber != "")
                        binaryNumber += digit;
                }
                else
                    badDigit = true;
            }

            inFile.get(digit);
        }

        if (badDigit || !started)
            cout << "Bad digit on input" << endl;
        else
        {
            if (binaryNumber == "")
                binaryNumber = "0";

            cout << setw(15) << binaryNumber
                << setw(22) << decimalNumber << endl;
        }
    }
}