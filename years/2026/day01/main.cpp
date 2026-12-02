// Advent of Code 2026, day 1 | https://adventofcode.com/2026/day/1
#include <bits/stdc++.h>

using namespace std;
using Lines = vector<string>;

typedef long long ll;

auto part1([[maybe_unused]] const Lines &input)
{
    unordered_map<int, int> mp;

    for (auto &e : input)
    {
        mp[stoi(e)] += 1;
    }

    priority_queue<pair<int, int>> pq;

    for (auto &e : mp)
    {
        pq.push({e.second, e.first});
    }

    ll res = 1;

    for (int i = 0; i < 3; i++)
    {
        res *= pq.top().second;
        pq.pop();
    }

    return res;
}

auto part2([[maybe_unused]] const Lines &input)
{
    unordered_map<int, int> mp;

    for (auto &e : input)
    {
        mp[stoi(e)] += 1;
    }

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    for (auto &e : mp)
    {
        pq.push({e.second, e.first});
    }

    ll res = 1;

    for (int i = 0; i < 3; i++)
    {
        res *= pq.top().second;
        pq.pop();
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

    cout << part1(input) << '\n';
    cout << part2(input) << '\n';
}
