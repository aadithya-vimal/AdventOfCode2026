
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e15;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

// BFS to find shortest distances from one robot to every shelter.
vector<int> bfs(vector<string>& board, pair<int, int> start,
                vector<pair<int, int>>& shelters) {

    int rows = board.size();
    int cols = board[0].size();

    vector<vector<int>> distance(
        rows, vector<int>(cols, -1)
    );

    queue<pair<int, int>> q;

    q.push(start);
    distance[start.first][start.second] = 0;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for (int direction = 0; direction < 4; direction++) {
            int nr = r + dr[direction];
            int nc = c + dc[direction];

            if (nr < 0 || nr >= rows ||
                nc < 0 || nc >= cols) {
                continue;
            }

            if (board[nr][nc] == '#') continue;
            if (distance[nr][nc] != -1) continue;

            distance[nr][nc] = distance[r][c] + 1;
            q.push({nr, nc});
        }
    }

    vector<int> result;

    for (auto [r, c] : shelters) {
        result.push_back(distance[r][c]);
    }

    return result;
}

// Hungarian algorithm to find minimum-cost assignment.
long long hungarian(vector<vector<long long>>& cost) {
    int n = cost.size();

    if (n == 0) return 0;

    vector<long long> u(n + 1, 0);
    vector<long long> v(n + 1, 0);

    vector<int> p(n + 1, 0);
    vector<int> way(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        p[0] = i;

        int j0 = 0;

        vector<long long> minimum(n + 1, INF);
        vector<bool> used(n + 1, false);

        do {
            used[j0] = true;

            int i0 = p[j0];
            long long delta = INF;
            int j1 = 0;

            for (int j = 1; j <= n; j++) {
                if (used[j]) continue;

                long long current =
                    cost[i0 - 1][j - 1] - u[i0] - v[j];

                if (current < minimum[j]) {
                    minimum[j] = current;
                    way[j] = j0;
                }

                if (minimum[j] < delta) {
                    delta = minimum[j];
                    j1 = j;
                }
            }

            if (delta >= INF) return -1;

            for (int j = 0; j <= n; j++) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                }
                else {
                    minimum[j] -= delta;
                }
            }

            j0 = j1;

        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    long long answer = 0;

    for (int j = 1; j <= n; j++) {
        if (p[j] == 0) continue;

        long long value = cost[p[j] - 1][j - 1];

        if (value >= INF) return -1;

        answer += value;
    }

    return answer;
}

// Solve Part 1 for one region.
long long solveRegion(vector<string>& board) {
    int rows = board.size();
    int cols = board[0].size();

    vector<pair<int, int>> robots;
    vector<pair<int, int>> shelters;

    // Find all robots and shelters.
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == '@') {
                robots.push_back({r, c});
            }
            else if (board[r][c] == 'S') {
                shelters.push_back({r, c});
            }
        }
    }

    int robotCount = robots.size();
    int shelterCount = shelters.size();

    if (robotCount != shelterCount) {
        cout << "Robot and shelter counts do not match.\n";
        return -1;
    }

    // Build the distance matrix.
    vector<vector<long long>> cost(
        robotCount,
        vector<long long>(shelterCount, INF)
    );

    for (int i = 0; i < robotCount; i++) {
        vector<int> distances = bfs(
            board, robots[i], shelters
        );

        for (int j = 0; j < shelterCount; j++) {
            if (distances[j] != -1) {
                cost[i][j] = distances[j];
            }
        }
    }

    return hungarian(cost);
}

// --------------------------------------------------
// PART 2
// --------------------------------------------------

// Encode all robot positions into a string.
string encodeState(vector<int>& positions) {
    string key;

    for (int pos : positions) {
        key.push_back(pos & 255);
        key.push_back((pos >> 8) & 255);
        key.push_back((pos >> 16) & 255);
        key.push_back((pos >> 24) & 255);
    }

    return key;
}

// Check whether all robots are in shelters.
bool isGoal(vector<string>& board, vector<int>& positions) {
    int cols = board[0].size();

    for (int pos : positions) {
        int r = pos / cols;
        int c = pos % cols;

        if (board[r][c] != 'S') {
            return false;
        }
    }

    return true;
}

