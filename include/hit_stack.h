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
    int         boxed;          /* x..h is its placed border box */
    double      x, y, w, h;
    int         positioned;     /* position other than static */
    int         context;        /* forms a stacking context whatever its z-index */
    int         has_z, z;       /* a z-index that applies (0 = auto) */
    int         clips;          /* overflow other than visible */
    int         fixed;          /* position:fixed: no ancestor's overflow clips it */
    int         pointer;        /* pointer-events: 1 auto, -1 none, 0 inherited */
    int         visible;        /* visibility: 1 visible, -1 hidden, 0 inherited */
} hs_elem;

/* e[0,n) in tree order (a parent before its children, siblings in order). Writes the nodes whose box
 * holds (px, py), half-open, topmost first; returns how many (<= cap). */
size_t hs_pick(const hs_elem *e, size_t n, double px, double py, dom_node_id *out, size_t cap);

#endif /* FREEDOM_HIT_STACK_H */
