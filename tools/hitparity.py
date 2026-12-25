#!/usr/bin/env python3
"""
hitparity -- does an event land where Firefox would put it? (spec/hit_parity.md)

Each page opens in the REAL Freedom window (nested weston) and real pointer clicks are made on a grid over
it. The page notes the innermost element each mousedown reached; the same page in Firefox, at the same
viewport size, is asked for elementFromPoint there (through shadow roots). The page also answers a denser
grid with its own elementFromPoint, which is compared the same way.
A point is right when Firefox names that element within SLACK px: a glyph edge is not a hit-test bug.

Usage: hitparity.py [--bin PATH] [--min PCT] [-v] page.html ...
Exit 0 when every page reaches the minimum, 1 when one does not, 2 when the environment is missing.
"""

import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time

import guitime

WINDOW_X, WINDOW_Y = 199, 86      # where weston places the first window in the nested screen
CHROME_H = 80                     # tab strip + toolbar
COLS, ROWS = 12, 9                # clicks
GRID = 24                         # px between the points of the elementFromPoint grid
SLACK = 2
SETTLE_S, CLICK_GAP_S, XDOTOOL_S = 3.0, 0.08, 0.12
MIN_CLICKS = 0.8                  # share of the clicks the page must have seen for its score to count

PROBE = """<script>(function(){
function name(e){ var o=[]; while(e&&e.nodeType===1){ var p=e.parentNode, i=0, s=e; while((s=s.previousElementSibling)) i++;
  o.unshift(e.localName+(e.id?'#'+e.id:'')+'['+i+']'); if(p&&p.nodeType===11){ o.unshift('/'); p=p.host; } e=p; } return o.join('>'); }
function deep(x,y){ var e=document.elementFromPoint(x,y), n; while(e&&e.shadowRoot&&(n=e.shadowRoot.elementFromPoint(x,y))&&n!==e&&n.getRootNode()===e.shadowRoot) e=n; return e; }
var log=[]; window.addEventListener('mousedown',function(e){ log.push([e.clientX,e.clientY,name(e.composedPath()[0])]); },true);
window.addEventListener('click',function(e){ e.preventDefault(); e.stopPropagation(); },true);
window.__hp={ log:log, name:name, deep:deep, top:function(x,y){ return name(document.elementFromPoint(x,y)); },
  grid:function(d){ var o=[]; for(var y=d/2|0;y<innerHeight;y+=d) for(var x=d/2|0;x<document.documentElement.clientWidth;x+=d) o.push([x,y,this.top(x,y)]); return o; } };
})();</script>"""


def with_probe(page, tmp):
    src = open(page, encoding="utf-8", errors="replace").read()
    at = src.rfind("</body>")
    out = os.path.join(tmp, os.path.basename(page))
    with open(out, "w", encoding="utf-8") as fh:
        fh.write(src[:at] + PROBE + src[at:] if at >= 0 else src + PROBE)
    return out


