#!/usr/bin/env python3
"""
fflive -- a live page in Firefox at the size of Freedom's window, to compare against it.

JavaScript on, network on, a throwaway profile: what `make gconsole` and a look at a site need.
The console (console.error/warn, uncaught errors, unhandled rejections) is read from the browser's own
log, so nothing is added to the page.

Usage: fflive.py URL [--png out.png] [--eval expr] [--console] [--wait s] [--width N] [--height N]
Exit 0 on success, 1 when Firefox could not load the page.
"""

import argparse
import json
import os
import re
import shutil
import sys
import tempfile
import time


def main():
    p = argparse.ArgumentParser()
    p.add_argument("url")
    p.add_argument("--png")
    p.add_argument("--eval")
    p.add_argument("--console", action="store_true")
    p.add_argument("--wait", type=float, default=8.0)
    p.add_argument("--width", type=int, default=1012)
    p.add_argument("--height", type=int, default=700)
    a = p.parse_args()
    from selenium import webdriver
    from selenium.webdriver.firefox.options import Options
    from selenium.webdriver.firefox.service import Service

    opts = Options()
    opts.add_argument("-headless")
    opts.set_preference("devtools.console.stdout.content", True)
    opts.set_preference("widget.gtk.overlay-scrollbars.enabled", False)
    log = tempfile.NamedTemporaryFile(suffix=".log", delete=False)
    log.close()
    drv = None
    try:
        drv = webdriver.Firefox(options=opts, service=Service(
            executable_path=shutil.which("geckodriver"), log_output=log.name))
        drv.set_page_load_timeout(60)
        drv.set_window_size(a.width, a.height)
        iw, ih = drv.execute_script("return [innerWidth, innerHeight]")
        drv.set_window_size(2 * a.width - iw, 2 * a.height - ih)
        try:
            drv.get(a.url)
        except Exception as exc:  # noqa: BLE001 -- a page that never finishes loading is still looked at
            print("fflive: %s" % str(exc).splitlines()[0], file=sys.stderr)
        time.sleep(a.wait)
        if a.png:
            drv.save_screenshot(a.png)
        if a.eval:
            v = drv.execute_script("return (" + a.eval + ")")
            print(v if isinstance(v, str) else json.dumps(v))
    except Exception as exc:  # noqa: BLE001
        print("fflive: %s" % (str(exc).splitlines() or ["failed"])[0], file=sys.stderr)
        return 1
    finally:
        if drv is not None:
            drv.quit()
    if a.console:
        with open(log.name, encoding="utf-8", errors="replace") as f:
            for line in f:
                if re.match(r"(console\.(error|warn)|JavaScript (error|warning))", line):
                    print(line.rstrip()[:400])
    os.unlink(log.name)
    return 0


if __name__ == "__main__":
    sys.exit(main())
