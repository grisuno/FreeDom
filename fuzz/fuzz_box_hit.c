/*
 * fuzz_box_hit -- libFuzzer harness for bh_pick (spec/box_hit.md). Oracle: the pick is a valid box
 * containing the point and no valid containing box has a smaller area; NONE only when no valid box
 * contains the point.
 */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "box_hit.h"

#define MAXR 64

static int valid_in(const bh_rect *b, double px, double py) {
    if (b->node == DOM_NODE_NONE || !isfinite(b->x) || !isfinite(b->y) || !isfinite(b->w) || !isfinite(b->h)
        || !(b->w > 0.0) || !(b->h > 0.0))
        return 0;
    return !(px < b->x || py < b->y || px >= b->x + b->w || py >= b->y + b->h);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2 * sizeof(double)) return 0;
    double px, py;
    memcpy(&px, data, sizeof px);
    memcpy(&py, data + sizeof px, sizeof py);
    data += 2 * sizeof(double);
    size -= 2 * sizeof(double);
    bh_rect r[MAXR];
    size_t n = 0;
    const size_t rec = 4 * sizeof(double) + sizeof(uint32_t) + 1;
    while (size >= rec && n < MAXR) {
        memcpy(&r[n].x, data, sizeof(double));
        memcpy(&r[n].y, data + 8, sizeof(double));
        memcpy(&r[n].w, data + 16, sizeof(double));
        memcpy(&r[n].h, data + 24, sizeof(double));
        uint32_t node;
        memcpy(&node, data + 32, sizeof node);
        r[n].node = (node % 17u == 0u) ? DOM_NODE_NONE : (dom_node_id)(node % 1000u);
        r[n].layer = (int)(data[36] % 3) - 1;
        data += rec;
        size -= rec;
        ++n;
    }
    dom_node_id got = bh_pick(r, n, px, py);
    int any = 0;
    double min_area = 0.0;
    for (size_t i = 0; i < n; ++i) {
        if (!valid_in(&r[i], px, py)) continue;
        double a = r[i].w * r[i].h;
        if (!any || a < min_area) min_area = a;
        any = 1;
    }
    if (!isfinite(px) || !isfinite(py)) any = 0;
    if (!any) { if (got != DOM_NODE_NONE) abort(); return 0; }
    if (got == DOM_NODE_NONE) abort();
    int found = 0;
    for (size_t i = 0; i < n; ++i)
        if (r[i].node == got && valid_in(&r[i], px, py) && r[i].w * r[i].h == min_area) found = 1;
    if (!found) abort();
    return 0;
}
