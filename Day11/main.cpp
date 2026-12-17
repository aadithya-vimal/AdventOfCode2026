
#include <bits/stdc++.h>
using namespace std;

int main()
{
    ifstream file("input.txt");
    string line;

    long long acc = 2026;

    // Run each instruction
    while(getline(file, line))
    {
        if(line.empty()) continue;

        stringstream ss(line);

        string a, b, c, op, d;
        string cond, condAcc, cmp;
        long long y;

        ss >> a >> b >> c >> op >> d;

        // Check condition if present
        bool run = true;

        if(ss >> cond)
        {
            ss >> condAcc >> cmp >> y;

            if(cmp == "<" && acc >= y) run = false;
            if(cmp == ">" && acc <= y) run = false;
        }

        // Execute instruction
        if(run)
        {
            if(c == "acc")
                acc += stoll(d);
            else
                acc = stoll(c) - acc;
        }
    }

    // Print final location ID
    cout << "Location ID: " << acc << endl;

    return 0;
}
