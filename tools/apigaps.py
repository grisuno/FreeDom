#!/usr/bin/env python3
"""What the page platform of Firefox has and Freedom lacks (`make api-gaps`, spec/js_web.md 12).

Lists every global, prototype member and static of both browsers on the same page, in their real
windows, and prints the difference with the share Freedom covers."""
import argparse
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
NAMES = """(function(){var o=[];Object.getOwnPropertyNames(window).sort().forEach(function(k){o.push(k);var v;
try{v=window[k]}catch(e){return} if(typeof v!=='function'||!v.prototype||!/^[A-Z]/.test(k)) return;
Object.getOwnPropertyNames(v.prototype).forEach(function(m){o.push(k+'#'+m)});
Object.getOwnPropertyNames(v).forEach(function(m){if(!/^(length|name|prototype|caller|arguments)$/.test(m))o.push(k+'.'+m)});});
return o.join('\\n')})()"""


def firefox(url):
    run = subprocess.run([sys.executable, os.path.join(HERE, "fflive.py"), "--wait", "4", "--eval", NAMES, url],
                         capture_output=True, text=True, check=False)
    return set(run.stdout.split())


def freedom(url):
    with tempfile.TemporaryDirectory() as tmp:
        out = os.path.join(tmp, "names")
        env = dict(os.environ, FREEDOM_GUI_EVAL=NAMES, FREEDOM_GUI_EVAL_OUT=out)
        subprocess.run([sys.executable, os.path.join(HERE, "guishot.py"), "--wait", "9",
                        "--out", os.path.join(tmp, "w.png"), url], env=env, capture_output=True, check=False)
        with open(out, encoding="utf-8") as f:
            return set(f.read().split())


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--all", action="store_true", help="list the members of missing interfaces too")
    ap.add_argument("url", nargs="?", default="https://lobste.rs/", help="a page both browsers trust")
    a = ap.parse_args()
    theirs, ours = firefox(a.url), freedom(a.url)
    if not theirs or not ours:
        sys.exit("api-gaps: one of the browsers gave no answer")
    miss = theirs - ours
    gone = sorted(n for n in miss if "#" not in n and "." not in n)
    print("missing globals (%d): %s\n" % (len(gone), " ".join(gone)))
    groups = {}
    for n in sorted(miss - set(gone)):
        owner, member = n.replace(".", "#", 1).split("#", 1)
        if a.all or owner not in gone:
            groups.setdefault(owner, []).append(member)
    for owner, members in groups.items():
        print("%s: %s" % (owner, " ".join(members)))
    print("\ncovered: %d of %d (%.1f %%)" % (len(theirs) - len(miss), len(theirs),
                                             100.0 * (len(theirs) - len(miss)) / len(theirs)))


if __name__ == "__main__":
    main()
