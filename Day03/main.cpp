#include <iostream>
#include <vector>
#include <fstream>
#include <set>
#include <array>
#include <algorithm>
using namespace std;

long long numberOfSquaresPartOne(vector<string>& grid){
    long long answer = 0;
    if(grid.empty()) return 0;
    //Taking rows and columns
    int rows = grid.size();
    int cols = grid[0].size();

    //Iterating through all the rows and columns
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){

            //Edge case handling and main logic
            if (grid[i][j] != '#') continue;
            for(int d=1; (i+d)<rows && (j+d)<cols; d++){

                //Checking the remaining three corners. If all are squares, we add it to the answer
                if(grid[i][j + d]== '#' && grid[i + d][j]== '#' && grid[i + d][j + d]== '#'){
                    answer += 1;
                }
            }
        }
    }
    return answer;
}

long long numberOfSquaresPartTwo(vector<string>& grid){
    long long answer = 0;
    if(grid.empty()) return 0;

    //Storing all trees in a vector
    vector<pair<int,int>> trees;

    //Taking rows and columns
    int rows = grid.size();
    int cols = grid[0].size();

    //Iterating through all the rows and columns
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            if(grid[i][j] == '#'){
                trees.push_back({i, j});
            }
        }
    }

    //Storing unique squares to avoid duplicate counting
    set<array<pair<int,int>, 4>> squares;

    //Iterating through all possible pairs of trees
    for(int i=0; i<trees.size(); i++){
        for(int j=i+1; j<trees.size(); j++){
            int r1 = trees[i].first;
            int c1 = trees[i].second;
            int r2 = trees[j].first;
            int c2 = trees[j].second;

            int dr = r2-r1;
            int dc = c2-c1;

            //Checking both possible perpendicular directions
            for(int direction : {-1, 1}){
                int nr = direction * -dc;
                int nc = direction * dr;

                //Calculating the remaining two corners
                int r3 = r1+nr;
                int c3 = c1+nc;
                int r4 = r2+nr;
                int c4 = c2+nc;

                //Checking grid boundaries
                if(r3<0 || r3>=rows || c3<0 || c3>=cols ||
                   r4<0 || r4>=rows || c4<0 || c4>=cols){
                    continue;
                }

                //Checking the remaining two corners
                if(grid[r3][c3]=='#' && grid[r4][c4]=='#'){
                    array<pair<int,int>, 4> square = {{
                        {r1,c1}, {r2,c2}, {r3,c3}, {r4,c4}
                    }};

                    sort(square.begin(), square.end());
                    squares.insert(square);
                }
            }
        }
    }

    answer = squares.size();
    return answer;
}

int main() {
    //Taking input and storing in a vector for 2D accessing
    vector<string> grid;
    string line;
    ifstream inputFile("input.txt");
    while (inputFile >> line) {
        grid.push_back(line);
    }

    //Initializing answer variables and displaying answer
    long long answer1 = numberOfSquaresPartOne(grid);
    long long answer2 = numberOfSquaresPartTwo(grid);
    cout << "The number of squares in the original grid is: " << answer1 << endl;
    cout << "The number of squares in the second part is: " << answer2 << endl;
    return 0;
}
