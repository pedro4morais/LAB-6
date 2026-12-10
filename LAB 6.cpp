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
    // The first get starts reading each line, and the second get moves to the next character inside the line.
    // I initialize my variables to store the binary number, the decimal result, and check for errors.
    while (inFile.get(digit))
    {
        int decimalNumber = 0;
        string binaryNumber = "";
        bool started = false;
        bool badDigit = false;

        // Read each character until the end of the line.
        // This loop processes each character until the end of the line.
        while (inFile && digit != '\n')
        {
            // Ignore spaces before the number starts.
            if (digit != ' ' || started)
            {
                started = true;
                // Here I check if the digit is zero or one.
                if (digit == '0' || digit == '1')
                {
                    if (digit == '1')
                        decimalNumber = decimalNumber * 2 + 1;
                    else
                        decimalNumber = decimalNumber * 2;

                    // Do not save leading zeros.
                    if (digit == '1' || binaryNumber != "")
                        binaryNumber += digit;
                } // If the digit is invalid, I set badDigit to true.
                else
                    badDigit = true;
            }

            inFile.get(digit);
        }
        // If there is an invalid character or an empty line, I display an error message.
        if (badDigit || !started)
            cout << "Bad digit on input" << endl;
        else
        {
            if (binaryNumber == "")
                binaryNumber = "0";
            // Here I display my binary number and decimal result. I use setw to align the output.
            cout << setw(15) << binaryNumber
                << setw(22) << decimalNumber << endl;
        }
    }
}
