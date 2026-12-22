#!/usr/bin/env python3
"""
ffbreaks -- where Firefox may break a line, as a fixture for tests/test_line_break.c.

Every sample is laid out in a zero-width box, so every soft wrap opportunity is taken.
Output, one line per sample: the text with each break marked by a space (samples hold
none), code points as hex:  0061 0062 | 4e2d

Usage: ffbreaks.py > tests/data/line_breaks.txt      (make line-breaks)
"""

import itertools
import os
import shutil
import sys
import unicodedata

# One representative (at least) per UAX 14 class the module tells apart.
REPS = ("a" "é" "Ж" "5" "٣" "-" "‐" "–" "—" "/" "?" "!" ":" "." "," ";" "%" "$" "+" "=" "&" "#" "@" "*" "_" "~" "|"
        "\\" "(" ")" "[" "]" "{" "}" "<" ">" "\"" "'" "“" "”" "‘" "’" "«" "»" "…" "€" "°" "№" "·" "•" "¿" "¡"
        "\u00a0" "\u00ad" "\u200b" "\u2060" "†" "→" "™"
        "中" "あ" "ァ" "ア" "ー" "々" "・" "、" "。" "「" "」" "『" "（" "）" "！" "？" "：" "，" "％" "￥" "ａ" "５"
        "한" "😀" "☺" "①" "〜" "　")
TEXTS = [
    "https://example.org/very/long/path/that/keeps/going?and=query&more=words&even=more#frag-ment",
    "/usr/share/doc/x-1.2.3/README.md", "state-of-the-art", "--long-option", "-5", "10-20", "2002-10-24",
    "1,234.56", "$1,234.56", "50%", "a/b", "1/2", "and/or", "AT&T", "C++", "user@example.org", "(a)b(c)", "f(x)=y",
    "“中文”中", "中“文”中", "a“中”b", "中\"文\"中", "‘中’文", "中’s", "維基百科，自由的百科全書",
    "ウィキペディアは百科事典を作成するプロジェクトです。誰でも編集に参加できます。「例」、日本語。",
    "由非营利组织运作，自2002年10月24日正式成立。", "위키백과사전입니다.", "Unicode標準（Unicode）です",
    "a—b", "a––b", "a…b", "…a", "👨\u200d👩\u200d👧", "👍🏽a", "❤\ufe0fx", "e\u0301a", "中\u0301文",
    "x\u200by", "super\u00adcali", "foo\u2060bar", "don't", "‘tis", "a.b.c", "3.14", "a:b", "12:30", "v2.0-rc1",
    "¡Hola!", "¿Qué?", "$HOME/bin", "C:\\dir\\file", "a|b|c", "snake_case_name", "x→y", "10°C", "±5", "№5",
]

SCRIPT = r"""
var samples = arguments[0], out = [];
for (var s = 0; s < samples.length; ++s) {
  var d = document.createElement('div'); d.textContent = samples[s]; document.body.appendChild(d);
  var t = d.firstChild, left = d.getBoundingClientRect().left, at = [], ink = false, k = 0;
  for (var i = 0; i < samples[s].length; ) {
    var n = samples[s].codePointAt(i) > 65535 ? 2 : 1, r = document.createRange();
    r.setStart(t, i); r.setEnd(t, i + n);
    var q = r.getClientRects(), b = q.length ? q[q.length - 1] : null;
    if (b && ink && b.width > 0 && b.left - left < 0.6) { at.push(k); ink = false; }
    if (b && b.width > 0) ink = true;
    i += n; ++k;
  }
  out.push(at); d.remove();
}
return out;
"""


def samples():
    seen = []
    for a, b in itertools.product(REPS, REPS):
        if a not in "\u00ad\u200b\u2060\u3000":      # no ink before the break: the probe cannot see it
            seen.append(a + b)
        if a not in "\u00ad\u200b" or b not in "\u2060\u3000":
            seen.append("a" + a + b + "a")
    for q in "“”‘’«»\"":
        for a, b in itertools.product("a5中（、", "a5中（、"):
            seen.append(a + q + b)
    return list(dict.fromkeys(seen + TEXTS))


def main():
    from selenium import webdriver
    from selenium.webdriver.firefox.options import Options
    from selenium.webdriver.firefox.service import Service
    opts = Options()
    opts.add_argument("-headless")
    opts.set_preference("network.proxy.type", 1)
    opts.set_preference("network.proxy.ssl", "127.0.0.1")
    opts.set_preference("network.proxy.ssl_port", 1)
    drv = webdriver.Firefox(options=opts, service=Service(
        executable_path=shutil.which("geckodriver"), log_output=os.devnull))
    try:
        drv.get("data:text/html,<!DOCTYPE html><meta charset=utf-8><style>div{width:0;font:16px sans-serif}</style><body>")
        todo = samples()
        for k in range(0, len(todo), 1000):
            part = todo[k:k + 1000]
            for text, cuts in zip(part, drv.execute_script(SCRIPT, part)):
                cps, out = list(text), []
                for i, ch in enumerate(cps):
                    if i in cuts and unicodedata.category(ch) not in ("Mn", "Me"):
                        out.append("|")
                    out.append("%04x" % ord(ch))
                print(" ".join(out))
    finally:
        drv.quit()
    return 0


if __name__ == "__main__":
    sys.exit(main())
