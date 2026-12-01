#include "../../../tools/puzzle_input.hpp"

#include <iostream>
#include <vector>
#include <string>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

ll part1(istream &input);
ll part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

bool sumOrProduct(vector<ll> &nums, ll target, ll cur, size_t idx)
{
    if (idx >= nums.size())
        return cur == target;

    return sumOrProduct(nums, target, cur + nums[idx], idx + 1) || sumOrProduct(nums, target, cur * nums[idx], idx + 1);
}

ll part1(istream &input)
{
    string line;

    ll res = 0;

    while (getline(input, line))
    {
        vector<ll> nums;
        ll target;

        size_t idx = line.find(':');
        target = stoll(line.substr(0, idx));
        idx += 2;
        string tmp = "";
        while (idx < line.length())
        {
            if (line[idx] == ' ')
            {
                nums.push_back(stoll(tmp));
                tmp.clear();
                idx++;
            }
            else
            {
                tmp += line[idx];
                idx++;
            }
        }

        nums.push_back(stoll(tmp));
        tmp.clear();

        if (sumOrProduct(nums, target, 0, 0))
            res += target;
    }
    return res;
}

bool concatenation(vector<ll> &nums, ll target, ll cur, size_t idx)
{
    if (idx >= nums.size())
        return cur == target;

    return concatenation(nums, target, cur + nums[idx], idx + 1) ||
           concatenation(nums, target, cur * nums[idx], idx + 1) ||
           concatenation(nums, target, stoll(to_string(cur) + to_string(nums[idx])), idx + 1);
}

ll part2(istream &input)
{
    string line;

    ll res = 0;

    while (getline(input, line))
    {
        vector<ll> nums;
        ll target;

        size_t idx = line.find(':');
        target = stoll(line.substr(0, idx));
        idx += 2;
        string tmp = "";
        while (idx < line.length())
        {
            if (line[idx] == ' ')
            {
                nums.push_back(stoll(tmp));
                tmp.clear();
                idx++;
            }
            else
            {
                tmp += line[idx];
                idx++;
            }
        }

        nums.push_back(stoll(tmp));
        tmp.clear();

        if (concatenation(nums, target, 0, 0))
            res += target;
    }
    return res;
}
