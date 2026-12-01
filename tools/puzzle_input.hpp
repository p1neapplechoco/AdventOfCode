#pragma once

#include <iostream>
#include <sstream>
#include <string>

namespace aoc {

inline std::string read_input() {
    std::string input;
    for (std::string line; std::getline(std::cin, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        input += line;
        if (!std::cin.eof()) {
            input += '\n';
        }
    }
    return input;
}

// Each part reads the same input from the beginning, including blank lines.
template <typename PartOne, typename PartTwo>
void run(PartOne part1, PartTwo part2) {
    const auto input = read_input();
    std::istringstream first(input), second(input);
    std::cout << part1(first) << '\n';
    std::cout << part2(second) << '\n';
}

} // namespace aoc
