/*
 * fuzz_hit_stack -- libFuzzer harness for hs_pick (spec/hit_stack.md). Oracles: every pick is a box
 * holding the point, none repeats, an in-flow child comes before its parent, and a smaller cap gives
 * the head of the longer answer.
 */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "hit_stack.h"

#define MAXE 48

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size) {
    if (size < 3) return 0;
    double px = d[0], py = d[1];
    size_t cap = 1 + d[2] % 8, n = 0;
    hs_elem e[MAXE];
    for (d += 3, size -= 3; size >= 7 && n < MAXE; d += 7, size -= 7, ++n) {
        e[n] = (hs_elem){ .node = (dom_node_id)n, .parent = n == 0 ? -1 : (int32_t)(d[0] % n), .boxed = d[1] & 1,
                          .lx = px - d[2], .ly = py - d[3], .radius = { d[6], d[1], d[2], d[3] }, .w = d[4], .h = d[5], .positioned = d[6] & 1, .context = (d[6] >> 1) & 1,
                          .has_z = (d[6] & 5) == 5, .z = (int)((d[6] >> 3) & 3) - 1, .clips = (d[6] >> 5) & 1,
                          .fixed = (d[6] >> 6) & 1, .pointer = (int)((d[1] >> 1) % 3) - 1, .visible = (int)((d[1] >> 3) % 3) - 1 };
        if (d[1] == 255) e[n].lx = NAN;
    }
    dom_node_id all[HS_MAX_CHAIN], head[8];
    size_t m = hs_pick(e, n, all, HS_MAX_CHAIN), k = hs_pick(e, n, head, cap);
    if (k != (m < cap ? m : cap)) abort();
    for (size_t i = 0; i < k; ++i) if (head[i] != all[i]) abort();
    for (size_t i = 0; i < m; ++i) {
        const hs_elem *a = &e[all[i]];
        if (!a->boxed || !(a->lx >= 0 && a->ly >= 0 && a->lx < a->w && a->ly < a->h)) abort();
        for (size_t j = 0; j < i; ++j) {
            const hs_elem *b = &e[all[j]];
            if (a == b) abort();
            if (a->parent == (int32_t)all[j] && !(a->has_z && a->z < 0)) abort();   /* parent told before its child */
            (void)b;
        }
    }
    return 0;
}
