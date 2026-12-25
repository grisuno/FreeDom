#!/usr/bin/env python3
"""
guishot -- a picture of the REAL Freedom window for the README.

The window runs in a nested weston (Xvfb + weston, pixman renderer: the same display
harness as guitime/guiscroll). The first URL is opened on the command line; every other
one in a new tab (xdotool: Ctrl+T, type, Enter), then the first tab is brought back to the
front, so the picture shows the tab strip, the omnibox and the connection badge of a real
session. FREEDOM_GUI_SHOT writes what the window's own painter drew (client-side
decorations included), so nothing of the virtual desktop leaks into the image.

The session is throwaway: HOME and FREEDOM_HOSTS_DIR point at a temporary copy of the
repository's config/, so the operator's profile, bookmarks and host lists are never read
or written (the auto-allow of CDN hosts writes to allow.conf). A page pictured with its
author CSS must be in the repository's allow.conf and js.conf (the trusted-host doctrine).

--profile DIR pictures what a given user sees instead: DIR is copied to the throwaway HOME as
~/.config/freedom and FREEDOM_HOSTS_DIR is left unset, so the search path is the one a real
launch has. --cwd DIR starts the window from another working directory.

--home DIR keeps the session's HOME in DIR across runs (what the window saved, such as extension
storage, is there for the next run); --profile seeds it only when it is empty.
--reload reloads the first tab once after --wait: an extension's background registers its
content scripts at start-up (scripting.registerContentScripts), so only a later load has them.

Usage: guishot.py [--bin PATH] [--out PNG] [--wait S] [--profile DIR] [--cwd DIR] [--reload] URL [URL...]
Exit 0 when the picture was written, 1 when it was not, 2 when the environment is missing.
"""

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import guitime  # noqa: E402  (start_display: one display harness for every GUI measurement)

TAB_GAP_S = 2.5
KEY_DELAY_MS = 20
SHOT_PERIOD_S = 3.5
POINTER_PARK = ("1290", "890")


