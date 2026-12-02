/*
 * box_hit -- the element under the pointer when no text is (spec/box_hit.md). Pure.
 */
#include "box_hit.h"

#include <math.h>

dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py) {
    if (r == NULL || !isfinite(px) || !isfinite(py)) return DOM_NODE_NONE;
    dom_node_id best = DOM_NODE_NONE;
    double best_area = 0.0;
    int best_layer = 0;
    for (size_t i = 0; i < n; ++i) {
        const bh_rect *b = &r[i];
        if (b->node == DOM_NODE_NONE || !isfinite(b->x) || !isfinite(b->y) || !isfinite(b->w)
            || !isfinite(b->h) || !(b->w > 0.0) || !(b->h > 0.0))
            continue;
        if (px < b->x || py < b->y || px >= b->x + b->w || py >= b->y + b->h) continue;
        double area = b->w * b->h;
        if (best != DOM_NODE_NONE
            && (area > best_area || (area == best_area && b->layer < best_layer)))
            continue;
        best = b->node;
        best_area = area;
        best_layer = b->layer;
    }
    return best;
}
