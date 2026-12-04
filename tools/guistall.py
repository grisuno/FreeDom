#!/usr/bin/env python3
"""
guistall -- how long the REAL Freedom window stops answering while the user interacts.

guiscroll measures frames of offline pages with JS off. This one runs a page as the user
does (its own host trusted, JS on, live timers), then moves the pointer, turns the wheel,
clicks an empty spot and types, and reads the "gui-profile stall" lines: every main-loop turn
during which the window could neither paint nor read input for longer than FC_GUI_STALL_LOG_MS.

The session is throwaway (HOME and FREEDOM_HOSTS_DIR are temporary copies of config/).

Usage: guistall.py [--bin PATH] [--wait S] [--phases] URL [URL...]
Prints two lines per page, "load" (until the interaction starts) and "use" (from there on):
<host> <phase> <stalls> <total stalled ms> <worst ms>.
Exit 0 when every page was measured, 2 when the environment is missing.
"""

import argparse
import os
import shutil
import statistics
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import guitime  # noqa: E402  (start_display: one display harness for every GUI measurement)

STEP_S = 0.12
SETTLE_S = 3.0
MOVES = 30
NOTCHES = 12
TYPED = "freedom"


def phases_of(lines):
    out = {}
    for line in lines:
        parts = line.split()
        if len(parts) >= 3 and parts[0] == "gui-profile":
            try:
                out.setdefault(parts[1], []).append(float(parts[2]))
            except ValueError:
                pass
    return out


def drive(xenv):
    def xdo(*args):
        subprocess.run(["xdotool", *args], env=xenv, check=False)
        time.sleep(STEP_S)

    for i in range(MOVES):
        xdo("mousemove", str(260 + (i * 97) % 820), str(220 + (i * 53) % 560))
    for _ in range(NOTCHES):
        xdo("click", "5")
    for _ in range(NOTCHES):
        xdo("click", "4")
    xdo("mousemove", "1270", "600")
    xdo("click", "1")
    for ch in TYPED:
        xdo("key", ch)


def one_page(a, url, env, tmp):
    hosts = os.path.join(tmp, "hosts")
    home = os.path.join(tmp, "home")
    for d in (hosts, home):
        shutil.rmtree(d, ignore_errors=True)
    shutil.copytree("config", hosts)
    os.mkdir(home)
    errpath = os.path.join(tmp, "err.txt")
    renv = dict(env, HOME=home, FREEDOM_HOSTS_DIR=hosts, FREEDOM_JS_PROFILE="1")
    with open(errpath, "w") as errf:
        proc = subprocess.Popen([os.path.abspath(a.bin), url], env=renv,
                                stdout=subprocess.DEVNULL, stderr=errf)
        try:
            time.sleep(a.wait)
            mark = os.path.getsize(errpath)
            drive(dict(os.environ, DISPLAY=env["DISPLAY"]))
            time.sleep(SETTLE_S)
        finally:
            proc.terminate()
            try:
                proc.wait(5)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
    with open(errpath, "rb") as fh:
        load, live = fh.read(mark), fh.read()
    return [phases_of(b.decode(errors="replace").splitlines()) for b in (load, live)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", default="build/freedom")
    ap.add_argument("--wait", type=float, default=15.0, help="seconds for the page to load")
    ap.add_argument("--phases", action="store_true", help="also print every phase")
    ap.add_argument("urls", nargs="+")
    a = ap.parse_args()
    if shutil.which("xdotool") is None:
        print("guistall: xdotool not found", file=sys.stderr)
        return 2
    with tempfile.TemporaryDirectory(prefix="guistall-") as tmp:
        disp = guitime.start_display(tmp)
        if disp is None:
            return 2
        env, procs = disp
        try:
            for url in a.urls:
                name = url.split("/")[2] if "//" in url else os.path.basename(url)
                for what, ph in zip(("load", "use"), one_page(a, url, env, tmp)):
                    st = ph.get("stall", [])
                    print("%s\t%s\t%d stalls\t%.0f ms stalled\tworst %.0f ms" %
                          (name, what, len(st), sum(st), max(st) if st else 0.0))
                if a.phases:
                    for k, v in sorted(ph.items(), key=lambda kv: -sum(kv[1])):
                        print("  %-18s n=%-4d median %7.1f  max %7.1f  sum %8.0f ms" %
                              (k, len(v), statistics.median(v), max(v), sum(v)))
                sys.stdout.flush()
        finally:
            for p in procs:
                p.kill()
                p.wait()
    return 0


if __name__ == "__main__":
    sys.exit(main())