def xdo(env, *args):
    subprocess.run(["xdotool", *args], env=env, check=False,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def drag(xenv, spec):
    x1, y1, x2, y2 = (int(v) for v in spec.split(","))
    xdo(xenv, "mousemove", str(x1), str(y1))
    time.sleep(0.3)
    xdo(xenv, "mousedown", "1")
    for k in range(1, 11):
        xdo(xenv, "mousemove", str(x1 + (x2 - x1) * k // 10), str(y1 + (y2 - y1) * k // 10))
        time.sleep(0.05)
    xdo(xenv, "mouseup", "1")
    time.sleep(0.5)


def act(xenv, spec):
    """One step of --act."""
    kind, _, arg = spec.partition(":")
    if kind == "drag":
        drag(xenv, arg)
    elif kind == "wait":
        time.sleep(float(arg))
    elif kind == "shot":
        subprocess.run(["import", "-window", "root", arg], env=xenv, check=False)
    elif kind == "paste":                  # what the window put on the clipboard, into a file
        with open(arg, "wb") as out:
            types = subprocess.run(["wl-paste", "-l"], env=xenv, stdout=subprocess.PIPE, timeout=5, check=False)
            sys.stdout.write("clipboard: " + " ".join(types.stdout.decode().split()) + "\n")
            subprocess.run(["wl-paste", "-n"], env=xenv, stdout=out, timeout=5, check=False)
    elif kind == "keys":
        xdo(xenv, "key", "--delay", str(KEY_DELAY_MS), *arg.split(","))
    elif kind == "type":
        xdo(xenv, "type", "--delay", str(KEY_DELAY_MS), arg)
    elif kind in ("click", "rclick", "dbl", "tri", "move"):
        x, y = arg.split(",")
        xdo(xenv, "mousemove", x, y)
        time.sleep(0.3)
        times = {"move": 0, "dbl": 2, "tri": 3}.get(kind, 1)
        if times:
            xdo(xenv, "click", "--repeat", str(times), "--delay", "80", "3" if kind == "rclick" else "1")
    else:
        raise SystemExit("guishot: unknown action " + spec)
    time.sleep(0.6)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", default="build/freedom")
    ap.add_argument("--out", default="docs/img/freedom-ui.png")
    ap.add_argument("--wait", type=float, default=12.0, help="seconds for the first page to load")
    ap.add_argument("--log", default=None, help="keep the window's stderr in this file")
    ap.add_argument("--profile", default=None, help="copy this config directory into the session")
    ap.add_argument("--cwd", default=None, help="working directory of the window")
    ap.add_argument("--home", default=None,
                    help="use this HOME and keep it (a second run sees what the first saved); --profile only seeds it once")
    ap.add_argument("--reload", action="store_true",
                    help="reload the first tab after --wait (content scripts an extension registers at start-up)")
    ap.add_argument("--click", action="append", default=[],
                    help="X,Y: left click there after the pages loaded (repeatable, in order)")
    ap.add_argument("--keys", action="append", default=[],
                    help="after the clicks: text to type, or key names when it starts with '=' (=Tab,Return); repeatable, in order")
    ap.add_argument("--drag", action="append", default=[],
                    help="X1,Y1,X2,Y2: left-button drag after the wheel (repeatable); --rootshot is taken again after it")
    ap.add_argument("--wheel", action="append", default=[],
                    help="X,Y,N: N wheel notches down there (up when negative) after the clicks (repeatable)")
    ap.add_argument("--act", action="append", default=[],
                    help="one more action after all the others, in order: click:X,Y rclick:X,Y dbl:X,Y tri:X,Y "
                         "move:X,Y drag:X1,Y1,X2,Y2 keys:ctrl+c,Return type:TEXT wait:SECONDS "
                         "shot:PATH (the nested screen, now)")
    ap.add_argument("--rootshot", default=None,
                    help="also save the whole nested screen here before the clicks (to find click targets)")
    ap.add_argument("urls", nargs="+")
    a = ap.parse_args()
    if shutil.which("xdotool") is None:
        print("guishot: xdotool not found", file=sys.stderr)
        return 2
    tmp = tempfile.mkdtemp(prefix="guishot-")
    procs = ()
    proc = None
    try:
        started = guitime.start_display(tmp)
        if started is None:
            return 2
        env, procs = started
        hosts = os.path.join(tmp, "hosts")
        shutil.copytree("config", hosts)
        home = os.path.abspath(a.home) if a.home else os.path.join(tmp, "home")
        os.makedirs(home, exist_ok=True)
        shot = os.path.join(tmp, "shot.png")
        renv = dict(env, FREEDOM_TRACE_PTR="1", HOME=home, FREEDOM_GUI_SHOT=shot,
                    FREEDOM_SMOOTH_SCROLL="0")   # one frame per scroll: the shot must land on the settled one
        if a.profile:
            renv.pop("FREEDOM_HOSTS_DIR", None)
            dst = os.path.join(home, ".config", "freedom")
            if not os.path.exists(dst):
                shutil.copytree(a.profile, dst)
        else:
            renv["FREEDOM_HOSTS_DIR"] = hosts
        xenv = dict(env)
        errf = open(a.log, "w") if a.log else subprocess.DEVNULL
        proc = subprocess.Popen([os.path.abspath(a.bin), a.urls[0]], env=renv, cwd=a.cwd,
                                stdout=subprocess.DEVNULL, stderr=errf)
        time.sleep(a.wait)
        xdo(xenv, "mousemove", "650", "700" if a.wheel else "450")
        if a.reload:
            xdo(xenv, "key", "F5")
            time.sleep(a.wait)
        for url in a.urls[1:]:
            xdo(xenv, "key", "ctrl+t")
            time.sleep(0.6)
            xdo(xenv, "type", "--delay", str(KEY_DELAY_MS), url)
            xdo(xenv, "key", "Return")
            time.sleep(TAB_GAP_S)
        xdo(xenv, "key", "ctrl+1")
        xdo(xenv, "mousemove", *POINTER_PARK)
        time.sleep(a.wait / 2)
        if a.rootshot:
            subprocess.run(["import", "-window", "root", a.rootshot], env=xenv, check=False)
        for c in a.click:
            x, y = c.split(",")
            xdo(xenv, "mousemove", x, y)
            xdo(xenv, "click", "1")
            time.sleep(a.wait / 2)
        for spec in a.keys:
            if spec.startswith("="):
                xdo(xenv, "key", "--delay", str(KEY_DELAY_MS), *spec[1:].split(","))
            else:
                xdo(xenv, "type", "--delay", str(KEY_DELAY_MS), spec)
            time.sleep(1.0)
        for spec in a.wheel:
            x, y, n = (int(v) for v in spec.split(","))
            xdo(xenv, "mousemove", str(x), str(y))
            for _ in range(abs(n)):
                xdo(xenv, "click", "5" if n > 0 else "4")
                time.sleep(0.3)
        for spec in a.drag:
            drag(xenv, spec)
            if a.rootshot:
                subprocess.run(["import", "-window", "root", a.rootshot], env=xenv, check=False)
        for spec in a.act:
            act(xenv, spec)
        # The painter writes at most one shot every 3 s: one scroll notch down and back up
        # forces two fresh frames of the settled first tab.
        xdo(xenv, "mousemove", "650", "450")
        xdo(xenv, "click", "5")
        time.sleep(SHOT_PERIOD_S)
        xdo(xenv, "click", "4")   # back up with the wheel: with one URL the omnibox keeps the focus and eats Home
        xdo(xenv, "mousemove", *POINTER_PARK)
        time.sleep(SHOT_PERIOD_S)
        xdo(xenv, "mousemove", *POINTER_PARK)
        time.sleep(1.0)
        if proc.poll() is not None:
            print("guishot: the window exited (status %d)" % proc.returncode, file=sys.stderr)
            return 1
        if not os.path.exists(shot):
            print("guishot: the window never painted a document", file=sys.stderr)
            return 1
        os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
        shutil.copyfile(shot, a.out)
        print("guishot: wrote %s" % a.out)
        return 0
    finally:
        if proc is not None and proc.poll() is None:
            proc.kill()
            proc.wait()
        for p in procs:
            p.kill()
            p.wait()
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
