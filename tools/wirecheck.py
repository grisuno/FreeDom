#!/usr/bin/env python3
"""Every int the worker writes for a box must be read once, at an index inside the array.

read_view (src/tab_view_in.c) names the wire slots of a pv_box_def by number: `f[12]` or, in a loop, `f[191 + k]`.
Removing fields shifts them all, and one left behind reads another field, or past the end. This walks the
function's text and compares the slots it names with 0..TAB_WIRE_BOX_F_N-1.
"""
import re
import sys

RUNS = {"PV_MASK_GEO_N": None, "k < 4": 4}


def main() -> int:
    hdr = open("src/tab_internal.h").read()
    n = int(re.search(r"TAB_WIRE_BOX_F_N\s+(\d+)", hdr).group(1))
    pv = open("include/page_view.h").read()
    geo = int(eval(re.search(r"define PV_MASK_GEO_N\s+\(?([\d* +]+)", pv).group(1)))
    layers = int(re.search(r"define PV_BSHADOW_LAYERS\s+(\d+)", pv).group(1))
    src = open("src/tab_view_in.c").read()
    i = src.index("int32_t f[TAB_WIRE_BOX_F_N]")
    j = src.index("int32_t cf[", i)
    body = src[i:j]
    seen = set(int(x) for x in re.findall(r"\bf\[(\d+)\]", body))
    span = {"mask_geo": geo, "bg2_geo": geo, "bsh_x": (layers - 1) * 6, "bg_grad_pos": 4, "grad_more": 4}
    for line in body.splitlines():
        m = re.search(r"\bf\[(\d+) \+ k\]", line)
        if not m:
            continue
        name = next((s for s in span if s in line), None)
        if name is None:
            print("wirecheck: unknown run of slots:", line.strip())
            return 1
        run = set(range(int(m.group(1)), int(m.group(1)) + span[name]))
        if run & seen:
            print("wirecheck:", name, "reads slots that are another field's:", sorted(run & seen))
            return 1
        seen |= run
    miss, over = sorted(set(range(n)) - seen), sorted(s for s in seen if s >= n)
    if miss or over:
        print("wirecheck: box slots never read:", miss, "past the end:", over)
        return 1
    return 0


sys.exit(main())
