"""Download one personal puzzle input when the solver explicitly requests it."""

import os
import re
import stat
from http.client import HTTPException
from urllib.error import HTTPError, URLError
from urllib.request import HTTPRedirectHandler, Request, build_opener


class _NoRedirect(HTTPRedirectHandler):
    def redirect_request(self, req, fp, code, msg, headers, newurl):
        return None


def _has_input(target):
    try:
        info = target.lstat()
    except FileNotFoundError:
        return False
    if not stat.S_ISREG(info.st_mode):
        raise RuntimeError("Expected input.txt to be a regular file.")
    return info.st_size > 0


def _link_if_absent(source, target):
    try:
        os.link(source, target, follow_symlinks=False)
    except FileExistsError:
        return False
    return True


def _publish(partial, target):
    previous = target.with_name("input.txt.before-fetch")
    if os.path.lexists(previous):
        raise RuntimeError(f"An earlier fetch left {previous.name}. Recover that file before fetching again.")
    if _link_if_absent(partial, target):
        return True
    if _has_input(target):
        return False

    # Move the placeholder aside so an editor can still win the final link.
    # Inspect the moved file too: a save may have raced with the rename.
    try:
        target.rename(previous)
    except FileNotFoundError:
        return _link_if_absent(partial, target)
    try:
        return not _has_input(previous) and _link_if_absent(partial, target)
    finally:
        # Restore a populated file or the empty placeholder on a failed publish.
        restored = _link_if_absent(previous, target)
        if not restored and _has_input(previous) and not previous.samefile(target):
            raise RuntimeError(f"Two edits overlapped. Both inputs were kept in {target.name} and {previous.name}.")
        previous.unlink()


def _download(year, day, session):
    url = f"https://adventofcode.com/{year}/day/{day}/input"
    req = Request(url, headers={
        "User-Agent": "p1neapplechoco/AdventOfCode (https://github.com/p1neapplechoco/AdventOfCode)",
        "Accept": "text/plain",
    })
    req.add_unredirected_header("Cookie", f"session={session}")
    try:
        with build_opener(_NoRedirect()).open(req, timeout=20) as resp:
            if (resp.status != 200 or resp.geturl() != url
                    or resp.headers.get_content_type() != "text/plain"):
                raise RuntimeError("Expected a plain-text input from Advent of Code. Check your session and puzzle date.")
            data = resp.read()
    except HTTPError as exc:
        exc.close()
        raise RuntimeError(f"Advent of Code returned HTTP {exc.code}. Check your session and that the puzzle is unlocked.") from None
    except (URLError, HTTPException, OSError):
        raise RuntimeError("Could not download the complete input from Advent of Code. Check your connection.") from None

    start = data.lstrip()[:256].lower()
    error_prefixes = (b"<!doctype html", b"<html", b"<head", b"<body", b"please log in",
                      b"puzzle inputs differ by user", b"please don't repeatedly request")
    if not start or start.startswith(error_prefixes):
        raise RuntimeError("Advent of Code returned an empty input or an error page. Check your session and puzzle date.")
    return data


def fetch_input(folder, year, day):
    """Return a status message, preserving any populated input.txt in the day folder."""
    target = folder / "input.txt"
    kept = "Kept your existing input.txt."
    if _has_input(target):
        return kept
    session = os.environ.get("AOC_SESSION", "")
    if not re.fullmatch(r"[A-Za-z0-9._~-]+", session):
        raise RuntimeError("Set AOC_SESSION to the value of your Advent of Code session cookie.")

    # The staging file also gives one process exclusive ownership of this fetch.
    partial = folder / "input.txt.part"
    try:
        descriptor = os.open(partial, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o600)
    except FileExistsError:
        raise RuntimeError("A download is in progress. If it was interrupted, remove input.txt.part and try again.") from None
    try:
        with os.fdopen(descriptor, "wb") as output:
            if _has_input(target):
                return kept
            data = _download(year, day, session)
            output.write(data)
        if not _publish(partial, target):
            return kept
        return f"Saved {len(data)} bytes to input.txt."
    finally:
        partial.unlink(missing_ok=True)
