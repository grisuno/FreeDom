#ifndef FREEDOM_BOX_HIT_H
#define FREEDOM_BOX_HIT_H

#include <stddef.h>

#include "dom.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * box_hit -- which element a point targets when no text fragment is under it (spec/box_hit.md).
 * Pure: rects in, one node out.
 */

typedef struct bh_rect {
    double      x, y, w, h;  /* the element's placed border box, in the point's coordinates */
    dom_node_id node;        /* the generating element */
    int         layer;       /* -1 negative-z positioned, 0 in flow, 1 positioned */
    int         box;         /* its index in the parent array (bh_pick_tree) */
} bh_rect;

/* The innermost (smallest area) box containing (px, py), half-open [x, x+w) x [y, y+h); ties go to
 * the higher layer, then to the later entry. Boxes with w/h <= 0, non-finite geometry or no node
 * are skipped. DOM_NODE_NONE when nothing contains the point or r is NULL. */
dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py);

/* bh_pick, but a box never loses to one of its own ancestors: a child overflowing a narrower
 * parent is the innermost element whatever its area. parent[box] is the enclosing box's index (-1 =
 * none); NULL means no tree is known. */
dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                         const int *parent, size_t nparent);

/* The rect itself (NULL: none). With `level` (one per box: 0 in flow, its z-index otherwise, one up from 0
 * when it is not negative) the answer is the box painted last, not the smallest: a descendant over its
 * ancestor, then the level the two branches have below their common ancestor, then the later box. */
const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,
                            const int *parent, const int *level, size_t nparent);

#endif /* FREEDOM_BOX_HIT_H */
