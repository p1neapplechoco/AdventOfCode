#include "../../../tools/puzzle_input.hpp"
#include <algorithm>
#include <vector>

using namespace std;
using ull = unsigned long long;

vector<int> expandDisk(const string &line)
{
    vector<int> disk;
    for (int i = 0; i < static_cast<int>(line.size()); i++)
    {
        int length = line[i] - '0';
        int block = i % 2 == 0 ? i / 2 : -1;
        disk.insert(disk.end(), length, block);
    }
    return disk;
}

ull checksum(const vector<int> &disk)
{
    ull result = 0;
    for (size_t i = 0; i < disk.size(); i++)
        if (disk[i] != -1)
            result += static_cast<ull>(i) * disk[i];
    return result;
}

ull part1(istream &input)
{
    string line;
    getline(input, line);
    auto disk = expandDisk(line);
    int left = 0, right = static_cast<int>(disk.size()) - 1;

    while (left < right)
    {
        while (left < right && disk[left] != -1)
            left++;
        while (left < right && disk[right] == -1)
            right--;
        if (left < right)
            swap(disk[left++], disk[right--]);
    }
    return checksum(disk);
}

ull part2(istream &input)
{
    string line;
    getline(input, line);
    auto disk = expandDisk(line);
    int right = static_cast<int>(disk.size()) - 1;
    int files = (static_cast<int>(line.size()) + 1) / 2;

    for (int file = files - 1; file >= 0; file--)
    {
        int length = line[2 * file] - '0';
        if (length == 0)
            continue;
        while (disk[right] != file)
            right--;
        int start = right - length + 1;
        right = start - 1;

        // Slide the whole file into the first gap large enough to its left.
        for (int left = 0; left < start;)
        {
            while (left < start && disk[left] != -1)
                left++;
            int end = left;
            while (end < start && disk[end] == -1)
                end++;
            if (end - left >= length)
            {
                swap_ranges(disk.begin() + start, disk.begin() + start + length, disk.begin() + left);
                break;
            }
            left = end;
        }
    }
    return checksum(disk);
}

int main()
{
    aoc::run(part1, part2);
}
