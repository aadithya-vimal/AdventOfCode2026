
#include <bits/stdc++.h>
using namespace std;

enum Type {
    VERTICAL,
    HORIZONTAL,
    F_SHAPE,
    SEVEN_SHAPE,
    L_SHAPE,
    J_SHAPE
};

int dr[] = {-1, 0, 1, 0};
int dc[] = {0, 1, 0, -1};

int connections[6][4] = {
    {1, 0, 1, 0}, // |
    {0, 1, 0, 1}, // -
    {0, 1, 1, 0}, // F
    {0, 0, 1, 1}, // 7
    {1, 1, 0, 0}, // L
    {1, 0, 0, 1}  // J
};

int printTime[] = {2, 3, 5, 7, 11, 13};

int getType(char ch) {
    if (ch == '|') return VERTICAL;
    if (ch == '-') return HORIZONTAL;
    if (ch == 'F') return F_SHAPE;
    if (ch == '7') return SEVEN_SHAPE;
    if (ch == 'L') return L_SHAPE;
    if (ch == 'J') return J_SHAPE;
    return -1;
}

char getCharacter(int type) {
    if (type == VERTICAL) return '|';
    if (type == HORIZONTAL) return '-';
    if (type == F_SHAPE) return 'F';
    if (type == SEVEN_SHAPE) return '7';
    if (type == L_SHAPE) return 'L';
    if (type == J_SHAPE) return 'J';
    return '?';
}

// -------------------- PART 1 --------------------

long long solvePart1(vector<string> board) {
    int rows = board.size();
    int cols = board[0].size();

    // Each bit represents a possible tile type.
    vector<vector<int>> possibilities(
        rows, vector<int>(cols, 0)
    );

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == '#') {
                possibilities[r][c] = 0;
            }
            else if (board[r][c] == '.') {
                possibilities[r][c] = (1 << 6) - 1;
            }
            else {
                int type = getType(board[r][c]);
                possibilities[r][c] = (1 << type);
            }
        }
    }

    bool changed = true;

    while (changed) {
        changed = false;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                int current = possibilities[r][c];

                if (current == 0) continue;

                for (int type = 0; type < 6; type++) {
                    if (!(current & (1 << type))) continue;

                    bool valid = true;

                    for (int direction = 0; direction < 4; direction++) {
                        int nr = r + dr[direction];
                        int nc = c + dc[direction];

                        bool needsConnection =
                            connections[type][direction];

                        if (nr < 0 || nr >= rows ||
                            nc < 0 || nc >= cols) {

                            if (needsConnection) valid = false;
                            continue;
                        }

                        int neighbour = possibilities[nr][nc];

                        if (neighbour == 0) {
                            if (needsConnection) valid = false;
                            continue;
                        }

                        bool foundSupport = false;

                        for (int nextType = 0; nextType < 6; nextType++) {
                            if (!(neighbour & (1 << nextType))) continue;

                            if (connections[nextType][(direction + 2) % 4]
                                == needsConnection) {

                                foundSupport = true;
                                break;
                            }
                        }

                        if (!foundSupport) {
                            valid = false;
                            break;
                        }
                    }

                    if (!valid) {
                        possibilities[r][c] &= ~(1 << type);
                        changed = true;
                    }
                }
            }
        }
    }

    long long answer = 0;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int possible = possibilities[r][c];

            if (possible == 0) continue;

            if ((possible & (possible - 1)) == 0) {
                int type = __builtin_ctz(possible);

                answer += 1LL * printTime[type] *
                          (1 + r + 1000LL * c);
            }
        }
    }

    return answer;
}

// -------------------- PART 2 --------------------

struct Edge {
    int u, v;
    int dirU, dirV;
};

vector<Edge> edges;
vector<vector<pair<int, int>>> adj;
vector<pair<int, int>> positions;
vector<vector<int>> vertexId;

int rows, cols;
int totalVertices;

