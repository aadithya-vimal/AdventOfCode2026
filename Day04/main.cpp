#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

//Function to check if it is a valid pattern
bool isValid(string barcode, int k){
    //Initializing character array to store the char values(slots array)
    vector<char> slots(k, '\0');

    //Main iterative loop
    for(size_t i=0; i<barcode.length(); i++){
        //Calculating instruction slot
        int slot = i % k;
        if(barcode[i] == '?') continue;

        //Assign colour if slot is empty
        if (slots[slot] == '\0') slots[slot] = barcode[i];
        else if (slots[slot] != barcode[i]) return false;
    }

    return true;
}

//Function to calculate the minimum instruction set size
int minimumInstructions(string barcode){
    for (int k = 1; k <= barcode.length(); k++){
        if(isValid(barcode, k)) return k;
    }
    return -1;
}

int main() {
    //Taking input from input.txt
    ifstream file("input.txt");
    if (!file) {
    cerr << "Error opening input.txt\n";
        return 1;
    }
    int total = 0;

    //Processing each barcode, adding result to main function variable
    string barcode;
    string bigBarcode;
    while (file >> barcode) {
        // Process each barcode, form big barcode simultaneously
        total += minimumInstructions(barcode);
        bigBarcode += barcode;
    }

    //Processing answer of the big barcode
    int bigInstructions = minimumInstructions(bigBarcode);

    //Final answer printing
    cout << "The total number of required instructions: " << total << "\n";
    cout << "The total number of required instructions for the big barcode is: " << bigInstructions << "\n";

    return 0;
}
