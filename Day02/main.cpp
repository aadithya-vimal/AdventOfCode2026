#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

int findDistance(string s){
    //Iterating through each char, taking it as next instruction set
    //Processing each instruction iteratively
    //roygbv
    //Holding our main string
    int answer = 0;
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
    return answer;
}

string rearrangeInstructions(string s){
    string finalString = "";
    //Using unordered map to track each characters frequency
    unordered_map<char, int> frequency;
    for(int i=0; i<int(s.length()); i++){
        frequency[s[i]]++;
    }
    
    //Placing the final string according to pre-determined order
    string order = "rvbgyo";
    for(int j=0; j<int(order.length()); j++){
        int noOfChars = 0;
        if(frequency.find(order[j]) != frequency.end()) noOfChars = frequency[order[j]];
        while(noOfChars > 0){
            finalString += order[j];
            noOfChars -= 1;
        }
    }
    return finalString;
}

int main() {
    //Reading the input.txt file + error handling
    ifstream inputFile("input.txt");
    if (!inputFile) {
        cerr << "Error opening input.txt file." << endl;
        return 1;
    }

    //Placing the input string into a readable variable, finding first answer
    string s1; inputFile >> s1;
    int answer1 = findDistance(s1);    

    //Taking the original string, modifying and passing to find distance
    string s2 = rearrangeInstructions(s1);
    int answer2 = findDistance(s2);

    //Printing final answers
    cout << "The answer in the first unmodified case: " << answer1 << endl;
    cout << "The answer in the second modified case: " << answer2 << endl;
    return 0;
}
