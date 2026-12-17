
#include <bits/stdc++.h>
using namespace std;

struct Instruction
{
    char op;
    long long val;
    bool hasCond;
    char cmp;
    long long y;
};

int main()
{
    ifstream file("input.txt");
    string line;

    long long acc = 2026;

    vector<Instruction> v;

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
        bool hasCond = false;
        char condition = ' ';

        if(ss >> cond)
        {
            ss >> condAcc >> cmp >> y;

            hasCond = true;
            condition = (cmp == "<" ? '<' : '>');

            if(cmp == "<" && acc >= y) run = false;
            if(cmp == ">" && acc <= y) run = false;
        }

        // Store instruction for Part 2
        Instruction ins;
        ins.op = op[0];
        ins.val = (op == "+" ? stoll(d) : stoll(c));
        ins.hasCond = hasCond;
        ins.cmp = condition;
        ins.y = hasCond ? y : 0;

        v.push_back(ins);

        // Execute instruction
        if(run)
        {
            if(c == "acc")
                acc += stoll(d);
            else
                acc = stoll(c) - acc;
        }
    }

    // Part 1
    cout << "Part 1: Location ID: " << acc << endl;

    // Start with the required final value
    vector<pair<long long, long long>> ranges;
    ranges.push_back({2026, 2026});

    // Run the instructions backwards
    for(int i = (int)v.size() - 1; i >= 0; i--)
    {
        Instruction ins = v[i];

        vector<pair<long long, long long>> next;

        for(auto [l, r] : ranges)
        {
            // The instruction was skipped
            if(ins.hasCond)
            {
                long long nl = l, nr = r;

                if(ins.cmp == '<')
                    nl = max(nl, ins.y);
                else
                    nr = min(nr, ins.y);

                if(nl <= nr)
                    next.push_back({nl, nr});
            }

            // The instruction was executed
            long long nl, nr;

            if(ins.op == '+')
            {
                nl = l - ins.val;
                nr = r - ins.val;
            }
            else
            {
                nl = ins.val - r;
                nr = ins.val - l;
            }

            // Check condition
            if(ins.hasCond)
            {
                if(ins.cmp == '<')
                    nr = min(nr, ins.y - 1);
                else
                    nl = max(nl, ins.y + 1);
            }

            if(nl <= nr)
                next.push_back({nl, nr});
        }

        // Merge overlapping ranges
        sort(next.begin(), next.end());

        ranges.clear();

        for(auto [l, r] : next)
        {
            if(ranges.empty() || l > ranges.back().second + 1)
                ranges.push_back({l, r});
            else
                ranges.back().second = max(ranges.back().second, r);
        }
    }

    // Count all possible location IDs
    long long ans = 0;

    for(auto [l, r] : ranges)
        ans += r - l + 1;

    // Part 2
    cout << "Part 2: Total location IDs: " << ans << endl;

    return 0;
}
