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

    //Initializaing and updating answer variables
    long long answer1 = 1;
    long long answer2 = 1;

    for(int i=0; i<3; i++){
        answer1 *= vec[i].first;
    }
    
    int count = 0;
    for(auto it = vec.rbegin(); it != vec.rend() && count < 3; it++, count++){
        answer2 *= it->first;
    }

    //Returning the final answer
    cout << "The answer from most frequent ID's is: " << answer1 << endl;
    cout << "The answer from least frequent ID's is: " << answer2 << endl;

    return 0;
}
