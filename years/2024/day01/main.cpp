#include "../../../tools/puzzle_input.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

void readPart1(istream &input, vector<int> &, vector<int> &);
void readPart2(istream &input, vector<int> &, map<int, int> &);
void countingSort(vector<int> &);

ll part1(istream &input);
ll part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

ll part1(istream &input)
{
    vector<int> arr_1;
    vector<int> arr_2;

    readPart1(input, arr_1, arr_2);

    countingSort(arr_1);
    countingSort(arr_2);

    ll res = 0;
    int n = arr_1.size();
    for (int i = 0; i < n; i++)
        res += abs(arr_1[n - i - 1] - arr_2[n - i - 1]);
    return res;
}

ll part2(istream &input)
{
    vector<int> arr;
    map<int, int> mp;

    readPart2(input, arr, mp);

    ll res = 0;
    for (int e : arr)
        res += e * mp[e];

    return res;
}

void readPart1(istream &input, vector<int> &arr_1, vector<int> &arr_2)
{
    int left, right;
    while (input >> left >> right)
    {
        arr_1.push_back(left);
        arr_2.push_back(right);
    }
}

void readPart2(istream &input, vector<int> &arr, map<int, int> &mp)
{
    int left, right;
    while (input >> left >> right)
    {
        arr.push_back(left);
        mp[right]++;
    }
}

void countingSort(vector<int> &arr)
{
    int n = arr.size();
    if (arr.empty())
        return;
    int max_ele = arr[0];
    for (int i = 0; i < n; i++)
        if (arr[i] > max_ele)
            max_ele = arr[i];

    vector<int> count_arr(max_ele + 1);

    for (int i = 0; i < n; i++)
        count_arr[arr[i]]++;

    for (int i = 1; i < max_ele + 1; i++)
        count_arr[i] += count_arr[i - 1];

    vector<int> new_arr(n); // for output

    for (int i = n - 1; i >= 0; i--)
        new_arr[count_arr[arr[i]]-- - 1] = arr[i];

    for (int i = 0; i < n; i++)
        arr[i] = new_arr[i];
}
