#include <cstdio>
#include <iostream>
#include "../../../tools/puzzle_input.hpp"
#include <string>
#include <vector>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

ll part1(istream &input);
ll part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

ll process(pair<ll, ll> A, pair<ll, ll> B, pair<ll, ll> target)
{
    ll A1 = A.first, B1 = B.first, C1 = target.first;
    ll A2 = A.second, B2 = B.second, C2 = target.second;

    ll D = A1 * B2 - A2 * B1;
    ll Dx = C1 * B2 - C2 * B1;
    ll Dy = A1 * C2 - A2 * C1;

    if (D == 0)
        return 0;

    if (Dx % D != 0 || Dy % D != 0)
        return 0;

    ll x = Dx / D;
    ll y = Dy / D;

    if (x < 0 || y < 0)
        return 0;

    return 3 * x + y;
}

ll part1(istream &input)
{
    string line;
    ll res = 0;

    while (getline(input, line))
    {
        pair<ll, ll> A, B, target;

        sscanf(line.c_str(), "Button A: X+%lld, Y+%lld", &A.first, &A.second);
        getline(input, line);
        sscanf(line.c_str(), "Button B: X+%lld, Y+%lld", &B.first, &B.second);
        getline(input, line);
        sscanf(line.c_str(), "Prize: X=%lld, Y=%lld", &target.first, &target.second);
        getline(input, line);

        res += process(A, B, target);
    }

    return res;
}

ll part2(istream &input)
{
    string line;
    ull res = 0;

    while (getline(input, line))
    {
        pair<ll, ll> A, B, target;

        sscanf(line.c_str(), "Button A: X+%lld, Y+%lld", &A.first, &A.second);
        getline(input, line);
        sscanf(line.c_str(), "Button B: X+%lld, Y+%lld", &B.first, &B.second);
        getline(input, line);
        sscanf(line.c_str(), "Prize: X=%lld, Y=%lld", &target.first, &target.second);
        getline(input, line);

        target.first += ull(1e13);
        target.second += ull(1e13);

        res += process(A, B, target);
    }

    return res;
}
