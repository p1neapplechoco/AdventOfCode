#include "../../../tools/puzzle_input.hpp"

#include <iterator>
#include <string>
#include <vector>

using namespace std;

typedef long long ll;

ll part1(istream &input);
ll part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

bool is_accessible(vector<string> &grid, int r, int c)
{
    int count = 0;

    for (int i = ((r > 0) ? -1 : 0); i <= ((r < ssize(grid) - 1) ? 1 : 0); i++)
        for (int j = ((c > 0) ? -1 : 0); j <= ((c < ssize(grid[0]) - 1) ? 1 : 0); j++)
        {
            if (i == 0 && j == 0)
                continue;

            if (grid[r + i][c + j] == '@')
                count++;
        }

    return count < 4;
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
    for (int i = 0; i < ssize(grid); i++)
    {
        for (int j = 0; j < ssize(grid[0]); j++)
        {
            if (!(grid[i][j] == '@'))
                continue;
            if (is_accessible(grid, i, j))
            {
                res++;
            }
        }
    }

    return res;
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
    for (int i = 0; i < ssize(grid); i++)
    {
        for (int j = 0; j < ssize(grid[0]); j++)
        {
            if (!(grid[i][j] == '@'))
                continue;
            if (is_accessible(grid, i, j))
            {
                grid[i][j] = '.';
                i = 0;
                j = 0;
                res++;
                continue;
            }
        }
    }

    return res;
}
