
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

        vector<long long> minimum(
            n + 1, INF
        );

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

// Solve one region.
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

    // Find the minimum total assignment cost.
    return hungarian(cost);
}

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

    __int128 product = 1;

    cout << "Total regions: " << regions.size() << "\n\n";

    for (int i = 0; i < (int)regions.size(); i++) {
        long long result = solveRegion(regions[i]);

        if (result == -1) {
            cout << "Region " << i + 1
                 << ": No valid assignment\n";
            return 0;
        }

        cout << "Region " << i + 1
             << ": " << result << "\n";

        product *= result;
    }

    // Print the potentially large product.
    cout << "\nFinal product: ";

    if (product == 0) {
        cout << 0;
    }
    else {
        string answer;

        while (product > 0) {
            answer.push_back('0' + product % 10);
            product /= 10;
        }

        reverse(answer.begin(), answer.end());

        cout << answer;
    }

    cout << "\n";

    return 0;
}