// Move all robots using one broadcast instruction.
vector<int> moveRobots(
    vector<string>& board,
    vector<int> positions,
    int direction
) {
    int rows = board.size();
    int cols = board[0].size();

    int robotCount = positions.size();

    vector<int> order(robotCount);
    iota(order.begin(), order.end(), 0);

    // Robots at the front move first.
    sort(order.begin(), order.end(), [&](int a, int b) {
        int ra = positions[a] / cols;
        int ca = positions[a] % cols;

        int rb = positions[b] / cols;
        int cb = positions[b] % cols;

        int pa = ra * dr[direction] + ca * dc[direction];
        int pb = rb * dr[direction] + cb * dc[direction];

        return pa > pb;
    });

    vector<bool> occupied(rows * cols, false);

    for (int pos : positions) {
        occupied[pos] = true;
    }

    for (int id : order) {
        int current = positions[id];

        int r = current / cols;
        int c = current % cols;

        int nr = r + dr[direction];
        int nc = c + dc[direction];

        occupied[current] = false;

        if (nr >= 0 && nr < rows &&
            nc >= 0 && nc < cols &&
            board[nr][nc] != '#') {

            int next = nr * cols + nc;

            if (!occupied[next]) {
                positions[id] = next;
            }
        }

        occupied[positions[id]] = true;
    }

    // Robot identities do not matter.
    sort(positions.begin(), positions.end());

    return positions;
}

// Precomputed distance from each shelter to every cell.
vector<vector<int>> getShelterDistances(
    vector<string>& board,
    vector<pair<int, int>>& shelters
) {
    int rows = board.size();
    int cols = board[0].size();

    vector<vector<int>> allDistances;

    for (auto [sr, sc] : shelters) {
        vector<vector<int>> distance(
            rows, vector<int>(cols, -1)
        );

        queue<pair<int, int>> q;

        q.push({sr, sc});
        distance[sr][sc] = 0;

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr < 0 || nr >= rows ||
                    nc < 0 || nc >= cols) {
                    continue;
                }

                if (board[nr][nc] == '#') continue;
                if (distance[nr][nc] != -1) continue;

                distance[nr][nc] = distance[r][c] + 1;
                q.push({nr, nc});
            }
        }

        vector<int> flat;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                flat.push_back(distance[r][c]);
            }
        }

        allDistances.push_back(flat);
    }

    return allDistances;
}

// Check whether robots can be assigned distinct shelters
// within the given maximum distance.
bool canMatch(vector<vector<int>>& distances, int limit) {
    int n = distances.size();
    int m = distances[0].size();

    vector<int> shelterMatch(m, -1);

    function<bool(int, vector<bool>&)> dfs =
        [&](int robot, vector<bool>& visited) {

        for (int j = 0; j < m; j++) {
            if (visited[j] || distances[robot][j] == -1 ||
                distances[robot][j] > limit) {
                continue;
            }

            visited[j] = true;

            if (shelterMatch[j] == -1 ||
                dfs(shelterMatch[j], visited)) {

                shelterMatch[j] = robot;
                return true;
            }
        }

        return false;
    };

    for (int i = 0; i < n; i++) {
        vector<bool> visited(m, false);

        if (!dfs(i, visited)) {
            return false;
        }
    }

    return true;
}

// A* heuristic using distinct-shelter assignment.
int heuristic(
    vector<int>& positions,
    vector<vector<int>>& shelterDistances
) {
    int robotCount = positions.size();
    int shelterCount = shelterDistances.size();

    vector<vector<int>> distances(
        robotCount,
        vector<int>(shelterCount, INT_MAX)
    );

    int low = 0;
    int high = 0;

    for (int i = 0; i < robotCount; i++) {
        for (int j = 0; j < shelterCount; j++) {
            int d = shelterDistances[j][positions[i]];

            distances[i][j] = d;

            if (d != -1) {
                high = max(high, d);
            }
        }
    }

    if (!canMatch(distances, high)) {
        return INT_MAX;
    }

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (canMatch(distances, mid)) {
            high = mid;
        }
        else {
            low = mid + 1;
        }
    }

    return low;
}

