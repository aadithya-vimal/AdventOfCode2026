#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

// Global variables to store the seed and string lengths after each step
string seed;
vector<ull> lengths;

// Custom recursive function to retrieve a character without constructing
// the entire extended string
char getCharacter(ull position, ull step)
{
    // Base condition: return the character directly from the seed
    if (step == 0)
    {
        return seed[position];
    }

    ull previousLength = lengths[step - 1];

    // If the character belongs to the previous string,
    // recursively search in the previous step
    if (position < previousLength)
    {
        return getCharacter(position, step - 1);
    }

    // Finding the character's position in the newly appended section
    ull appendedIndex = position - previousLength;

    // The appended section is the reverse of the selected substring
    // Therefore, we calculate its corresponding original position
    ull originalIndex = 2 * step - 2 - appendedIndex;

    return getCharacter(originalIndex, step - 1);
}

// Main function
int main()
{
    // Code to read input file + error handling
    ifstream inputFile("input.txt");

    if (!inputFile)
    {
        cerr << "File could not be opened";
        return 1;
    }

    // Variables to store the puzzle parameters
    ull passwordStart = 0;
    ull passwordLength = 0;

    string line;

    // Reading the labelled input
    while (getline(inputFile, line))
    {
        if (line.find("Seed: ") == 0)
        {
            seed = line.substr(6);
        }
        else if (line.find("Password start: ") == 0)
        {
            passwordStart = stoull(line.substr(16));
        }
        else if (line.find("Password length: ") == 0)
        {
            passwordLength = stoull(line.substr(17));
        }
    }

    // Checking whether all required input was successfully read
    if (seed.empty() || passwordStart == 0)
    {
        cerr << "Invalid input";
        return 1;
    }

    cout << "Seed: " << seed << '\n';
    cout << "Password start: " << passwordStart << '\n';
    cout << "Password length: " << passwordLength << '\n';

    // Converting the 1-based password position into 0-based indexing
    ull startPosition = passwordStart - 1;

    ull requiredLength = startPosition + passwordLength;

    // Storing the initial string length before any extension steps
    lengths.push_back(seed.size());

    // Calculating the length of the string after each extension step
    ull step = 1;

    while (lengths.back() < requiredLength)
    {
        ull previousLength = lengths.back();

        // Checking whether the selected substring exists
        if (step > (previousLength + 1) / 2)
        {
            cerr << "Invalid extension step";
            return 1;
        }

        // Each step appends exactly 'step' characters
        lengths.push_back(previousLength + step);

        step++;
    }

    // The final step required to generate the password
    ull finalStep = lengths.size() - 1;

    cout << "Extension steps required: " << finalStep << '\n';

    // Extracting the password directly using character positions
    // without constructing the complete extended string
    string password;

    for (ull i = startPosition; i < requiredLength; i++)
    {
        password += getCharacter(i, finalStep);
    }

    // Printing the final password
    cout << "\nPassword: " << password << '\n';

    return 0;
}
