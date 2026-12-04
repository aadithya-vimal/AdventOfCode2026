#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    //Reading the input.txt file + error handling
    ifstream inputFile("input.txt");
    if (!inputFile) {
        cerr << "Error opening input.txt file." << endl;
        return 1;
    }

    //Placing the input string into a readable variable
    string s; inputFile >> s;
    int answer = 0;

    //Iterating through each char, taking it as next instruction set
    //Processing each instruction iteratively
    //roygbv
    //Holding our main string
    string colors = "roygbv";
    int current = 0;
    for(int i=0; i<int(s.length()); i++){
        //Holding an indexing variable
        int target = colors.find(s[i]);
        int distance = (target - current + 6) % 6;
        if(distance == 0) distance=6;

        //Updating answer variable
        answer += distance;
        current = target;
    }
    //Return the final answer
    cout << "The distance the robot would travel: " << answer << endl;
    return 0;
}
