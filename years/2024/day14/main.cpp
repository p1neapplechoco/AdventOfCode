#include "../../../tools/puzzle_input.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>

using namespace std;

struct Robot
{
    int x, y, vx, vy;
};

int position(int initial, int velocity, int seconds, int size)
{
    long long coordinate = initial + static_cast<long long>(seconds) * velocity;
    return static_cast<int>((coordinate % size + size) % size);
}

long long part1(const vector<Robot> &robots, int width, int height)
{
    array<int, 4> batches{};
    for (const auto &robot : robots)
    {
        int x = position(robot.x, robot.vx, 100, width);
        int y = position(robot.y, robot.vy, 100, height);
        if (x == width / 2 || y == height / 2)
            continue;
        int quadrant = 2 * (x > width / 2) + (y > height / 2);
        batches[quadrant]++;
    }
    return 1LL * batches[0] * batches[1] * batches[2] * batches[3];
}

string part2(const vector<Robot> &robots, int width, int height)
{
    // The original tree detector looks for 17 consecutive robots in one column.
    const string streak(17, '#');
    if (height < static_cast<int>(streak.size()) || robots.size() < streak.size())
        return "pending";

    int period = lcm(width, height);
    for (int seconds = 1; seconds <= period; seconds++)
    {
        vector<string> columns(width, string(height, ' '));
        for (const auto &robot : robots)
        {
            int x = position(robot.x, robot.vx, seconds, width);
            int y = position(robot.y, robot.vy, seconds, height);
            columns[x][y] = '#';
        }
        for (const auto &column : columns)
            if (column.find(streak) != string::npos)
                return to_string(seconds);
    }
    return "pending";
}

int main()
{
    const char *sample = getenv("AOC_SAMPLE");
    bool example = sample && string(sample) == "1";
    int width = example ? 11 : 101;
    int height = example ? 7 : 103;

    vector<Robot> robots;
    istringstream input(aoc::read_input());
    for (string line; getline(input, line);)
    {
        Robot robot;
        if (sscanf(line.c_str(), "p=%d,%d v=%d,%d", &robot.x, &robot.y, &robot.vx, &robot.vy) == 4)
            robots.push_back(robot);
    }
    cout << part1(robots, width, height) << '\n';
    cout << part2(robots, width, height) << '\n';
}
