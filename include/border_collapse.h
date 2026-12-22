/* border_collapse.h - conflict resolution of the collapsing border model (CSS 2.1 17.6.2).
 *
 * Contract: spec/border_collapse.md. Pure: cells and rows in, the border each cell paints out.
 * Neighbouring cells share one border, so each of them is given its half; a layout that puts
 * their boxes side by side with no spacing paints exactly the border that won. */
#ifndef BORDER_COLLAPSE_H
#define BORDER_COLLAPSE_H

#ifdef __cplusplus
#error "Freedom is C only"
#endif

#include <stddef.h>

/* Sides, clockwise. */
enum { BCL_TOP = 0, BCL_RIGHT, BCL_BOTTOM, BCL_LEFT };

/* Grid slots of the largest table resolved; a larger one keeps its own borders. */
#define BCL_MAX_SLOTS ((size_t)1 << 18)

typedef struct {
    int width;   /* px; 0 for none and hidden */
    int style;   /* css_border_style; CSS_BST_HIDDEN beats every other border */
    int color;
} bcl_side;

typedef struct {
    int      row, col, rows, cols;   /* grid position and spans, all inside [0, INT_MAX / 2] */
    bcl_side side[4];
} bcl_cell;

/* The border that wins between a and b; a when they are alike (17.6.2.1). */
bcl_side bcl_winner(bcl_side a, bcl_side b);

/* Rewrites the sides of cells[0, n): the shared borders halved, the outer ones whole. rows holds the
 * borders of nrows rows, four each. Returns 1, or 0 with the cells untouched (too large, no memory,
 * a cell out of the grid). */
int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);

#endif
