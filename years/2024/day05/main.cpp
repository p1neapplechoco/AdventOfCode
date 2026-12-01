#include "../../../tools/puzzle_input.hpp"

#include <iostream>
#include <array>
#include <vector>
#include <string>

using namespace std;

typedef long long ll;
typedef unsigned long long ull;

using Rules = array<array<int, 100>, 100>;

void readPages(istream &input, vector<vector<int>> &, Rules &);

int part1(istream &input);
int part2(istream &input);

int main()
{
    aoc::run(part1, part2);
}

void readPages(istream &input, vector<vector<int>> &page_numbers, Rules &rules)
{
    string line;

    while (getline(input, line))
        if (line.empty())
            break;
        else
        {
            int first = stoi(line.substr(0, line.find('|')));
            int second = stoi(line.substr(line.find('|') + 1));
            rules[first][second]++;
        }

    while (getline(input, line))
    {
        vector<int> page;
        size_t i = 0;
        string tmp;

        while (i < line.size())
        {
            if (line[i] == ',')
            {
                page.push_back(stoi(tmp));
                tmp.clear();
            }
            else
                tmp += line[i];
            i++;
        }

        page.push_back(stoi(tmp));
        tmp.clear();

        page_numbers.push_back(page);
    }
    return;
}

int checkPart1(vector<int> &page, Rules &rules)
{
    for (size_t i = 1; i < page.size(); i++)
        if (!rules[page[i - 1]][page[i]])
            return 0;
    return page[page.size() / 2];
}

int part1(istream &input)
{
    int res = 0;
    Rules rules{};

    vector<vector<int>> page_numbers;

    readPages(input, page_numbers, rules);

    for (vector<int> &page : page_numbers)
        res += checkPart1(page, rules);

    return res;
}

int checkPart2(vector<int> &page, Rules &rules)
{

    if (checkPart1(page, rules))
        return 0;

    int n = page.size();

    // for (int &e : page)
    //     cout << e << " ";
    // cout << endl;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (rules[page[i]][page[j]])
                swap(page[i], page[j]);

    for (int i = 0; i < n / 2; i++)
        swap(page[i], page[n - i - 1]);

    // for (int &e : page)
    //     cout << e << " ";
    // cout << endl;

    return page[n / 2];
}

int part2(istream &input)
{
    int res = 0;
    Rules rules{};

    vector<vector<int>> page_numbers;

    readPages(input, page_numbers, rules);

    for (vector<int> &page : page_numbers)
        res += checkPart2(page, rules);

    return res;
}
