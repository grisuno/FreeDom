#!/usr/bin/env python3
"""
gconsole -- what a live page's console says in Freedom's window and not in Firefox.

Each page is loaded in the real window (tools/guishot.py) and in Firefox (tools/fflive.py), both with
its scripts and the network on, and the errors and warnings of Freedom that Firefox does not report
are printed. A page both engines complain about the same way prints nothing.

Usage: gconsole.py [--wait s] [--shots DIR] [--all] URL [URL ...]
"""

import argparse
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))


def key(line):
    """The words of a message without what changes between two loads (numbers, addresses, quotes)."""
    line = re.sub(r"https?://\S+", "", line)
    return re.sub(r"[^a-z ]+", "", line.lower()).strip()


def freedom(url, wait, shot, tmp, binary):
    out = os.path.join(tmp, "console.txt")
    if os.path.exists(out):
        os.remove(out)
    env = dict(os.environ, FREEDOM_GUI_EVAL="0", FREEDOM_GUI_EVAL_OUT=out,
               FREEDOM_GUI_EVAL_AFTER_MS=str(int(max(1.0, wait - 3.0) * 1000)))
    subprocess.run([sys.executable, os.path.join(HERE, "guishot.py"), "--bin", binary, "--out", shot, "--wait", str(wait), url],
                   env=env, capture_output=True, timeout=wait + 120)
    if not os.path.exists(out):
        return None
    with open(out, encoding="utf-8", errors="replace") as f:
        lines = f.read().split("\n")
    return [m.group(0) for m in (re.match(r"(?:page|frame)\S* \[(?:error|warn)\].*", x) for x in lines) if m]


def firefox(url, wait):
    r = subprocess.run([sys.executable, os.path.join(HERE, "fflive.py"), url, "--console", "--wait", str(wait)],
                       capture_output=True, text=True, timeout=wait + 120)
    return r.stdout.split("\n") if r.returncode == 0 else []


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("urls", nargs="+")
    p.add_argument("--wait", type=float, default=10.0)
    p.add_argument("--bin", default=os.path.join(HERE, "..", "build", "freedom"))
    p.add_argument("--shots", help="keep a picture of each window in this directory")
    p.add_argument("--all", action="store_true", help="also what Firefox reports too")
    a = p.parse_args()
    with tempfile.TemporaryDirectory(prefix="gconsole-") as tmp:
        for url in a.urls:
            name = re.sub(r"\W+", "_", url.split("//", 1)[-1])[:60]
            shot = os.path.join(a.shots or tmp, name + ".png")
            try:
                mine = freedom(url, a.wait, shot, tmp, a.bin)
                theirs = [] if a.all or not mine else [key(x) for x in firefox(url, a.wait / 2)]
            except subprocess.TimeoutExpired:
                mine, theirs = None, []
            print("== " + url + (" (no window console)" if mine is None else ""), flush=True)
            seen = set()
            for line in mine or []:
                k = key(re.sub(r"^\S+ \[\w+\] \S*", "", line))
                if k in seen or any(k and k[:60] in t for t in theirs):
                    continue
                seen.add(k)
                print("  " + line[:300], flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
