#include "../../../tools/puzzle_input.hpp"

#include <iterator>
#include <map>
#include <stack>
#include <string>
#include <utility>
#include <vector>

using namespace std;

typedef long long ll;

ll part1(istream &input);
ll part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

ll part1(istream &input)
{
    string line;
    ll res = 0;

    vector<string> grid;

    while (getline(input, line))
    {
        grid.push_back(line);
    }

    if (grid.empty())
        return 0;

    ll start_pos = 0;
    for (ll i = 0; i < ssize(grid[0]); i++)
    {
        if (grid[0][i] == 'S')
        {
            start_pos = i;
            break;
        }
    }

    stack<pair<ll, ll>> st;
    st.push({start_pos, 1});

    while (!st.empty())
    {
        auto [x, y] = st.top();
        st.pop();

        if (y >= ssize(grid) || x < 0 || x >= ssize(grid[0]) || grid[y][x] == '|')
        {
            continue;
        }

        if (grid[y][x] == '^')
        {
            res++;
            st.push({x - 1, y});
            st.push({x + 1, y});
            continue;
        }
        else
        {
            st.push({x, y + 1});
        }

        grid[y][x] = '|';
    }

    return res;
}

ll count_path(vector<string> &grid, map<pair<ll, ll>, ll> &dp, ll x, ll y)
{
    if (x < 0 || x >= ssize(grid[0]))
    {
        return 0;
    }

    if (y >= ssize(grid))
    {
        return 1;
    }

    if (dp.find({x, y}) != dp.end())
    {
        return dp[{x, y}];
    }

    if (grid[y][x] == '^')
    {
        ll left = count_path(grid, dp, x - 1, y);
        ll right = count_path(grid, dp, x + 1, y);
        dp[{x, y}] = left + right;
    }
    else
    {
        dp[{x, y}] = count_path(grid, dp, x, y + 1);
    }

    return dp[{x, y}];
}

ll part2(istream &input)
{
    string line;
    ll res = 0;

    vector<string> grid;

    while (getline(input, line))
    {
        grid.push_back(line);
    }

    if (grid.empty())
        return 0;

    ll start_pos = 0;
    for (ll i = 0; i < ssize(grid[0]); i++)
    {
        if (grid[0][i] == 'S')
        {
            start_pos = i;
            break;
        }
    }

    map<pair<ll, ll>, ll> dp;
    res = count_path(grid, dp, start_pos, 1);

    return res;
}
