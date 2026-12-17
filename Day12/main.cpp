#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <climits>
using namespace std;

//A port is a doorway on the outer edge of a block, stored as position * 4 + side
//Sides: 0 = top, 1 = right, 2 = bottom, 3 = left
//A block maps every useful port to the ports it can reach, along with the steps needed
typedef unordered_map<long long, vector<pair<long long, long long>>> Block;

const int dr[4] = {-1, 0, 1, 0};
const int dc[4] = {0, 1, 0, -1};

//Dijkstra from one node, returns the shortest distance to every reachable node
unordered_map<long long, long long> shortestPaths(const Block& graph, long long start){
    unordered_map<long long, long long> dist;
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
    dist[start] = 0;
    pq.push({0, start});

    while(!pq.empty()){
        auto [d, node] = pq.top();
        pq.pop();
        if(d > dist[node]) continue;

        for(const auto& [next, weight] : graph.at(node)){
            if(!dist.count(next) || d + weight < dist[next]){
                dist[next] = d + weight;
                pq.push({d + weight, next});
            }
        }
    }
    return dist;
}

//Level 0 block: BFS inside a single mundane room, between its four doorways
Block mundaneBlock(const vector<string>& grid){
    int n = grid.size();
    int mid = n / 2;
    vector<pair<int, int>> doors = {{0, mid}, {mid, n-1}, {n-1, mid}, {mid, 0}};
    Block block;

    for(int side=0; side<4; side++){
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int, int>> q;
        q.push(doors[side]);
        dist[doors[side].first][doors[side].second] = 0;

        while(!q.empty()){
            auto [r, c] = q.front();
            q.pop();
            for(int d=0; d<4; d++){
                int x = r + dr[d], y = c + dc[d];
                if(x >= 0 && x < n && y >= 0 && y < n && grid[x][y] == '.' && dist[x][y] < 0){
                    dist[x][y] = dist[r][c] + 1;
                    q.push({x, y});
                }
            }
        }

        for(int other=0; other<4; other++){
            int steps = dist[doors[other].first][doors[other].second];
            if(other != side && steps >= 0){
                block[side].push_back({other, steps});
            }
        }
    }
    return block;
}

//Build a bigger block by stitching together the smaller blocks named in the recipe
//size = number of door positions along one side of a child block
Block recursiveBlock(const vector<string>& recipe, unordered_map<char, Block>& children, long long size){
    int n = recipe.size();
    int cells = n * n;
    Block graph;
    vector<long long> edgePorts;
    unordered_map<long long, long long> parentPort;

    //A node is child port * cells + cell index
    for(int r=0; r<n; r++){
        for(int c=0; c<n; c++){
            for(const auto& [port, links] : children[recipe[r][c]]){
                int side = port % 4;
                long long node = port * cells + r * n + c;

                //Paths through the child block itself
                for(const auto& [to, steps] : links){
                    graph[node].push_back({to * cells + r * n + c, steps});
                }

                int x = r + dr[side], y = c + dc[side];
                if(x >= 0 && x < n && y >= 0 && y < n){
                    //One step through the doorway into the neighbouring block
                    long long facing = port / 4 * 4 + (side + 2) % 4;
                    if(children[recipe[x][y]].count(facing)){
                        graph[node].push_back({facing * cells + x * n + y, 1});
                    }
                } else {
                    //This doorway is on the outer edge of the parent block
                    long long pos = (side % 2 == 0 ? c : r) * size + port / 4;
                    edgePorts.push_back(node);
                    parentPort[node] = pos * 4 + side;
                }
            }
        }
    }

    //Only keep the distances between outer doorways
    Block block;
    for(long long from : edgePorts){
        unordered_map<long long, long long> dist = shortestPaths(graph, from);
        for(long long to : edgePorts){
            if(to != from && dist.count(to)){
                block[parentPort[from]].push_back({parentPort[to], dist[to]});
            }
        }
    }
    return block;
}

//Read the next non-empty line, removing any Windows line ending
bool nextLine(ifstream& file, string& line){
    while(getline(file, line)){
        if(!line.empty() && line.back() == '\r') line.pop_back();
        if(!line.empty()) return true;
    }
    return false;
}

int main() {
    //Reading the input.txt file + error handling
    ifstream inputFile("input.txt");
    if (!inputFile) {
        cerr << "Error opening input.txt file." << endl;
        return 1;
    }

    //Reading every room: its name, recursive diagram and mundane diagram
    unordered_map<char, vector<string>> recipes;
    unordered_map<char, Block> blocks;
    string line;
    while(nextLine(inputFile, line)){
        char name = line[6];

        vector<string> recipe(1);
        nextLine(inputFile, recipe[0]);
        int n = recipe[0].size();
        recipe.resize(n);
        for(int i=1; i<n; i++) nextLine(inputFile, recipe[i]);

        vector<string> grid(n);
        for(int i=0; i<n; i++) nextLine(inputFile, grid[i]);

        recipes[name] = recipe;
        blocks[name] = mundaneBlock(grid);
    }

    //The initial map is level 1, followed by eight recursive expansions
    long long size = 1;
    for(int level=1; level<=9; level++){
        unordered_map<char, Block> bigger;
        for(const auto& [name, recipe] : recipes){
            bigger[name] = recursiveBlock(recipe, blocks, size);
        }
        blocks = bigger;
        size *= recipes['T'].size();
    }

    //Cheapest path from any left doorway to any right doorway of room T
    long long answer = LLONG_MAX;
    for(const auto& [port, links] : blocks['T']){
        if(port % 4 != 3) continue;
        for(const auto& [to, steps] : links){
            if(to % 4 == 1) answer = min(answer, steps);
        }
    }

    //Returning the final answer
    if(answer == LLONG_MAX){
        cerr << "No path from the front door to the receiving department." << endl;
        return 1;
    }
    cout << "The fewest steps to the receiving department is: " << answer << endl;

    return 0;
}