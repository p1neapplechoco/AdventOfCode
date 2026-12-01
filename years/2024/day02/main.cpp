#include "../../../tools/puzzle_input.hpp"

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdlib>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

bool isSafePart1(const vector<int> &nums);
bool isSafePart2(const vector<int> &nums);

int main()
{
    istringstream input(aoc::read_input());
    string line;
    int part1 = 0, part2 = 0;
    while (getline(input, line))
    {
        istringstream report(line);
        vector<int> nums;
        int level;
        while (report >> level)
            nums.push_back(level);
        if (nums.empty())
            continue;
        part1 += isSafePart1(nums);
        part2 += isSafePart2(nums);
    }
    cout << part1 << '\n' << part2 << '\n';
}

bool isSafePart1(const vector<int> &nums)
{
    if (nums.size() < 2)
        return true;
    if (nums[1] == nums[0])
        return false;

    bool isAscending = (nums[1] - nums[0] > 0);

    for (size_t i = 0; i + 1 < nums.size(); i++)
    {
        int d = nums[i + 1] - nums[i];
        bool check = d > 0;
        if (abs(d) < 1 || abs(d) > 3 || check != isAscending)
            return false;
    }

    return true;
}

bool isSafePart2(const vector<int> &nums)
{

    if (isSafePart1(nums))
        return true;
    else
        for (size_t i = 0; i < nums.size(); i++)
        {
            vector<int> tmp = nums;
            tmp.erase(tmp.begin() + i);
            if (isSafePart1(tmp))
                return true;
        }
    return false;
}
