#include <bits/stdc++.h>
using namespace std;

// Defining function to implement BFS algorithm
unordered_map<int, int> bfs(
    int start,
    unordered_map<int, vector<int>> &connections)
{
    // Implementing BFS from the first corner to form a graph
    queue<int> q;
    unordered_map<int, int> distance;

    q.push(start);
    distance[start] = 0;

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        for (int neighbour : connections[current])
        {
            if (distance.find(neighbour) != distance.end())
            {
                continue;
            }
            distance[neighbour] = distance[current] + 1;
            q.push(neighbour);
        }
    }
    return distance;
}

// Defining function to extract the different ids
vector<int> extractIDs(string s)
{
    // Replace every non-digit character with a space
    for (char &ch : s)
    {
        if (!isdigit(static_cast<unsigned char>(ch)))
        {
            ch = ' ';
        }
    }

    // Extract the numbers using stringstream
    stringstream ss(s);
    vector<int> IDs;
    int num;
    while (ss >> num)
    {
        IDs.push_back(num);
    }

    // Returning final vector - (THE FIRST ID IS ORGINATOR AND ALL OTHERS ARE CONNECTED IDS)
    return IDs;
}

// Main Function
int main()
{
    // Using unordered map as main DS
    unordered_map<int, vector<int>> connections;

    // Reading input from input.txt + error handling
    ifstream inputFile("input.txt");
    if (!inputFile.is_open())
    {
        cout << "Error opening input.txt\n";
        return 1;
    }
    // Taking each line, and first id/corresponding ids, storing in map DS
    string line;
    while (getline(inputFile, line))
    {
        vector<int> extractedIDs = extractIDs(line);
        if (extractedIDs.empty())
            continue;
        for (int i = 1; i < extractedIDs.size(); i++)
        {
            // Pushing bidirectional connections onto unordered map
            connections[extractedIDs[0]].push_back(extractedIDs[i]);
            connections[extractedIDs[i]].push_back(extractedIDs[0]);
        }
    }

    // Identifying the different corners
    vector<int> corners;
    for (auto &[id, neighbours] : connections)
    {
        if (neighbours.size() == 2)
        {
            corners.push_back(id);
        }
    }
    // Diagnostic - printing corners + their neighbours
    cout << "Number of corners: " << corners.size() << endl;
    for (int id : corners)
    {
        cout << id << endl;
    }
    for (int id : corners)
    {
        cout << "Corner: " << id << " -> ";
        for (int neighbour : connections[id])
        {
            cout << neighbour << " ";
        }
        cout << endl;
    }
    cout << "Total lights: " << connections.size() << endl;

    // Using BFS from all four corners
    vector<unordered_map<int, int>> distances;

    for (int i = 0; i < corners.size(); i++)
    {
        distances.push_back(bfs(corners[i], connections));

        cout << "BFS from corner " << corners[i]
             << " completed: " << distances[i].size()
             << " lights visited." << endl;
    }

    // Finding the centre light
    for (auto &[id, neighbours] : connections)
    {
        bool isCentre = true;
        // Check distance from all four corners
        for (int i = 0; i < 4; i++)
        {
            if (distances[i][id] != 40)
            {
                isCentre = false;
                break;
            }
        }
        if (isCentre)
        {
            cout << "\nCENTRE LIGHT ID: " << id << endl;
        }
    }

    // PART TWO: Find coordinates of light 2026

    int side = sqrt(connections.size());
    int span = side - 1;

    // Find two adjacent corners
    int cornerA = corners[0];
    auto distA = bfs(cornerA, connections);

    int cornerB = -1;

    for (int corner : corners)
    {
        if (corner != cornerA && distA.at(corner) == span)
        {
            cornerB = corner;
            break;
        }
    }

    if (cornerB == -1)
    {
        cout << "Could not find adjacent corners.\n";
        return 1;
    }

    auto distB = bfs(cornerB, connections);

    // Reconstruct local grid coordinates of every light
    unordered_map<int, pair<int, int>> coords;

    for (auto &[id, neighbours] : connections)
    {
        int a = distA.at(id);
        int b = distB.at(id);

        int row = (a + b - span) / 2;
        int col = (a - b + span) / 2;

        coords[id] = {row, col};
    }

    // Known reference coordinates
    auto [r1, c1] = coords.at(1);
    auto [r2, c2] = coords.at(2);
    auto [r3, c3] = coords.at(3);

    int targetX = -1, targetY = -1;
    bool found = false;

    // Test all possible rotations and reflections
    for (int swap = 0; swap < 2 && !found; swap++)
    {
        for (int sx : {-1, 1})
        {
            for (int sy : {-1, 1})
            {

                auto transform = [&](int row, int col)
                {
                    int dr = row - r1;
                    int dc = col - c1;

                    int dx = swap ? dr : dc;
                    int dy = swap ? dc : dr;

                    return pair<int, int>{
                        47 + sx * dx,
                        30 + sy * dy};
                };

                auto p2 = transform(r2, c2);
                auto p3 = transform(r3, c3);

                if (p2 == make_pair(29, 59) &&
                    p3 == make_pair(56, 35))
                {

                    auto [r, c] = coords.at(2026);
                    tie(targetX, targetY) = transform(r, c);

                    found = true;
                    break;
                }
            }
        }
    }

    if (found)
    {
        cout << "\nCoordinates of light 2026: "
             << targetX << "," << targetY << endl;
    }
    else
    {
        cout << "Could not determine grid orientation.\n";
    }
    return 0;
}