"""Rerun a day when its source or selected input changes."""

import os
import signal
import subprocess
import sys
import time


def _version(path):
    try:
        info = path.stat()
    except FileNotFoundError:
        return None
    return info.st_ino, info.st_size, info.st_mtime_ns


def _stop(process):
    if process is None:
        return
    try:
        # Give the runner a chance to remove its temporary build directory.
        os.killpg(process.pid, signal.SIGINT)
        try:
            process.wait(timeout=0.5)
        except subprocess.TimeoutExpired:
            pass
        # A solver can spawn children or ignore the interrupt.
        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass
    process.wait()


def watch_solution(root, folder, year, day, sample):
    if os.name != "posix":
        raise RuntimeError("Watch mode requires Linux, macOS, or WSL.")
    paths = (folder / "main.cpp", folder / ("sample.txt" if sample else "input.txt"))
    command = [sys.executable, str(root / "aoc"), "run", str(year), str(day)]
    if sample:
        command.append("--sample")
    print(f"Watching {paths[0].relative_to(root)} and {paths[1].name} (Ctrl-C to stop)",
          file=sys.stderr, flush=True)

    previous = process = None
    on_term = signal.signal(signal.SIGTERM, signal.default_int_handler)
    try:
        while True:
            versions = tuple(_version(path) for path in paths)
            if versions != previous:
                previous = versions
                _stop(process)
                process = subprocess.Popen(command, cwd=root, start_new_session=True)
            elif process is not None and process.poll() is not None:
                _stop(process)
                process = None
            time.sleep(0.15)
    finally:
        try:
            _stop(process)
        finally:
            signal.signal(signal.SIGTERM, on_term)
