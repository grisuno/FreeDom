#ifndef FREEDOM_HIT_STACK_H
#define FREEDOM_HIT_STACK_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * hit_stack -- the elements under a point, topmost first (spec/hit_stack.md; CSSOM View
 * elementsFromPoint, CSS 2.1 Appendix E). Pure: placed boxes and their stacking inputs in, order out.
 */

#include <stddef.h>
#include <stdint.h>

#include "dom.h"

#define HS_MAX_ELEMS 4096u      /* elements per query; later ones are ignored */
#define HS_MAX_CHAIN 64u        /* stacking ancestors compared per element; deeper ones tie by order */

typedef struct hs_elem {
    dom_node_id node;
    int32_t     parent;         /* index of the parent in the array, always lower; -1 = root */
    int         boxed;          /* w, h, lx, ly are its border box and the point in it */
    double      w, h;           /* its size before any transform */
    double      lx, ly;         /* the point asked about, from its top-left corner in that same space */
    double      radius[4];      /* border radii, px: top-left, top-right, bottom-right, bottom-left */
    int         positioned;     /* position other than static */
    int         context;        /* forms a stacking context whatever its z-index */
    int         has_z, z;       /* a z-index that applies (0 = auto) */
    int         cut;            /* its clip-path leaves the point out, of it and of its descendants */
    int         clips;          /* overflow other than visible */
    int         fixed;          /* position:fixed: no ancestor's overflow clips it */
    int         pointer;        /* pointer-events: 1 auto, -1 none, 0 inherited */
    int         visible;        /* visibility: 1 visible, -1 hidden, 0 inherited */
} hs_elem;

/* Whether a w x h border box with those corner radii (NULL: none) holds the point (x, y) measured from its
 * corner: half-open, and never in the part a rounded corner cuts off (CSS Backgrounds 3 5.3). Radii that
 * do not fit shrink together (5.5). */
int hs_holds(double w, double h, const double radius[4], double x, double y);

/* e[0,n) in tree order (a parent before its children, siblings in order). Writes the nodes whose box
 * holds the point, topmost first; returns how many (<= cap). */
size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap);

#endif /* FREEDOM_HIT_STACK_H */
