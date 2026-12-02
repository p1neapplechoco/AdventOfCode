// Advent of Code 2026, day 2 | https://adventofcode.com/2026/day/2
#include <bits/stdc++.h>

using namespace std;
using Lines = vector<string>;

typedef long long ll;

string waypoints = "roygbv";
unordered_map<char, int> waypoints_idxes;

void __init__()
{
    for (int i = 0; i < waypoints.length(); i++)
        waypoints_idxes[waypoints[i]] = i;
}

auto part1([[maybe_unused]] const Lines &input)
{
    string program = input[0];
    char robot_curr = 'r';
    ll res = 0;

    for (auto &step : program)
    {
        if (step == robot_curr)
            res += 6;
        else
        {
            res += (waypoints_idxes[step] - waypoints_idxes[robot_curr] + 6) % 6;
            robot_curr = step;
        }
    }

    return res;
}

auto part2([[maybe_unused]] const Lines &input)
{
    string program = input[0];

    unordered_map<char, int> mp;

    for (auto &step : program)
        mp[step] += 1;

    char robot_curr = 'r';
    ll res = 0;

    int max_steps = waypoints.length();

    for (; max_steps > 0;)
    {
        int candidate_idx = (waypoints_idxes[robot_curr] + max_steps) % 6;
        char candidate = waypoints[candidate_idx];

        if (mp[candidate] > 0)
        {
            res += max_steps;
            mp[candidate]--;

            max_steps = waypoints.length();
            robot_curr = candidate;
        }
        else
            max_steps--;
    }

    return res;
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

    __init__();

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}

/*
{r, 2}, {y, 2}, {b, 2}

robot = r
res = 0

1st: max_steps = 6

candidate_idx = (0 + 6) % 6 = 0
candidate = r

mp[candidate] -> true
-> {
    res + 0 = 0
    res + 6 * 2 = 12

    mp[r] = 0
    robot = r
}

2nd: max steps = 5
*/