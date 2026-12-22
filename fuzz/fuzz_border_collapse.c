/* fuzz_border_collapse.c - any grid: no crash, refusal leaves the cells alone, and between two plain
 * neighbours the two halves add up to the border that won (spec/border_collapse.md). */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "border_collapse.h"
#include "css.h"

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size) {
    if (size < 6) return 0;
    int nrows = 1 + d[0] % 8, ncols = 1 + d[1] % 8, spans = d[2] & 1;
    d += 3;
    size -= 3;
    bcl_cell cell[64], was[64];
    bcl_side rows[8 * 4], table[4];
    size_t n = 0, p = 0;
#define NEXT (d[p++ % size])
#define SIDE ((bcl_side){ NEXT % 9, CSS_BST_NONE + NEXT % 10, NEXT })
    for (int r = 0; r < nrows; ++r)
        for (int c = 0; c < ncols; ++c) {
            bcl_cell *x = &cell[n++];
            *x = (bcl_cell){ .row = r, .col = c, .rows = spans ? 1 + NEXT % 4 : 1, .cols = spans ? 1 + NEXT % 4 : 1 };
            for (int k = 0; k < 4; ++k) x->side[k] = SIDE;
        }
    for (int k = 0; k < nrows * 4; ++k) rows[k] = SIDE;
    for (int k = 0; k < 4; ++k) table[k] = SIDE;
    memcpy(was, cell, sizeof cell);
    int ok = bcl_resolve(cell, n, rows, nrows, ncols, table);
    for (size_t i = 0; i < n; ++i)
        for (int k = 0; k < 4; ++k) {
            if (cell[i].side[k].width < 0) abort();
            if (!ok && memcmp(&cell[i].side[k], &was[i].side[k], sizeof(bcl_side)) != 0) abort();
        }
    if (!ok && !spans) abort();
    for (int r = 0; !spans && r < nrows; ++r)
        for (int c = 0; c + 1 < ncols; ++c) {
            size_t i = (size_t)(r * ncols + c);
            bcl_side w = bcl_winner(was[i].side[BCL_RIGHT], was[i + 1].side[BCL_LEFT]);
            int want = (w.style == CSS_BST_HIDDEN) ? cell[i].side[BCL_RIGHT].width + cell[i + 1].side[BCL_LEFT].width : w.width;
            if (cell[i].side[BCL_RIGHT].width + cell[i + 1].side[BCL_LEFT].width != want) abort();
        }
    return 0;
}
