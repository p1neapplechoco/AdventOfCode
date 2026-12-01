#include "../../../tools/puzzle_input.hpp"

#include <algorithm>
#include <istream>
#include <map>
#include <string>
#include <utility>

using namespace std;

typedef long long ll;

ll part1(istream &input);
ll part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

string max_joltage_helper(map<pair<size_t, size_t>, string> &dp, const string &bank, size_t start, size_t depth)
{
    if (depth == 0 || start >= bank.length() || depth > bank.length() - start)
        return "";

    if (dp.find({start, depth}) != dp.end())
        return dp[{start, depth}];

    dp[{start, depth}] = max(
        bank[start] + max_joltage_helper(dp, bank, start + 1, depth - 1),
        max_joltage_helper(dp, bank, start + 1, depth));

    return dp[{start, depth}];
}

string max_joltage(const string &bank, size_t depth)
{
    map<pair<size_t, size_t>, string> dp;
    return max_joltage_helper(dp, bank, 0, depth);
}

ll part1(istream &input)
{
    string line;
    ll res = 0;

    while (getline(input, line))
    {
        string a = max_joltage(line, 2);

        res += stoll(a);
    }

    return res;
}

ll part2(istream &input)
{
    string line;
    ll res = 0;

    while (getline(input, line))
    {
        string a = max_joltage(line, 12);

        res += stoll(a);
    }

    return res;
}
