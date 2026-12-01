# Advent of Code

```text
             *                      .         (
     .      /\           *                     )
           /  \      /\                  _____[_]_
      /\  /____\    /  \       .        /________/\
     /__\   ||     /____\               |  []  []| |
  __________||_______||_________________|___[]___|_/____
```

A C++20 workbench for Advent of Code. Every season uses `years/YYYY/dayDD/`.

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
2. Paste your personal puzzle input into the empty `input.txt` created by `./aoc init` and run `./aoc run`. Answers go to standard output, one per line. Timing goes to standard error.
3. When you unlock Part 2, implement `part2`, add the second expected answer on the next line, and run `./aoc check` again.

Pass a day to stay in the current season (`./aoc init 2`), or a year and day to revisit an older puzzle (`./aoc init 2024 6`). The same arguments work with `run`, `watch`, `check`, and `fetch`. Running `init` after a fresh clone restores missing local files and preserves your edits. Set `CXX=clang++` or `CXX=g++` to select a compiler. Watch mode runs on Linux, macOS, or WSL.

<details>
<summary>Download a personal input from the terminal</summary>

`./aoc fetch` fills an empty or missing `input.txt` and keeps any input you've already saved. It reads the `session` cookie from your logged-in Advent of Code browser session through the `AOC_SESSION` environment variable. In Bash, enter its value at the hidden prompt.

```bash
read -rsp 'Advent of Code session: ' AOC_SESSION && echo
AOC_SESSION="$AOC_SESSION" ./aoc fetch
unset AOC_SESSION
```

Inputs and sample files are local to each checkout. The official site hosts the puzzle text. [Advent of Code FAQ](https://adventofcode.com/about#faq_copying)

</details>

## Previous Decembers

| Season | Days in the workbench | Original source |
| --- | --- | --- |
| [2025](years/2025) | 1–7 in C++, plus [Day 3 in Python](years/2025/day03/main.py) | [aoc2025 · `4c8e711`](https://github.com/p1neapplechoco/aoc2025/tree/4c8e711b6b1755c4be4927f8dcc848c746f2cbc8) |
| [2024](years/2024) | 1–5 and 7–15 in C++, plus the [original template](years/2024/template.cpp) | [advent_of_code_2024 · `9ee354a`](https://github.com/p1neapplechoco/advent_of_code_2024/tree/9ee354a7ecd198e8836a641c029774b2c6e41d36) |

To revisit a day, initialize its local example files, then use the same commands as for today's puzzle.

```sh
./aoc init 2024 2
./aoc run 2024 2          # Reads years/2024/day02/input.txt
./aoc check 2024 2        # Checks sample.txt against sample.expected
./aoc calendar 2024       # Shows existing workspaces and open days
```

The Python version also reads standard input. From the repository root, run `python3 years/2025/day03/main.py < years/2025/day03/input.txt`.

2025 Day 5 Part 2 is still `pending`. The 2024 Day 14 solver uses the example board with `--sample` or `check` and the full board for a personal input. Its original tree search looks for a vertical run of 17 robots and reports `pending` when that pattern never appears.

The original source snapshots are also available together in the [first import commit](https://github.com/p1neapplechoco/AdventOfCode/tree/552e55e84accaf43ae4212b673368025a9722d1e/archive). If you're updating another checkout, personal inputs from `archive/2024/day_N/input.txt` or `archive/2025/data/N.txt` belong in the matching `years/YYYY/dayDD/input.txt`.
