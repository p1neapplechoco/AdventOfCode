// Advent of Code @YEAR@, day @DAY@ | https://adventofcode.com/@YEAR@/day/@DAY@
#include <iostream>
#include <string>
#include <vector>

using Lines = std::vector<std::string>;

auto part1([[maybe_unused]] const Lines& input) {
    // Return your answer here. Numbers and strings both work.
    return "pending";
}

auto part2([[maybe_unused]] const Lines& input) {
    return "pending";
}

int main() {
    Lines input;
    for (std::string line; std::getline(std::cin, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        input.push_back(line);
    }

    std::cout << part1(input) << '\n';
    std::cout << part2(input) << '\n';
}
