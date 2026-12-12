
#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

// Global variables to store the seed
string seed;

// Custom function to retrieve a character without constructing
// the entire extended string
char getCharacter(ull position, ull step)
{
    // Tracing the character backwards through the extension steps
    while (step > 0)
    {
        ull previousLength = seed.size() + (step - 1) * step / 2;

        // If the character belongs to the previous string,
        // continue searching in the previous step
        if (position < previousLength)
        {
            step--;
            continue;
        }

        // Finding the character's position in the newly appended section
        ull appendedIndex = position - previousLength;

        // The appended section is the reverse of the selected substring
        // Therefore, we calculate its corresponding original position
        ull originalIndex = 2 * step - 2 - appendedIndex;

        position = originalIndex;
        step--;
    }

    // Returning the character directly from the seed
    return seed[position];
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

    // Solving both parts independently
    for (int part = 1; part <= 2; part++)
    {
        ull currentPasswordStart = passwordStart;

        // Part 2: Adding the security protocol offset
        if (part == 2)
        {
            currentPasswordStart += 100000000000000ULL;
        }

        // Converting the 1-based password position into 0-based indexing
        ull startPosition = currentPasswordStart - 1;

        ull requiredLength = startPosition + passwordLength;

        // Calculating the length of the string after each extension step
        ull step = 1;
        ull currentLength = seed.size();

        while (currentLength < requiredLength)
        {
            // Each step appends exactly 'step' characters
            currentLength += step;
            step++;
        }

        // The final step required to generate the password
        ull finalStep = step - 1;

        cout << "\nPart " << part << ":\n";
        cout << "Password start: " << currentPasswordStart << '\n';
        cout << "Extension steps required: " << finalStep << '\n';

        // Extracting the password directly using character positions
        // without constructing the complete extended string
        string password;

        for (ull i = startPosition; i < requiredLength; i++)
        {
            password += getCharacter(i, finalStep);
        }

        // Printing the final password
        cout << "Password: " << password << '\n';
    }

    return 0;
}
