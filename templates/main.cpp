// Advent of Code @YEAR@, day @DAY@ | https://adventofcode.com/@YEAR@/day/@DAY@
#include <bits/stdc++.h>

using namespace std;
using Lines = vector<string>;

typedef long long ll;

auto part1([[maybe_unused]] const Lines &input)
{
    // Return your answer here. Numbers and strings both work.
    return "pending";
}

auto part2([[maybe_unused]] const Lines &input)
{
    return "pending";
}

int main()
{
    Lines input;
    for (string line; getline(cin, line);)
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
        input.push_back(line);
    }

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}
