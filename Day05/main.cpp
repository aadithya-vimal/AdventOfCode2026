#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <set>
#include <queue>
using namespace std;


// Global scope Button custom datatype declaration + enum
enum ButtonType {
    APPEND,
    REPLACE,
    MULTIPLY,
    DIVIDE,
    OCTAL,
    BACKSPACE
};

struct Button {
    ButtonType type;
    int a;
    int b;
};

//Function to replace
long long replaceDigits(long long num, int a, int b) {
    if (num == 0) {
        return (a == 0) ? b : 0;
    }
    vector<int> digits;
    // Extract digits from right to left
    while (num > 0) {
        int digit = num % 10;

        if (digit == a) {
            digit = b;
        }
        digits.push_back(digit);
        num /= 10;
    }

    // Reconstruct the number in the correct order
    long long answer = 0;
    for (int i = digits.size() - 1; i >= 0; i--) {
        answer = answer * 10 + digits[i];
    }
    return answer;
}

//Function to apply button press changes
long long applyButton(long long value, Button button) {
    switch (button.type) {

        case APPEND:
            return value * 10 + button.a;

        case REPLACE:
            return replaceDigits(value, button.a, button.b);

        case MULTIPLY:
            return value * button.a;

        case DIVIDE:
            return value / button.a;

        case OCTAL: {
            if (value == 0) return 0;
            long long result = 0;
            long long place = 1;
            while (value > 0) {
                int digit = value % 8;
                result += digit * place;
                place *= 10;
                value /= 8;
            }

            return result;
        }
        case BACKSPACE:
            return value / 10;
    }
    return value;
}

//Function to get reachable nums within 3 presses
set<long long> getReachableNumbers(vector<Button>& buttons) {
    set<long long> reachable;
    set<long long> current;

    // Initial microwave display
    current.insert(0);
    reachable.insert(0);

    // Explore up to 3 button presses
    for (int press = 1; press <= 3; press++) {
        set<long long> next;

        // Explore every current number
        for (long long value : current) {

            // Apply every available button
            for (Button button : buttons) {

                long long result = applyButton(value, button);

                next.insert(result);
                reachable.insert(result);
            }
        }
        current = next;
    }
    return reachable;
}

set<long long> getAllReachableNumbers(vector<Button>& buttons) {
    set<long long> reachable;
    queue<long long> q;

    reachable.insert(0);
    q.push(0);

    while (!q.empty()) {
        long long value = q.front();
        q.pop();

        for (Button button : buttons) {
            long long result = applyButton(value, button);

            if (result > 9999) result = value;

            if (reachable.insert(result).second) {
                q.push(result);
            }
        }
    }

    return reachable;
}

//Main function
int main() {
    vector<Button> buttons = {
        {APPEND, 9, 0},
        {REPLACE, 0, 2},
        {REPLACE, 1, 9},
        {MULTIPLY, 7, 0},
        {BACKSPACE, 0, 0},
        {DIVIDE, 2, 0},
        {MULTIPLY, 8, 0},
        {APPEND, 4, 0},
        {OCTAL, 0, 0}
    };

    // Part 1: At most 3 button presses
    set<long long> part1 = getReachableNumbers(buttons);
    long long sum1 = 0;

    for (long long num : part1)
        sum1 += num;

    // Part 2: Any number of button presses
    set<long long> part2 = getAllReachableNumbers(buttons);
    long long sum2 = 0;

    for (long long num : part2)
        sum2 += num;

    cout << "Part 1: " << sum1 << endl;
    cout << "Part 2: " << sum2 << endl;

    return 0;
}