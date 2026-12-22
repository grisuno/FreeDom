/* border_collapse.c - see border_collapse.h and spec/border_collapse.md. */
#include "border_collapse.h"

#include <stdlib.h>

#include "css.h"

static int style_rank(int style) {
    static const int order[] = { CSS_BST_INSET, CSS_BST_GROOVE, CSS_BST_OUTSET, CSS_BST_RIDGE,
                                 CSS_BST_DOTTED, CSS_BST_DASHED, CSS_BST_SOLID, CSS_BST_DOUBLE };
    for (int k = 0; k < (int)(sizeof order / sizeof order[0]); ++k)
        if (order[k] == style) return k + 1;
    return 0;
}

bcl_side bcl_winner(bcl_side a, bcl_side b) {
    if (a.style == CSS_BST_HIDDEN) return a;
    if (b.style == CSS_BST_HIDDEN) return b;
    if (a.width != b.width) return (b.width > a.width) ? b : a;
    return (style_rank(b.style) > style_rank(a.style)) ? b : a;
}

/* The share of a border two cells split: the first cell (left or upper) takes the smaller half. Only a
 * plain line can be cut in two; any other style goes whole to the second. */
static bcl_side share(bcl_side w, int first) {
    int half = (w.style == CSS_BST_SOLID) ? w.width / 2 : 0;
    w.width = first ? half : w.width - half;
    if (w.width <= 0) w = (bcl_side){ 0, CSS_BST_NONE, w.color };
    return w;
}

static bcl_side whole(bcl_side w) {
    return (w.width > 0) ? w : (bcl_side){ 0, CSS_BST_NONE, w.color };
}

int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]) {
    if (cells == NULL || rows == NULL || table == NULL || n == 0 || nrows <= 0 || ncols <= 0) return 0;
    if ((size_t)nrows > BCL_MAX_SLOTS / (size_t)ncols || n > BCL_MAX_SLOTS) return 0;
    for (size_t i = 0; i < n; ++i) {
        const bcl_cell *c = &cells[i];
        if (c->row < 0 || c->col < 0 || c->rows < 1 || c->cols < 1 ||
            c->rows > nrows - c->row || c->cols > ncols - c->col) return 0;
    }
    size_t slots = (size_t)nrows * (size_t)ncols;
    size_t *at = (size_t *)calloc(slots, sizeof *at);          /* cell index + 1 of each slot */
    bcl_side (*out)[4] = calloc(n, sizeof *out);
    if (at == NULL || out == NULL) { free(at); free(out); return 0; }
    /* Overlapping cells (a rowspan crossing a colspan) keep the first owner of the slot. */
    for (size_t i = 0; i < n; ++i)
        for (int r = cells[i].row; r < cells[i].row + cells[i].rows; ++r)
            for (int c = cells[i].col; c < cells[i].col + cells[i].cols; ++c) {
                size_t *slot = &at[(size_t)r * (size_t)ncols + (size_t)c];
                if (*slot == 0) *slot = i + 1;
            }
    for (size_t i = 0; i < n; ++i) {
        const bcl_cell *c = &cells[i];
        const int r1 = c->row + c->rows, c1 = c->col + c->cols;
        for (int k = 0; k < 4; ++k) {
            const int horizontal = (k == BCL_TOP || k == BCL_BOTTOM), before = (k == BCL_TOP || k == BCL_LEFT);
            const int opposite = (k + 2) & 3;
            const int lo = horizontal ? c->col : c->row, hi = horizontal ? c1 : r1;
            const int line = (k == BCL_TOP) ? c->row - 1 : (k == BCL_BOTTOM) ? r1
                           : (k == BCL_LEFT) ? c->col - 1 : c1;
            const int outside = line < 0 || line >= (horizontal ? nrows : ncols);
            bcl_side w = c->side[k];
            int shared = 0;
            for (int t = lo; t < hi && !outside; ++t) {
                size_t o = horizontal ? at[(size_t)line * (size_t)ncols + (size_t)t]
                                      : at[(size_t)t * (size_t)ncols + (size_t)line];
                if (o == 0 || o == i + 1) continue;
                shared = 1;
                /* Alike, the left or upper cell's wins. */
                w = before ? bcl_winner(cells[o - 1].side[opposite], w) : bcl_winner(w, cells[o - 1].side[opposite]);
            }
            if (horizontal) {
                w = bcl_winner(w, rows[(size_t)(before ? c->row : r1 - 1) * 4 + (size_t)k]);
                if (!outside) w = bcl_winner(w, rows[(size_t)line * 4 + (size_t)opposite]);
            } else if (outside) {
                for (int t = lo; t < hi; ++t) w = bcl_winner(w, rows[(size_t)t * 4 + (size_t)k]);
            }
            if (outside) w = bcl_winner(w, table[k]);
            out[i][k] = shared ? share(w, !before) : whole(w);
        }
    }
    for (size_t i = 0; i < n; ++i)
        for (int k = 0; k < 4; ++k) cells[i].side[k] = out[i][k];
    free(at);
    free(out);
    return 1;
}
