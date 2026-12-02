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
} bh_rect;

/* The innermost (smallest area) box containing (px, py), half-open [x, x+w) x [y, y+h); ties go to
 * the higher layer, then to the later entry. Boxes with w/h <= 0, non-finite geometry or no node
 * are skipped. DOM_NODE_NONE when nothing contains the point or r is NULL. */
dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py);

#endif /* FREEDOM_BOX_HIT_H */
