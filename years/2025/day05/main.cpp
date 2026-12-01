#include "../../../tools/puzzle_input.hpp"

#include <algorithm>
#include <istream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

typedef long long ll;

ll part1(istream &input);
const char *part2(istream &);

int main()
{
    aoc::run(part1, part2);
}

bool is_fresh(vector<pair<ll, ll>> &db, ll id)
{
    vector<pair<ll, ll>> to_check;

    for (auto &e : db)
    {
        if (min(id, e.first) == e.first)
            to_check.push_back(e);
    }

    for (auto &e : to_check)
    {
        if (max(id, e.second) == e.second)
            return true;
    }
    return false;
}

ll part1(istream &input)
{
    string line;
    ll res = 0;

    vector<pair<ll, ll>> db;

    while (getline(input, line) && line != "")
    {
        stringstream ss(line);

        string s_l;
        string s_r;

        getline(ss, s_l, '-');
        getline(ss, s_r, '-');

        ll l = stoll(s_l);
        ll r = stoll(s_r);

        db.push_back({l, r});
    }

    while (getline(input, line))
    {
        ll id = stoll(line);

        if (is_fresh(db, id))
            res++;
    }

    return res;
}

const char *part2(istream &)
{
    // The original solver stopped after parsing the ranges.
    return "pending";
}
