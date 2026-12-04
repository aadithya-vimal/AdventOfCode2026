#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    //Reading the input.txt file + error handling
    ifstream inputFile("input.txt");
    if (!inputFile) {
        cerr << "Error opening input.txt file." << endl;
        return 1;
    }

    //Initializing the unordered map, updating frequencies of all the elements in the input file
    unordered_map<int, int> frequency;
    int num;
    while(inputFile >> num){
        frequency[num]++;
    }

    //Copy elements from unordered_map into a vector of pairs
    vector<pair<int, int>> vec(frequency.begin(), frequency.end());

    //Sorting the vector with a custom comparator
    sort(vec.begin(), vec.end(), [](const auto& a, const auto& b){
        return a.second > b.second;
    });

    //Initializaing and updating answer variable
    long long answer = 1;
    for(int i=0; i<3; i++){
        answer *= vec[i].first;
    }
    
    //Returning the final answer
    cout << answer << endl;
    return 0;
}
