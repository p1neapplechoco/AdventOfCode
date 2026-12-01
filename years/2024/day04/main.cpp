#include "../../../tools/puzzle_input.hpp"

#include <iostream>
#include <iterator>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

int substrCount(const string &str, const string &substr)
{
    int count = 0;
    for (size_t i = 0; i + substr.size() <= str.size(); i++)
    {
        size_t m = 0;
        size_t n = i;
        for (size_t j = 0; j < substr.size(); j++)
        {
            if (str[n] == substr[j])
                m++;
            n++;
        }
        if (m == substr.size())
            count++;
    }
    return count;
}

int helperXMAS(const vector<string> &content, int x, int y)
{
    string check = "";

    const int directions[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

    for (auto &dir : directions)
    {
        for (int i = 0; i < 4; i++)
        {
            int nx = x + dir[0] * i;
            int ny = y + dir[1] * i;

            if (nx >= 0 && nx < ssize(content) && ny >= 0 && ny < ssize(content[nx]))
                check += content[nx][ny];
        }
    }

    return substrCount(check, "XMAS");
}

int countXMAS(const vector<string> &content)
{
    int m = content.size();

    int res = 0;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < ssize(content[i]); j++)
            if (content[i][j] == 'X')
                res += helperXMAS(content, i, j);

    return res;
}

int helperMAS(const vector<string> &content, int x, int y)
{
    string check = "";

    const int directions[4][2] = {{1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

    for (auto &dir : directions)
    {
        for (int i = -1; i <= 1; i++)
        {
            int nx = x + dir[0] * i;
            int ny = y + dir[1] * i;

            if (nx >= 0 && nx < ssize(content) && ny >= 0 && ny < ssize(content[nx]))
                check += content[nx][ny];
        }
    }
    return substrCount(check, "MAS") >= 2;
}

int countMAS(const vector<string> &content)
{
    int m = content.size();

    int res = 0;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < ssize(content[i]); j++)
            if (content[i][j] == 'A')
                res += helperMAS(content, i, j);

    return res;
}

int main()
{
    istringstream input(aoc::read_input());
    vector<string> content;
    string line;
    while (getline(input, line))
        content.push_back(line);
    cout << countXMAS(content) << '\n';
    cout << countMAS(content) << '\n';
}
