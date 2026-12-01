# Advent of Code

```text
             *                      .         (
     .      /\           *                     )
           /  \      /\                  _____[_]_
      /\  /____\    /  \       .        /________/\
     /__\   ||     /____\               |  []  []| |
  __________||_______||_________________|___[]___|_/____
```

Past puzzles in the archive. A C++20 workbench for the next one.

## Open today's door

From this checkout, with Python 3.8+ and a C++20 compiler on your path, run

```sh
./aoc                    # Open the terminal calendar
./aoc init               # Prepare the latest puzzle and print its link
./aoc watch --sample     # Rebuild and run whenever you save
```

For **2026 Day 1 · Dusty Shed**, the starter is in `years/2026/day01/`.
Paste the example into `sample.txt`, then edit `part1` in `main.cpp`. It receives a vector of lines, including blank lines, and can return a number or a string. Leave `part2` as `pending` until you're ready for it. [Open the puzzle](https://adventofcode.com/2026/day/1) · [Open the starter](years/2026/day01/main.cpp)

1. Put the first expected answer in `sample.expected` and run `./aoc check`. A mismatch prints a diff showing which lines changed.
2. Save your personal puzzle input as `input.txt` in the day folder and run `./aoc run`. Answers go to standard output, one per line. Timing goes to standard error.
3. When you unlock Part 2, implement `part2`, add the second expected answer on the next line, and run `./aoc check` again.

Pass a day to stay in the current season (`./aoc init 2`), or a year and day to revisit an older puzzle (`./aoc init 2024 6`). The same arguments work with `run`, `watch`, `check`, and `fetch`. Running `init` after a fresh clone restores missing local files and preserves your edits. Set `CXX=clang++` or `CXX=g++` to select a compiler. Watch mode runs on Linux, macOS, or WSL.

<details>
<summary>Download a personal input from the terminal</summary>

`./aoc fetch` can create `input.txt` for you. It reads the `session` cookie from your logged-in Advent of Code browser session through the `AOC_SESSION` environment variable. In Bash, enter its value at the hidden prompt. Every existing input file is preserved.

```bash
read -rsp 'Advent of Code session: ' AOC_SESSION && echo
AOC_SESSION="$AOC_SESSION" ./aoc fetch
unset AOC_SESSION
```

Inputs and sample files are local to each checkout. The official site hosts the puzzle text. [Advent of Code FAQ](https://adventofcode.com/about#faq_copying)

</details>

## Previous Decembers

| Season | Days with source | Original repository snapshot |
| --- | --- | --- |
| [2025](archive/2025) | 1–7 in C++, plus a [Python version of Day 3](archive/2025/day_3/main.py) | [aoc2025 · `4c8e711`](https://github.com/p1neapplechoco/aoc2025/tree/4c8e711b6b1755c4be4927f8dcc848c746f2cbc8) |
| [2024](archive/2024) | 1–5 and 7–15 in C++, plus the [original template](archive/2024/template.cpp) | [advent_of_code_2024 · `9ee354a`](https://github.com/p1neapplechoco/advent_of_code_2024/tree/9ee354a7ecd198e8836a641c029774b2c6e41d36) |

Run `./aoc calendar 2024` to see the gaps. When you revisit a day, `init` opens a new workspace under `years/` alongside the archive.

<details>
<summary>Replay an archived solution</summary>

The archive preserves the original source files byte-for-byte. The 2024 programs read `input.txt` from their own day directory. The 2025 programs read `../data/N.txt` from theirs. Supply the corresponding input before running. For example, with `archive/2024/day_1/input.txt` in place, run

```sh
cd archive/2024/day_1
g++ -std=c++20 -O2 day1.cpp -o day1.out && ./day1.out
```

Three known issues carry over from the originals. The 2024 Day 2 parser can read past the end of a report, and the 2024 Day 7 snapshot has a broken `ll` declaration. The 2025 Day 5 source leaves Part 2 unfinished. There is an earlier compiling revision of 2024 Day 7. [View that revision](https://github.com/p1neapplechoco/advent_of_code_2024/blob/eb22708564134dddefd8cfc54a65d467665dd716/day_7/day7.cpp)

</details>
