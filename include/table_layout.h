/* table_layout (tl_) -- used column widths of a table (automatic table layout).
 *
 * CSS 2.1 section 17.5.2.2, with the surplus distribution of css-tables-3 3.9. Pure, total,
 * allocation-free, reentrant: arithmetic over doubles with no I/O and no global state. The
 * caller measures each cell (min-content, max-content, declared width) and this module decides
 * how wide every column is.
 *
 * Contract, error table and the out-of-scope list live in spec/table_layout.md.
 */
#ifndef FREEDOM_TABLE_LAYOUT_H
#define FREEDOM_TABLE_LAYOUT_H

#ifdef __cplusplus
#error "Freedom is pure C11 by policy; C++ is not supported."
#endif

#include <stddef.h>

/* Columns one table may have. A table past this is laid out by the caller's fallback. */
#define TL_MAX_COLS 64u

/* Largest width (px) any input may carry; larger values are capped. */
#define TL_WIDTH_MAX 1.0e9

/* A cell's percentage width is carried in per-mille; this is 100%. */
#define TL_PER_MILLE 1000

typedef struct tl_cell {
    int    col;      /* first column the cell occupies, 0-based */
    int    span;     /* columns it covers; < 1 is read as 1 */
    double min_w;    /* min-content width of its border box, px */
    double max_w;    /* max-content width of its border box, px */
    double decl_w;   /* declared border-box width in px; < 0 means auto */
    int    pct;      /* declared width as per-mille of the table (width: N%); 0 = none */
} tl_cell;

/* Writes the used width of each of the ncols columns into out[] and returns the used width of
 * the whole table (columns plus the gaps between them).
 *
 * avail is the containing block's width; table_w the table's declared width already resolved to
 * px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space
 * between adjacent columns.
 *
 * Returns 0.0 and writes nothing when out is NULL or ncols is 0 or above TL_MAX_COLS. Every
 * non-finite or negative width in the input reads as 0, so no out[] entry is ever negative or
 * non-finite. */
double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  double avail, double table_w, double *out);

/* `table-layout: fixed` (CSS 2.1 17.5.2.1) for a table of declared width table_w: only the cells
 * passed -- the ones of the FIRST row -- say how wide a column is, by their declared width or
 * percentage (a spanning cell shares it evenly); the columns nobody sized split what is left, and
 * when every one is sized the surplus is shared in proportion. No content is measured. Returns the
 * table's used width: table_w, or more when the declared widths alone pass it. Same failure
 * contract as tl_columns, and 0.0 too when table_w is not a finite width >= 0. */
double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
                        double table_w, double *out);

/* The table's min-content and max-content widths (columns plus gaps): what it contributes
 * when it is itself a cell of an outer table. Either output may be NULL. Both are 0 for an
 * invalid ncols. */
void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  double *min_total, double *max_total);

/* Stretches a laid-out table of height used_h to fill_h (CSS 2.1 17.5.3): cell k covers
 * [y[k], y[k] + h[k]] from the table's top, rows are the distinct tops, gap separates them. The
 * surplus goes to the rows without a declared height -- to all of them when every row has one --
 * in proportion to their height (evenly when they are all empty) and the gaps stay. fixed[k] says
 * that cell k declares a height (it fixes its row when it does not span); NULL = none does. Writes the new edges to out_y/out_h (distinct from the inputs) and returns the new
 * height; used_h, with nothing written, when there is no surplus or an input is not finite.
 * O(n^3) worst case without allocating; n is one grid's cells (BT_MAX_CHILDREN). */
double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, double gap, double used_h, double fill_h,
                    double *out_y, double *out_h);

#endif /* FREEDOM_TABLE_LAYOUT_H */