bool propagate(vector<signed char>& state) {
    bool changed = true;

    while (changed) {
        changed = false;

        for (int vertex = 0; vertex < totalVertices; vertex++) {
            int selected = 0;
            int undecided = 0;

            for (auto [edgeId, direction] : adj[vertex]) {
                if (state[edgeId] == 1) selected++;
                else if (state[edgeId] == -1) undecided++;
            }

            if (selected > 2 || selected + undecided < 2) {
                return false;
            }

            if (selected == 2) {
                for (auto [edgeId, direction] : adj[vertex]) {
                    if (state[edgeId] == -1) {
                        state[edgeId] = 0;
                        changed = true;
                    }
                }
            }
            else if (selected + undecided == 2) {
                for (auto [edgeId, direction] : adj[vertex]) {
                    if (state[edgeId] == -1) {
                        state[edgeId] = 1;
                        changed = true;
                    }
                }
            }
        }
    }

    return true;
}

bool checkCycles(const vector<signed char>& state) {
    vector<int> visited(totalVertices, 0);

    for (int start = 0; start < totalVertices; start++) {
        if (visited[start]) continue;

        queue<int> q;
        q.push(start);
        visited[start] = 1;

        int componentSize = 0;
        bool closed = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            componentSize++;

            int selected = 0;
            int undecided = 0;

            for (auto [edgeId, direction] : adj[u]) {
                if (state[edgeId] == 1) {
                    selected++;

                    int v = (edges[edgeId].u == u)
                                ? edges[edgeId].v
                                : edges[edgeId].u;

                    if (!visited[v]) {
                        visited[v] = 1;
                        q.push(v);
                    }
                }
                else if (state[edgeId] == -1) {
                    undecided++;
                }
            }

            if (selected != 2 || undecided != 0) {
                closed = false;
            }
        }

        if (closed && componentSize != totalVertices) {
            return false;
        }
    }

    // Check that all vertices can still be connected.
    fill(visited.begin(), visited.end(), 0);

    queue<int> q;
    q.push(0);
    visited[0] = 1;

    int reachable = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        reachable++;

        for (auto [edgeId, direction] : adj[u]) {
            if (state[edgeId] == 0) continue;

            int v = (edges[edgeId].u == u)
                        ? edges[edgeId].v
                        : edges[edgeId].u;

            if (!visited[v]) {
                visited[v] = 1;
                q.push(v);
            }
        }
    }

    return reachable == totalVertices;
}

bool isSolved(const vector<signed char>& state) {
    for (int vertex = 0; vertex < totalVertices; vertex++) {
        int selected = 0;

        for (auto [edgeId, direction] : adj[vertex]) {
            if (state[edgeId] == 1) selected++;
            else if (state[edgeId] == -1) return false;
        }

        if (selected != 2) return false;
    }

    return true;
}

bool solve(vector<signed char>& state) {
    if (!propagate(state)) return false;

    if (!checkCycles(state)) return false;

    if (isSolved(state)) return true;

    int chosenEdge = -1;
    int bestCount = INT_MAX;

    // Branch from the vertex with the fewest undecided edges.
    for (int vertex = 0; vertex < totalVertices; vertex++) {
        vector<int> undecidedEdges;

        for (auto [edgeId, direction] : adj[vertex]) {
            if (state[edgeId] == -1) {
                undecidedEdges.push_back(edgeId);
            }
        }

        if (!undecidedEdges.empty() &&
            (int)undecidedEdges.size() < bestCount) {

            bestCount = undecidedEdges.size();
            chosenEdge = undecidedEdges[0];
        }
    }

    if (chosenEdge == -1) return false;

    vector<signed char> nextState = state;

    // First try including the edge.
    nextState[chosenEdge] = 1;

    if (solve(nextState)) {
        state = nextState;
        return true;
    }

    // Then try excluding the edge.
    nextState = state;
    nextState[chosenEdge] = 0;

    if (solve(nextState)) {
        state = nextState;
        return true;
    }

    return false;
}

