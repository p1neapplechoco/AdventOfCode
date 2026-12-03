// Advent of Code 2026, day 3 | https://adventofcode.com/2026/day/3
#include <bits/stdc++.h>

using namespace std;
using Lines = vector<string>;

typedef long long ll;

auto part1([[maybe_unused]] const Lines &input)
{
    string s{};
    int n_rows = input.size();
    int n_cols = input[0].length();

    for (auto &e : input)
        s += e;

    // cout << s << endl;

    ll res = 0;

    for (int idx = 0; idx < (int)s.length(); idx++)
    {
        if (s[idx] != '#')
            continue;

        int r = idx / n_cols;
        int c = idx % n_cols;

        for (int edge = 1; (r + edge < n_rows) && (c + edge < n_cols); edge++)
        {
            // int ul = r * n_cols + c;
            int ur = r * n_cols + (c + edge);
            int dl = (r + edge) * n_cols + c;
            int dr = (r + edge) * n_cols + (c + edge);

            if (s[ur] == '#' && s[dl] == '#' && s[dr] == '#')
            {
                res++;
            }
        }
    }

    return res;
}

auto part2([[maybe_unused]] const Lines &input)
{
    string s{};
    int n_rows = input.size();
    int n_cols = input[0].length();

    for (auto &e : input)
        s += e;

    // cout << s << endl;

    ll res = 0;

    for (int idx = 0; idx < (int)s.length(); idx++)
    {
        // if (s[idx] != '#')
        //     continue;

        int r = idx / n_cols;
        int c = idx % n_cols;

        for (int edge = 1; (r + edge < n_rows) && (c + edge < n_cols); edge++)
        {
            for (int offs = 0; offs < edge; offs++)
            {
                int ul = r * n_cols + (c + offs);
                int ur = (r + offs) * n_cols + (c + edge);
                int dl = (r - offs + edge) * n_cols + (c);
                int dr = (r + edge) * n_cols + (c - offs + edge);

                if (s[ul] == '#' && s[ur] == '#' && s[dl] == '#' && s[dr] == '#')
                {
                    res++;
                }
            }
        }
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