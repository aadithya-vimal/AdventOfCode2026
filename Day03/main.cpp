#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

long long numberOfSquares(vector<string>& grid){
    long long answer = 0;
    if(grid.empty()) return 0;
    int rows = grid.size();
    int cols = grid[0].size();
    //Iterating through all the rows and columns
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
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

int main() {
    //Taking input and storing in a vector for 2D accessing
    vector<string> grid;
    string line;
    ifstream inputFile("input.txt");
    while (inputFile >> line) {
        grid.push_back(line);
    }

    //Initializing answer variable and displaying answer
    long long answer = numberOfSquares(grid);
    cout << "The number of squares in the original grid is: " << answer << endl;
    return 0;
}
