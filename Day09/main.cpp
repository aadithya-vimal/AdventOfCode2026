
#include <bits/stdc++.h>
using namespace std;

// Implementing the custom datatypes using enums
enum Type
{
    VERTICAL,
    HORIZONTAL,
    F_SHAPE,
    SEVEN_SHAPE,
    L_SHAPE,
    J_SHAPE
};

// Direction indices: UP, RIGHT, DOWN, LEFT
const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};

// Defining the connections for each trace shape
// Each row represents UP, RIGHT, DOWN, LEFT
const int connections[6][4] = {
    {1, 0, 1, 0}, // |
    {0, 1, 0, 1}, // -
    {0, 1, 1, 0}, // F
    {0, 0, 1, 1}, // 7
    {1, 1, 0, 0}, // L
    {1, 0, 0, 1}  // J
};

// Base printing times for each trace shape
const int printTime[] = {2, 3, 5, 7, 11, 13};

// Custom function to convert a character into its corresponding shape
int getType(char tile)
{
    switch (tile)
    {
    case '|': return VERTICAL;
    case '-': return HORIZONTAL;
    case 'F': return F_SHAPE;
    case '7': return SEVEN_SHAPE;
    case 'L': return L_SHAPE;
    case 'J': return J_SHAPE;
    default: return -1;
    }
}

// Custom function to convert a shape back into its character
char getCharacter(int type)
{
    const char shapes[] = {'|', '-', 'F', '7', 'L', 'J'};
    return shapes[type];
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

    // Using a vector to store the mainboard
    vector<string> board;
    string line;

    while (getline(inputFile, line))
    {
        if (line.empty())
            continue;

        // Adding each row to the board
        board.push_back(line);
    }

    // Checking board dimensions
    int rows = board.size();

    if (rows == 0)
    {
        cerr << "Board is empty";
        return 1;
    }

    int cols = board[0].size();

    for (const auto &row : board)
    {
        if ((int)row.size() != cols)
        {
            cerr << "Invalid board dimensions";
            return 1;
        }
    }

    cout << "Board dimensions: " << rows << " x " << cols << '\n';

    // Storing the possible shapes for every tile
    // Each bit represents one possible trace shape
    vector<vector<int>> possibilities(rows, vector<int>(cols, 0));

    // Initialising the possible shapes for every tile
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            char tile = board[r][c];

            // Obstructions cannot contain traces
            if (tile == '#')
            {
                possibilities[r][c] = 0;
            }
            // Damaged traces initially have all six possible shapes
            else if (tile == '.')
            {
                possibilities[r][c] = (1 << 6) - 1;
            }
            // Undamaged traces have only their existing shape
            else
            {
                int type = getType(tile);

                if (type == -1)
                {
                    cerr << "Invalid tile encountered: " << tile;
                    return 1;
                }

                possibilities[r][c] = (1 << type);
            }
        }
    }

    // Main deduction loop
    bool changed = true;

    while (changed)
    {
        changed = false;

        for (int r = 0; r < rows; r++)
        {
            for (int c = 0; c < cols; c++)
            {
                // Skipping obstructions
                if (board[r][c] == '#')
                    continue;

                int current = possibilities[r][c];
                int updated = current;

                // Checking every possible shape for the current tile
                for (int type = 0; type < 6; type++)
                {
                    // Skipping shapes that are already impossible
                    if (!(current & (1 << type)))
                        continue;

                    bool valid = true;

                    // Checking all four neighbouring directions
                    for (int d = 0; d < 4; d++)
                    {
                        int nr = r + dr[d];
                        int nc = c + dc[d];

                        bool connects = connections[type][d];

                        // A trace cannot connect outside the board
                        if (nr < 0 || nr >= rows ||
                            nc < 0 || nc >= cols)
                        {
                            if (connects)
                                valid = false;

                            continue;
                        }

                        // A trace cannot connect to an obstruction
                        if (board[nr][nc] == '#')
                        {
                            if (connects)
                                valid = false;

                            continue;
                        }

                        // Checking whether the neighbouring tile
                        // has at least one compatible shape
                        bool hasSupport = false;

                        for (int neighbourType = 0;
                             neighbourType < 6;
                             neighbourType++)
                        {
                            if (!(possibilities[nr][nc] &
                                  (1 << neighbourType)))
                                continue;

                            // Finding the opposite direction
                            int opposite = (d + 2) % 4;

                            // Both neighbouring tiles must agree
                            // on whether a connection exists
                            if (connections[neighbourType][opposite] == connects)
                            {
                                hasSupport = true;
                                break;
                            }
                        }

                        // Removing the current shape if no compatible
                        // neighbouring shape exists
                        if (!hasSupport)
                        {
                            valid = false;
                            break;
                        }
                    }

                    // Eliminating impossible shapes
                    if (!valid)
                    {
                        updated &= ~(1 << type);
                    }
                }

                // Updating the possibilities if anything changed
                if (updated != current)
                {
                    possibilities[r][c] = updated;
                    changed = true;
                }
            }
        }
    }

    // Calculating the total printing time
    long long totalTime = 0;

    int resolvedCount = 0;
    int unresolvedCount = 0;

    // Going through every tile to calculate its printing time
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            // Skipping obstructions
            if (board[r][c] == '#')
                continue;

            int possible = possibilities[r][c];

            // Checking whether exactly one shape is possible
            if (__builtin_popcount((unsigned)possible) == 1)
            {
                int type = __builtin_ctz((unsigned)possible);

                // Updating the board with the deduced shape
                board[r][c] = getCharacter(type);

                // Calculating the position factor
                long long positionFactor = 1 + r + 1000LL * c;

                // Adding the actual printing time
                totalTime += printTime[type] * positionFactor;

                resolvedCount++;
            }
            else
            {
                unresolvedCount++;
            }
        }
    }

    // Printing the resulting partially repaired mainboard
    cout << "\nRepaired mainboard:\n";

    for (const auto &row : board)
    {
        cout << row << '\n';
    }

    // Printing diagnostic information
    cout << "\nResolved traces: " << resolvedCount << '\n';
    cout << "Unresolved traces: " << unresolvedCount << '\n';

    // Printing the final result
    cout << "\nTotal printing time: "
         << totalTime << " microseconds\n";

    return 0;
}