def in_freedom(binary, page, env, hosts, tmp):
    out = os.path.join(tmp, "eval.txt")
    if os.path.exists(out):
        os.unlink(out)
    prof = os.path.join(tmp, "hosts")
    if not os.path.isdir(prof):
        shutil.copytree(hosts, prof)
    clicks_s = COLS * ROWS * (CLICK_GAP_S + XDOTOOL_S)
    renv = dict(env, HOME=tmp, FREEDOM_HOSTS_DIR=prof, FREEDOM_AS_HOST="corpus.test", FREEDOM_JS="on",
                FREEDOM_GUI_EVAL="JSON.stringify({w:document.documentElement.clientWidth,h:innerHeight,log:__hp.log,grid:__hp.grid(%d)})" % GRID,
                FREEDOM_GUI_EVAL_OUT=out, FREEDOM_GUI_EVAL_AFTER_MS=str(int((SETTLE_S + clicks_s + 2) * 1000)))
    xenv = dict(os.environ, DISPLAY=env["DISPLAY"])
    proc = subprocess.Popen([binary, page], env=renv, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        time.sleep(SETTLE_S)
        for r in range(ROWS):
            for c in range(COLS):
                x = WINDOW_X + 20 + c * 80
                y = WINDOW_Y + CHROME_H + 20 + r * 76
                subprocess.run(["xdotool", "mousemove", str(x), str(y), "click", "1"], env=xenv, check=False)
                time.sleep(CLICK_GAP_S)
        for _ in range(200):
            if os.path.exists(out) and os.path.getsize(out) > 0:
                break
            time.sleep(0.1)
        time.sleep(0.3)
    finally:
        proc.kill()
        proc.wait()
    try:
        with open(out) as fh:
            return json.loads(fh.readline())
    except (OSError, ValueError):
        return None


def firefox():
    from selenium import webdriver
    from selenium.webdriver.firefox.options import Options
    from selenium.webdriver.firefox.service import Service
    opts = Options()
    opts.add_argument("-headless")
    opts.set_preference("widget.gtk.overlay-scrollbars.enabled", True)
    opts.set_preference("ui.useOverlayScrollbars", 1)
    opts.set_preference("network.proxy.type", 1)
    for k in ("http", "ssl"):
        opts.set_preference("network.proxy." + k, "127.0.0.1")
        opts.set_preference("network.proxy." + k + "_port", 1)
    return webdriver.Firefox(options=opts, service=Service(executable_path=shutil.which("geckodriver"), log_output=os.devnull))


def in_firefox(drv, page, got):
    drv.get("file://" + page)
    drv.set_window_size(got["w"], got["h"])
    iw, ih = drv.execute_script("return [innerWidth, innerHeight]")
    drv.set_window_size(got["w"] + got["w"] - iw, got["h"] + got["h"] - ih)
    return drv.execute_script("""
      var s=arguments[2], ask=function(list,fn){ return list.map(function(p){ var o=[]; [[0,0],[-s,0],[s,0],[0,-s],[0,s]].forEach(function(d){
        o.push(fn(p[0]+d[0],p[1]+d[1])); }); return o; }); };
      return [ask(arguments[0],function(x,y){ return __hp.name(__hp.deep(x,y)); }), ask(arguments[1],__hp.top)];
    """, got["log"], got["grid"], SLACK)


def score(kind, page, mine, theirs, verbose):
    bad = [(p, t[0]) for p, t in zip(mine, theirs) if p[2] not in t]
    if verbose:
        for p, t in bad:
            print("  %s %s (%d,%d): freedom %s | firefox %s" % (page, kind, p[0], p[1], p[2], t))
    return len(mine) - len(bad), len(mine)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--bin", default="build/freedom")
    ap.add_argument("--min", type=float, default=99.0)
    ap.add_argument("-v", action="store_true", help="name every point that differs")
    ap.add_argument("pages", nargs="+")
    a = ap.parse_args()
    if shutil.which("xdotool") is None or shutil.which("geckodriver") is None:
        print("hitparity: xdotool and geckodriver are required", file=sys.stderr)
        return 2
    tmp = tempfile.mkdtemp(prefix="hitparity-", dir=os.environ.get("TMPDIR"))
    procs, drv, rc = (), None, 0
    try:
        started = guitime.start_display(tmp)
        if started is None:
            return 2
        env, procs = started
        drv = firefox()
        for page in a.pages:
            name = os.path.basename(page)[:-5]
            probe = with_probe(page, tmp)
            got = in_freedom(os.path.abspath(a.bin), probe, env, "tests/hit/hosts", tmp)
            if got is None or not got["log"]:
                print("%-22s no answer from the window" % name)
                rc = 1
                continue
            clicks, grid = in_firefox(drv, probe, got)
            c, cn = score("click", name, got["log"], clicks, a.v)
            g, gn = score("point", name, got["grid"], grid, a.v)
            ok = 100.0 * c / cn >= a.min and 100.0 * g / gn >= a.min and cn >= MIN_CLICKS * COLS * ROWS
            print("%-22s clicks %d/%d  points %d/%d  %s" % (name, c, cn, g, gn, "ok" if ok else "DIFFERS"), flush=True)
            rc |= 0 if ok else 1
        return rc
    finally:
        if drv is not None:
            drv.quit()
        for p in procs:
            p.kill()
            p.wait()
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
