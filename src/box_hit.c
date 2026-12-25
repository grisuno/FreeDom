/*
 * box_hit -- the element under the pointer when no text is (spec/box_hit.md). Pure.
 */
#include "box_hit.h"

#include <math.h>

static int contains(const bh_rect *b, double px, double py) {
    if (b->node == DOM_NODE_NONE || !isfinite(b->x) || !isfinite(b->y) || !isfinite(b->w)
        || !isfinite(b->h) || !(b->w > 0.0) || !(b->h > 0.0))
        return 0;
    return px >= b->x && py >= b->y && px < b->x + b->w && py < b->y + b->h;
}

/* 1 when `box` is strictly inside `anc`. The walk is bounded: a malformed tree may loop. */
static int inside(int box, int anc, const int *parent, size_t nparent) {
    for (size_t steps = 0; box >= 0 && (size_t)box < nparent && steps < nparent; ++steps) {
        box = parent[box];
        if (box == anc) return 1;
    }
    return 0;
}

/* Smallest box holding the point among those strictly inside `within` (NULL = all). */
static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,
                               const bh_rect *within, const int *parent, size_t nparent) {
    const bh_rect *best = NULL;
    for (size_t i = 0; i < n; ++i) {
        const bh_rect *b = &r[i];
        if (!contains(b, px, py)) continue;
        if (within != NULL && (b->box == within->box || !inside(b->box, within->box, parent, nparent)))
            continue;
        double area = b->w * b->h, best_area = (best != NULL) ? best->w * best->h : 0.0;
        if (best != NULL && (area > best_area || (area == best_area && b->layer < best->layer))) continue;
        best = b;
    }
    return best;
}

/* The level of box id's branch below its first ancestor that also holds `other`. */
static int branch_level(int id, int other, const int *parent, const int *level, size_t n) {
    int at = 0;
    for (size_t steps = 0; id >= 0 && (size_t)id < n && steps < n; ++steps, id = parent[id]) {
        if (id == other || inside(other, id, parent, n)) break;
        if (level[id] != 0) at = level[id];
    }
    return at;
}

static int painted_over(int a, int b, const int *parent, const int *level, size_t n) {
    if (inside(a, b, parent, n)) return 1;
    if (inside(b, a, parent, n)) return 0;
    int la = branch_level(a, b, parent, level, n), lb = branch_level(b, a, parent, level, n);
    return la != lb ? la > lb : a > b;
}

const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,
                            const int *parent, const int *level, size_t nparent) {
    if (r == NULL || !isfinite(px) || !isfinite(py)) return NULL;
    if (parent != NULL && level != NULL) {
        const bh_rect *top = NULL;
        for (size_t i = 0; i < n; ++i)
            if (contains(&r[i], px, py) && (top == NULL || painted_over(r[i].box, top->box, parent, level, nparent)))
                top = &r[i];
        return top;
    }
    const bh_rect *best = smallest(r, n, px, py, NULL, NULL, 0);
    for (size_t depth = 0; best != NULL && parent != NULL && depth < nparent; ++depth) {
        const bh_rect *in = smallest(r, n, px, py, best, parent, nparent);
        if (in == NULL) break;
        best = in;
    }
    return best;
}

dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                         const int *parent, size_t nparent) {
    const bh_rect *best = bh_pick_rect(r, n, px, py, parent, NULL, nparent);
    return (best != NULL) ? best->node : DOM_NODE_NONE;
}

dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py) {
    return bh_pick_tree(r, n, px, py, NULL, 0);
}
