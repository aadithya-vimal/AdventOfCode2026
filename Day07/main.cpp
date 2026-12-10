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

    // Build a linear equation system for all coordinates
    unordered_map<string, int> id;
    vector<string> names;

    auto getId = [&](const string &s)
    {
        if (!id.count(s))
        {
            id[s] = names.size();
            names.push_back(s);
        }
        return id[s];
    };

    for (const auto &in : instructions)
    {
        getId(in.target);

        if (in.type == RELATIVE)
            getId(in.first);

        if (in.type == BETWEEN)
        {
            getId(in.first);
            getId(in.second);
        }
    }

    int n = names.size();

    // Each row contains:
    // n coefficients, followed by X RHS and Y RHS.
    vector<vector<long double>> mat;

    for (const auto &in : instructions)
    {
        vector<long double> row(n + 2, 0);

        int a = id[in.target];

        if (in.type == ABSOLUTE)
        {
            row[a] = 1;
            row[n] = in.x;
            row[n + 1] = in.y;
        }
        else if (in.type == RELATIVE)
        {
            int b = id[in.first];

            row[a] = 1;
            row[b] -= 1;

            row[n] = in.x;
            row[n + 1] = in.y;
        }
        else
        {
            int b = id[in.first];
            int c = id[in.second];

            row[a] = 2;
            row[b] -= 1;
            row[c] -= 1;
        }

        mat.push_back(row);
    }

    // Gaussian elimination
    int m = mat.size();
    int rank = 0;

    vector<int> pivotColumns;
    const long double EPS = 1e-12L;

    for (int col = 0; col < n && rank < m; col++)
    {
        int pivot = rank;

        for (int r = rank + 1; r < m; r++)
        {
            if (fabsl(mat[r][col]) > fabsl(mat[pivot][col]))
                pivot = r;
        }

        if (fabsl(mat[pivot][col]) < EPS)
            continue;

        swap(mat[pivot], mat[rank]);

        for (int r = rank + 1; r < m; r++)
        {
            if (fabsl(mat[r][col]) < EPS)
                continue;

            long double factor = mat[r][col] / mat[rank][col];

            for (int j = col; j < n + 2; j++)
                mat[r][j] -= factor * mat[rank][j];
        }

        pivotColumns.push_back(col);
        rank++;
    }

    // Check consistency
    bool consistent = true;

    for (int r = rank; r < m; r++)
    {
        bool zeroRow = true;

        for (int c = 0; c < n; c++)
        {
            if (fabsl(mat[r][c]) > EPS)
            {
                zeroRow = false;
                break;
            }
        }

        if (zeroRow &&
            (fabsl(mat[r][n]) > 1e-8L ||
             fabsl(mat[r][n + 1]) > 1e-8L))
        {
            consistent = false;
            break;
        }
    }

    if (!consistent)
    {
        cout << "The equation system is inconsistent.\n";
        return 1;
    }

    // Back substitution
    vector<long double> solX(n, 0), solY(n, 0);

    for (int r = rank - 1; r >= 0; r--)
    {
        int col = pivotColumns[r];

        long double rhsX = mat[r][n];
        long double rhsY = mat[r][n + 1];

        for (int j = col + 1; j < n; j++)
        {
            rhsX -= mat[r][j] * solX[j];
            rhsY -= mat[r][j] * solY[j];
        }

        solX[col] = rhsX / mat[r][col];
        solY[col] = rhsY / mat[r][col];
    }

    // A coordinate is uniquely determined only if its
    // variable is a pivot and does not depend on free variables.
    vector<bool> isPivot(n, false);
    for (int c : pivotColumns)
        isPivot[c] = true;

    vector<bool> unique(n, true);

    for (int r = 0; r < rank; r++)
    {
        int pivotCol = pivotColumns[r];

        for (int c = pivotCol + 1; c < n; c++)
        {
            if (!isPivot[c] && fabsl(mat[r][c]) > EPS)
            {
                unique[pivotCol] = false;
                break;
            }
        }
    }

    auto printCoordinate = [&](const string &name)
    {
        if (!id.count(name))
        {
            cout << name << " not found.\n";
            return;
        }

        int idx = id[name];

        if (!unique[idx])
        {
            cout << name << " is not uniquely determined.\n";
            return;
        }

        long long x = llround(solX[idx]);
        long long y = llround(solY[idx]);

        if (fabsl(solX[idx] - x) > 1e-7L ||
            fabsl(solY[idx] - y) > 1e-7L)
        {
            cout << name << " is not an integer coordinate: "
                 << setprecision(15) << solX[idx] << ", "
                 << solY[idx] << '\n';
            return;
        }

        cout << name << ": " << x << ", " << y << '\n';
    };

    cout << "Total points: " << n << '\n';
    cout << "Equation rank: " << rank << '\n';

    printCoordinate("SHOVEL");
    printCoordinate("X");

    return 0;
}