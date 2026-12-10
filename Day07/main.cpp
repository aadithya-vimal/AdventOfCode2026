#include <bits/stdc++.h>
using namespace std;

// Implementing the custom datatypes using enums and structs
enum Type
{
    ABSOLUTE,
    RELATIVE,
    BETWEEN
};

struct Instruction
{
    Type type;
    string target;
    string first, second;
    long long x = 0, y = 0;
};

// Custom function to handle instruction parsing
Instruction parseInstruction(string instr)
{
    Instruction result;

    // Handling the "is at" condition first
    size_t pos = instr.find(" is at ");
    if (pos != string::npos)
    {
        result.type = ABSOLUTE;
        result.target = instr.substr(0, pos);
        string coordinates = instr.substr(pos + 7);
        size_t comma = coordinates.find(",");
        result.x = stoll(coordinates.substr(0, comma));
        result.y = stoll(coordinates.substr(comma + 1));
    }
    else if (instr.find(" from ") != string::npos)
    {
        pos = instr.find(" is ");
        size_t fromPos = instr.find(" from ");

        result.type = RELATIVE;
        result.target = instr.substr(0, pos);
        result.first = instr.substr(fromPos + 6);

        string offsets = instr.substr(pos + 4, fromPos - (pos + 4));

        size_t comma = offsets.find(",");

        result.x = stoll(offsets.substr(0, comma));
        result.y = stoll(offsets.substr(comma + 1));
    }
    else
    {
        result.type = BETWEEN;

        pos = instr.find(" is between ");
        result.target = instr.substr(0, pos);

        string locations = instr.substr(pos + 12);
        size_t andPos = locations.find(" and ");

        result.first = locations.substr(0, andPos);
        result.second = locations.substr(andPos + 5);
    }

    // Returning the final result
    return result;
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

    // Using a vector to store the instructions
    vector<Instruction> instructions;
    string instructionText;
    while (getline(inputFile, instructionText))
    {
        if (instructionText.empty())
            continue;
        // Adding instructions to the storage vector after parsing
        Instruction current = parseInstruction(instructionText);
        instructions.push_back(current);
    }

    // Diagnostic parsing checker + checkpoint
    cout << "Total instructions: " << instructions.size() << '\n';

    int absoluteCount = 0, relativeCount = 0, betweenCount = 0;

    for (const auto &instruction : instructions)
    {
        switch (instruction.type)
        {
        case ABSOLUTE:
            absoluteCount++;
            break;
        case RELATIVE:
            relativeCount++;
            break;
        case BETWEEN:
            betweenCount++;
            break;
        }
    }

    cout << "Absolute: " << absoluteCount << '\n';
    cout << "Relative: " << relativeCount << '\n';
    cout << "Between: " << betweenCount << '\n';

    // Starting the mapping of coordinates
    using Point = pair<long long, long long>;
    unordered_map<string, Point> coordinates;

    // Adding all known coordinates from
    for (const auto &instruction : instructions)
    {
        if (instruction.type == ABSOLUTE)
        {
            coordinates[instruction.target] = {instruction.x, instruction.y};
        }
    }
    cout << "Known coordinates: " << coordinates.size() << '\n';

    // Main resolution loop
    bool changed = true;
    
    while (changed)
    {
        changed = false;

        for (const auto &instruction : instructions)
        {
            // RELATIVE: target = reference + offset
            if (instruction.type == RELATIVE)
            {
                auto targetIt = coordinates.find(instruction.target);
                auto referenceIt = coordinates.find(instruction.first);

                // Forward: reference known, target unknown
                if (referenceIt != coordinates.end() &&
                    targetIt == coordinates.end())
                {
                    Point base = referenceIt->second;

                    coordinates[instruction.target] = {
                        base.first + instruction.x,
                        base.second + instruction.y};

                    changed = true;
                }
                // Reverse: target known, reference unknown
                else if (targetIt != coordinates.end() &&
                         referenceIt == coordinates.end())
                {
                    Point target = targetIt->second;

                    coordinates[instruction.first] = {
                        target.first - instruction.x,
                        target.second - instruction.y};

                    changed = true;
                }
            }

            // BETWEEN: target = midpoint of first and second
            else if (instruction.type == BETWEEN)
            {
                auto targetIt = coordinates.find(instruction.target);
                auto firstIt = coordinates.find(instruction.first);
                auto secondIt = coordinates.find(instruction.second);

                // Forward: both endpoints known
                if (firstIt != coordinates.end() &&
                    secondIt != coordinates.end() &&
                    targetIt == coordinates.end())
                {
                    Point a = firstIt->second;
                    Point b = secondIt->second;

                    long long sumX = a.first + b.first;
                    long long sumY = a.second + b.second;

                    if (sumX % 2 == 0 && sumY % 2 == 0)
                    {
                        coordinates[instruction.target] = {
                            sumX / 2,
                            sumY / 2};

                        changed = true;
                    }
                }
                // Reverse: target and first endpoint known
                else if (targetIt != coordinates.end() &&
                         firstIt != coordinates.end() &&
                         secondIt == coordinates.end())
                {
                    Point a = targetIt->second;
                    Point b = firstIt->second;

                    coordinates[instruction.second] = {
                        2 * a.first - b.first,
                        2 * a.second - b.second};

                    changed = true;
                }
                // Reverse: target and second endpoint known
                else if (targetIt != coordinates.end() &&
                         secondIt != coordinates.end() &&
                         firstIt == coordinates.end())
                {
                    Point a = targetIt->second;
                    Point b = secondIt->second;

                    coordinates[instruction.first] = {
                        2 * a.first - b.first,
                        2 * a.second - b.second};

                    changed = true;
                }
            }
        }
    }

    cout << "Resolved coordinates: " << coordinates.size() << '\n';

    if (coordinates.find("SHOVEL") != coordinates.end())
    {
        Point shovel = coordinates["SHOVEL"];

        cout << "SHOVEL: "
             << shovel.first << ","
             << shovel.second << '\n';
    }
    else
    {
        cout << "SHOVEL could not be resolved.\n";
    }
    return 0;
}