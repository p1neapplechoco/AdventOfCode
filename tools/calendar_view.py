from datetime import date
import os
import sys

from .season import event_length


def show_calendar(root, year, today):
    """Render the local workspaces and archived sources for one event."""
    color = sys.stdout.isatty() and "NO_COLOR" not in os.environ and os.environ.get("TERM") != "dumb"

    def tint(value, code):
        return f"\033[{code}m{value}\033[0m" if color else value

    print(tint(f"  Advent of Code  /  December {year}", "1;32"))
    print()
    doors = []
    available = []
    for day in range(1, event_length(year) + 1):
        workspace = root / "years" / str(year) / f"day{day:02}" / "main.cpp"
        archive = root / "archive" / str(year) / f"day_{day}"
        if workspace.is_file():
            mark, ink = "+", "36"
        elif archive.is_dir() and any(archive.glob("*.cpp")):
            mark, ink = "*", "33"
        elif date(year, 12, day) <= today:
            mark, ink = ".", "37"
            available.append(day)
        else:
            mark, ink = "-", "90"
        doors.append(tint(f"[{day:02}{mark}]", ink))

    columns = 5 if len(doors) == 25 else 4
    for start in range(0, len(doors), columns):
        print("  " + "  ".join(doors[start:start + columns]))
    print("\n  + workspace    * archived    . available    - locked")
    print()
    current_day = today.day if today.year == year and today.month == 12 else 0
    day = current_day if 1 <= current_day <= len(doors) else next(iter(available), None)
    if day is None:
        print(f"  https://adventofcode.com/{year}")
        return
    print(f"  Day {day:02}  https://adventofcode.com/{year}/day/{day}")
    print(f"  ./aoc init {year} {day}")