long long solvePart2(vector<string> board) {
    rows = board.size();
    cols = board[0].size();

    totalVertices = 0;
    edges.clear();
    adj.clear();
    positions.clear();

    vertexId.assign(rows, vector<int>(cols, -1));

    // Assign IDs to every non-obstacle tile.
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == '#') continue;

            vertexId[r][c] = totalVertices++;
            positions.push_back({r, c});
        }
    }

    adj.resize(totalVertices);

    // Create edges between adjacent trace tiles.
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (vertexId[r][c] == -1) continue;

            int u = vertexId[r][c];

            if (c + 1 < cols && vertexId[r][c + 1] != -1) {
                int v = vertexId[r][c + 1];

                int edgeId = edges.size();
                edges.push_back({u, v, 1, 3});

                adj[u].push_back({edgeId, 1});
                adj[v].push_back({edgeId, 3});
            }

            if (r + 1 < rows && vertexId[r + 1][c] != -1) {
                int v = vertexId[r + 1][c];

                int edgeId = edges.size();
                edges.push_back({u, v, 2, 0});

                adj[u].push_back({edgeId, 2});
                adj[v].push_back({edgeId, 0});
            }
        }
    }

    // -1 = undecided, 0 = absent, 1 = selected.
    vector<signed char> state(edges.size(), -1);

    // Apply the already-known tile connections.
    for (int vertex = 0; vertex < totalVertices; vertex++) {
        auto [r, c] = positions[vertex];

        int type = getType(board[r][c]);

        if (type == -1) continue;

        for (auto [edgeId, direction] : adj[vertex]) {
            int required = connections[type][direction];

            if (state[edgeId] != -1 &&
                state[edgeId] != required) {
                return -1;
            }

            state[edgeId] = required;
        }

        // A required connection cannot point outside the board
        // or into an obstruction.
        for (int direction = 0; direction < 4; direction++) {
            if (!connections[type][direction]) continue;

            int nr = r + dr[direction];
            int nc = c + dc[direction];

            if (nr < 0 || nr >= rows ||
                nc < 0 || nc >= cols ||
                vertexId[nr][nc] == -1) {
                return -1;
            }
        }
    }

    cout << "Part 2: solving single circuit...\n";

    if (!solve(state)) {
        return -1;
    }

    long long answer = 0;

    // Reconstruct each tile and calculate its print time.
    for (int vertex = 0; vertex < totalVertices; vertex++) {
        auto [r, c] = positions[vertex];

        int selectedDirections[4] = {0, 0, 0, 0};

        for (auto [edgeId, direction] : adj[vertex]) {
            if (state[edgeId] == 1) {
                selectedDirections[direction] = 1;
            }
        }

        int foundType = -1;

        for (int type = 0; type < 6; type++) {
            bool matches = true;

            for (int direction = 0; direction < 4; direction++) {
                if (connections[type][direction] !=
                    selectedDirections[direction]) {
                    matches = false;
                    break;
                }
            }

            if (matches) {
                foundType = type;
                break;
            }
        }

        if (foundType == -1) return -1;

        answer += 1LL * printTime[foundType] *
                  (1 + r + 1000LL * c);
    }

    return answer;
}

// -------------------- MAIN --------------------

int main() {
    ifstream file("input.txt");

    if (!file.is_open()) {
        cout << "Error opening input.txt\n";
        return 0;
    }

    vector<string> board;
    string line;

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (!line.empty()) {
            board.push_back(line);
        }
    }

    file.close();

    if (board.empty()) {
        cout << "Empty input\n";
        return 0;
    }

    int cols = board[0].size();

    for (string row : board) {
        if ((int)row.size() != cols) {
            cout << "Invalid board dimensions\n";
            return 0;
        }
    }

    cout << "Board size: "
         << board.size() << " x " << cols << "\n\n";

    // Part 1
    long long part1 = solvePart1(board);

    cout << "Part 1: " << part1 << "\n";

    // Part 2
    long long part2 = solvePart2(board);

    if (part2 == -1) {
        cout << "Part 2: No solution found.\n";
    }
    else {
        cout << "Part 2: " << part2 << "\n";
    }

    return 0;
}