// A* search for Part 2.
long long solvePart2(vector<string>& board) {
    int rows = board.size();
    int cols = board[0].size();

    vector<int> robots;
    vector<pair<int, int>> shelters;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == '@') {
                robots.push_back(r * cols + c);
            }
            else if (board[r][c] == 'S') {
                shelters.push_back({r, c});
            }
        }
    }

    if (robots.empty() || robots.size() != shelters.size()) {
        return -1;
    }

    sort(robots.begin(), robots.end());

    if (isGoal(board, robots)) {
        return 0;
    }

    vector<vector<int>> shelterDistances =
        getShelterDistances(board, shelters);

    int startH = heuristic(robots, shelterDistances);

    if (startH == INT_MAX) {
        return -1;
    }

    struct Node {
        vector<int> positions;
        int g;
        int h;
    };

    struct Compare {
        bool operator()(const Node& a, const Node& b) const {
            if (a.g + a.h != b.g + b.h) {
                return a.g + a.h > b.g + b.h;
            }

            return a.h > b.h;
        }
    };

    priority_queue<Node, vector<Node>, Compare> pq;

    unordered_map<string, int> bestG;
    bestG.reserve(100000);

    string startKey = encodeState(robots);

    bestG[startKey] = 0;
    pq.push({robots, 0, startH});

    long long expanded = 0;

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        string currentKey = encodeState(current.positions);

        auto it = bestG.find(currentKey);

        if (it == bestG.end() || it->second != current.g) {
            continue;
        }

        if (isGoal(board, current.positions)) {
            return current.g;
        }

        expanded++;

        for (int direction = 0; direction < 4; direction++) {
            vector<int> nextPositions = moveRobots(
                board, current.positions, direction
            );

            if (nextPositions == current.positions) {
                continue;
            }

            int nextG = current.g + 1;

            string nextKey = encodeState(nextPositions);

            auto old = bestG.find(nextKey);

            if (old != bestG.end() && old->second <= nextG) {
                continue;
            }

            int nextH = heuristic(
                nextPositions, shelterDistances
            );

            if (nextH == INT_MAX) {
                continue;
            }

            bestG[nextKey] = nextG;

            pq.push({
                nextPositions,
                nextG,
                nextH
            });
        }

        if (expanded % 100000 == 0) {
            cerr << "Expanded: " << expanded
                 << " | Visited: " << bestG.size()
                 << " | Queue: " << pq.size()
                 << '\n';
        }
    }

    return -1;
}

// Print a potentially large product.
void printProduct(__int128 product) {
    if (product == 0) {
        cout << 0;
        return;
    }

    string answer;

    while (product > 0) {
        answer.push_back('0' + product % 10);
        product /= 10;
    }

    reverse(answer.begin(), answer.end());

    cout << answer;
}

// --------------------------------------------------
// MAIN
// --------------------------------------------------

int main() {
    ifstream file("input.txt");

    if (!file.is_open()) {
        cout << "Error opening input.txt\n";
        return 0;
    }

    vector<vector<string>> regions;
    vector<string> currentRegion;

    string line;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Also tolerate leading backslashes if present.
        if (!line.empty() && line[0] == '\\') {
            line.erase(line.begin());
        }

        if (line.empty()) {
            if (!currentRegion.empty()) {
                regions.push_back(currentRegion);
                currentRegion.clear();
            }
        }
        else {
            currentRegion.push_back(line);
        }
    }

    if (!currentRegion.empty()) {
        regions.push_back(currentRegion);
    }

    file.close();

    if (regions.empty()) {
        cout << "No regions found.\n";
        return 0;
    }

    __int128 part1Product = 1;
    __int128 part2Product = 1;

    cout << "Total regions: " << regions.size() << "\n\n";

    for (int i = 0; i < (int)regions.size(); i++) {
        cout << "Region " << i + 1 << ":\n";

        long long part1 = solveRegion(regions[i]);

        cout << "Part 1: " << part1 << '\n';

        if (part1 == -1) {
            part1Product = -1;
        }
        else if (part1Product != -1) {
            part1Product *= part1;
        }

        long long part2 = solvePart2(regions[i]);

        cout << "Part 2: " << part2 << "\n\n";

        if (part2 == -1) {
            part2Product = -1;
        }
        else if (part2Product != -1) {
            part2Product *= part2;
        }
    }

    cout << "Part 1 product: ";
    if (part1Product == -1) cout << -1;
    else printProduct(part1Product);

    cout << "\nPart 2 product: ";
    if (part2Product == -1) cout << -1;
    else printProduct(part2Product);

    cout << '\n';

    return 0;
}
