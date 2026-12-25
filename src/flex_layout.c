/*
 * flex_layout — implementation: pure flexbox (single-line) and basic grid.
 *
 * No I/O, no global state, no dynamic allocation: fixed-size stack scratch buffers
 * bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line
 * model (9.7): grow distributes positive free space by grow factor and shrink distributes
 * negative free space by (shrink * basis); an item that meets its minimum or maximum is
 * frozen and the rest share again; justify-content then places leftover space.
 */

#include "flex_layout.h"

#include <math.h>
#include <stddef.h>
#include <string.h>

#define FX_EPS 1e-9

/* Negative inputs are clamped to zero (CSS treats them as invalid). */
static double nn(double v) {
    return (v > 0.0) ? v : 0.0;
}

double fx_hypothetical(double basis, double min, double max) {
    if (basis < 0.0 && isfinite(basis) && !(min > 0.0)) return basis;
    double v = nn(basis);
    if (max > 0.0 && v > max) v = max;
    return (v < nn(min)) ? nn(min) : v;
}

/* Resolving flexible lengths, CSS Flexbox 9.7 steps 1-5: sizes go to out[i].size. Each turn
 * freezes at least one item, so it ends in at most n turns. */
static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out) {
    unsigned char frozen[FX_MAX_ITEMS];
    double hypo_sum = 0.0;
    for (size_t i = 0; i < n; ++i) {
        out[i].size = fx_hypothetical(items[i].basis, items[i].min, items[i].max);
        hypo_sum += out[i].size;
    }
    int growing = hypo_sum <= inner;
    double initial_free = inner;
    for (size_t i = 0; i < n; ++i) {
        double base = nn(items[i].basis);
        double factor = nn(growing ? items[i].grow : items[i].shrink);
        frozen[i] = (unsigned char)(factor <= 0.0 ||
                                    (growing ? base > out[i].size : base < out[i].size));
        initial_free -= frozen[i] ? out[i].size : base;
    }
    for (size_t turn = 0; turn < n; ++turn) {
        double factors = 0.0, scaled = 0.0, free_space = inner;
        size_t live = 0;
        for (size_t i = 0; i < n; ++i) {
            if (frozen[i]) { free_space -= out[i].size; continue; }
            double base = nn(items[i].basis);
            double factor = nn(growing ? items[i].grow : items[i].shrink);
            free_space -= base;
            factors += factor;
            scaled += factor * base;
            ++live;
        }
        if (live == 0) return;
        if (factors < 1.0) {
            double part = initial_free * factors;
            if (fabs(part) < fabs(free_space)) free_space = part;
        }
        double violation = 0.0;
        double target[FX_MAX_ITEMS], used[FX_MAX_ITEMS];
        for (size_t i = 0; i < n; ++i) {
            if (frozen[i]) continue;
            double base = nn(items[i].basis);
            target[i] = base;
            if (growing && free_space > 0.0 && factors > 0.0)
                target[i] = base + free_space * (nn(items[i].grow) / factors);
            else if (!growing && free_space < 0.0 && scaled > 0.0)
                target[i] = base + free_space * (nn(items[i].shrink) * base / scaled);
            used[i] = fx_hypothetical(target[i], items[i].min, items[i].max);
            violation += used[i] - target[i];
        }
        for (size_t i = 0; i < n; ++i) {
            if (frozen[i]) continue;
            out[i].size = used[i];
            if (fabs(violation) <= FX_EPS || (violation > 0.0 && used[i] > target[i]) ||
                (violation < 0.0 && used[i] < target[i]))
                frozen[i] = 1;
        }
    }
}

fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                       fx_justify justify, fx_result *out) {
    if (n == 0) return FX_OK;
    if (items == NULL || out == NULL) return FX_ERR_NULL_ARG;
    if (avail < 0.0 || gap < 0.0 || n > FX_MAX_ITEMS) return FX_ERR_RANGE;

    double total_gap = gap * (double)(n - 1);
    resolve_flexible(items, n, avail - total_gap, out);

    /* Position along the main axis. Leftover space (only when items did not grow to
     * fill the line) is distributed per justify-content, added on top of the gap. */
    double used = total_gap;
    for (size_t i = 0; i < n; ++i) used += out[i].size;
    double leftover = avail - used;

    double start = 0.0, extra = 0.0;
    if (leftover > FX_EPS) {
        switch (justify) {
            case FX_JUSTIFY_END:    start = leftover;       break;
            case FX_JUSTIFY_CENTER: start = leftover / 2.0; break;
            case FX_JUSTIFY_SPACE_BETWEEN:
                if (n > 1) extra = leftover / (double)(n - 1);  /* single item: start */
                break;
            case FX_JUSTIFY_SPACE_AROUND: {
                double s = leftover / (double)n;
                start = s / 2.0;
                extra = s;
                break;
            }
            case FX_JUSTIFY_SPACE_EVENLY: {
                double s = leftover / (double)(n + 1);
                start = s;
                extra = s;
                break;
            }
            case FX_JUSTIFY_START:
            default:
                break;
        }
    }

    double cursor = start;
    for (size_t i = 0; i < n; ++i) {
        out[i].pos = cursor;
        cursor += out[i].size + gap + extra;
    }
    return FX_OK;
}

fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          double *col_x, double *col_w) {
    return fx_grid_columns_weighted(avail, ncols, gap, NULL, 0, col_x, col_w);
}

int fx_grid_column_count(int flow, int cols, int rows, size_t items) {
    long n = (cols > 0) ? cols : 1;
    if (flow == 2) {
        size_t per = (rows > 1) ? (size_t)rows : 1;
        size_t need = items / per + (items % per != 0);
        if (need > (size_t)n) n = (need > FX_GRID_COLS_MAX) ? (long)FX_GRID_COLS_MAX : (long)need;
    }
    if (n > (long)FX_GRID_COLS_MAX) n = (long)FX_GRID_COLS_MAX;
    return (int)n;
}

size_t fx_autofill_count(double avail, double gap, double minw) {
    if (!(avail >= 0.0) || !(gap >= 0.0) || !(minw > 0.0)) return 1;
    double denom = minw + gap;
    if (!(denom > 0.0)) return 1;
    double fit = (avail + gap) / denom;
    if (!(fit >= 1.0)) return 1;
    if (fit > (double)FX_MAX_ITEMS) return FX_MAX_ITEMS;
    return (size_t)fit;
}

fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                                   const int *track, size_t ntrack,
                                   double *col_x, double *col_w) {
    if (ncols == 0) return FX_OK;
    if (avail < 0.0 || gap < 0.0 || ncols > FX_MAX_ITEMS) return FX_ERR_RANGE;
    if (col_x == NULL || col_w == NULL) return FX_ERR_NULL_ARG;

    double fixed = 0.0, frsum = 0.0;
    for (size_t i = 0; i < ncols; ++i) {
        int t = (track != NULL && i < ntrack) ? track[i] : 0;
        if (t > 0) fixed += (double)t;
        else if (t < 0) frsum += (double)(-t) / 100.0;
        else frsum += 1.0;   /* auto = a 1fr share */
    }
    double remaining = avail - gap * (double)(ncols - 1) - fixed;
    if (remaining < 0.0) remaining = 0.0;  /* fixed overflow: fr tracks collapse to 0 */

    double x = 0.0;
    for (size_t i = 0; i < ncols; ++i) {
        int t = (track != NULL && i < ntrack) ? track[i] : 0;
        double w;
        if (t > 0) {
            w = (double)t;
        } else {
            double fr = (t < 0) ? (double)(-t) / 100.0 : 1.0;
            w = (frsum > 0.0) ? remaining * fr / frsum : 0.0;
        }
        col_x[i] = x;
        col_w[i] = w;
        x += w + gap;
    }
    return FX_OK;
}

fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                                 const int *track, const int *minv, size_t ntrack,
                                 double *col_x, double *col_w) {
    if (ncols == 0) return FX_OK;
    if (avail < 0.0 || gap < 0.0 || ncols > FX_MAX_ITEMS) return FX_ERR_RANGE;
    if (col_x == NULL || col_w == NULL) return FX_ERR_NULL_ARG;

    double base[FX_MAX_ITEMS], limit[FX_MAX_ITEMS], flex[FX_MAX_ITEMS];
    double sum_base = 0.0;
    for (size_t i = 0; i < ncols; ++i) {
        int t = (track != NULL && i < ntrack) ? track[i] : 0;
        int m = (minv != NULL && i < ntrack) ? minv[i] : 0;
        double lo = (m > 0) ? (double)(m - 1) : 0.0;
        flex[i] = 0.0;
        if (t > 0) {                      /* px maximum: fixed unless a minmax */
            base[i] = (m > 0) ? lo : (double)t;
            limit[i] = ((double)t > base[i]) ? (double)t : base[i];
        } else {                          /* fr (auto = 1fr): flexible */
            base[i] = lo;
            limit[i] = base[i];
            flex[i] = (t < 0) ? (double)(-t) / 100.0 : 1.0;
        }
        col_w[i] = base[i];
        sum_base += base[i];
    }
    double free_space = avail - gap * (double)(ncols - 1) - sum_base;

    /* Maximize tracks (12.6): the px-limited ones grow equally to their limits. */
    for (size_t pass = 0; pass < ncols && free_space > 1e-9; ++pass) {
        size_t k = 0;
        for (size_t i = 0; i < ncols; ++i) if (col_w[i] < limit[i]) ++k;
        if (k == 0) break;
        double share = free_space / (double)k;
        for (size_t i = 0; i < ncols; ++i) {
            double room = limit[i] - col_w[i];
            if (room <= 0.0) continue;
            double add = (share < room) ? share : room;
            col_w[i] += add;
            free_space -= add;
        }
    }

    /* Expand flexible tracks (12.7): an fr track whose base exceeds its share is
     * inflexible at its base; the space is re-shared among the rest. */
    double space = free_space;
    for (size_t i = 0; i < ncols; ++i) if (flex[i] > 0.0) space += base[i];
    unsigned char rigid[FX_MAX_ITEMS] = { 0 };
    double fr_size = 0.0;
    for (size_t pass = 0; pass <= ncols; ++pass) {
        double fsum = 0.0, sp = space;
        for (size_t i = 0; i < ncols; ++i) {
            if (flex[i] <= 0.0) continue;
            if (rigid[i]) sp -= base[i]; else fsum += flex[i];
        }
        if (sp < 0.0) sp = 0.0;
        fr_size = (fsum > 0.0) ? sp / fsum : 0.0;
        int changed = 0;
        for (size_t i = 0; i < ncols; ++i)
            if (flex[i] > 0.0 && !rigid[i] && base[i] > flex[i] * fr_size) { rigid[i] = 1; changed = 1; }
        if (!changed) break;
    }
    double x = 0.0;
    for (size_t i = 0; i < ncols; ++i) {
        if (flex[i] > 0.0) col_w[i] = rigid[i] ? base[i] : flex[i] * fr_size;
        col_x[i] = x;
        x += col_w[i] + gap;
    }
    return FX_OK;
}

fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                             const int *row_span,
                             const int *fixed_row, const int *fixed_col,
                             size_t *out_row, size_t *out_col) {
    if (nitems == 0) return FX_OK;
    if (ncols == 0 || nitems > FX_MAX_ITEMS) return FX_ERR_RANGE;
    if (out_row == NULL || out_col == NULL) return FX_ERR_NULL_ARG;
    /* Occupancy is one 64-bit mask per row, and `1ull << sp` with sp >= 64 is UB.
     * repeat(auto-fill) can reach BT_MAX_CHILDREN (128) tracks, so cap the column
     * count the masks address; a grid that wide places on its first 63 tracks. */
    if (ncols > 63) ncols = 63;

    /* Track columns occupied by row-spanning items from previous rows.
     * occ[r] bitmask: bit c set = column c is taken by a spanning item. */
    size_t occ[FX_MAX_ITEMS];  /* max rows <= nitems */
    size_t nocc = 0;
    for (size_t i = 0; i < FX_MAX_ITEMS; ++i) occ[i] = 0;

    /* Pass 1 -- EXPLICIT placement (CSS Grid 1 section 8.3). An item whose cell the
     * author named takes that rectangle and marks it occupied, BEFORE any automatic
     * item is placed, so the automatic ones can flow around it (section 8.5). Doing
     * it in one interleaved pass instead would let an earlier automatic item sit in
     * a cell a later named item owns. With fixed_row/fixed_col NULL this pass places
     * nothing and the loop below is bit-for-bit the pre-2026-08-14 algorithm. */
    for (size_t i = 0; i < nitems; ++i) {
        int fr = (fixed_row != NULL) ? fixed_row[i] : -1;
        int fc = (fixed_col != NULL) ? fixed_col[i] : -1;
        /* Only a definite ROW is placed up front (8.5 step 2). A definite column
         * with an auto row rides the cursor in pass 2 (step 4): pinning it to row 0
         * stacked every `grid-column: 1 / -1` banner on top of each other. */
        if (fr < 0) continue;
        size_t sp = 1;
        if (span != NULL && span[i] > 1)
            sp = ((size_t)span[i] > ncols) ? ncols : (size_t)span[i];
        size_t rsp = 1;
        if (row_span != NULL && row_span[i] > 1)
            rsp = (size_t)row_span[i];
        /* A cell outside the grid is CLAMPED, not dropped: an item at the edge is
         * a smaller error than an item that disappears. */
        size_t pr = (size_t)fr;
        /* The row is NOT bounded by the item count: a named area may legitimately
         * sit in the fourth row of a template with one item in it. The only real
         * bound is the occupancy array. */
        if (pr >= FX_MAX_ITEMS) pr = FX_MAX_ITEMS - 1;
        while (nocc <= pr) { occ[nocc] = 0; ++nocc; }
        size_t pc = (fc > 0) ? (size_t)fc : 0;
        if (pc >= ncols) pc = ncols - 1;
        if (pc + sp > ncols) sp = ncols - pc;
        if (fc < 0) {
            /* Definite row, auto column: the first span-wide gap in that row. */
            for (size_t k = 0; k + sp <= ncols; ++k)
                if (!(occ[pr] & (((1ull << sp) - 1ull) << k))) { pc = k; break; }
        }
        out_row[i] = pr;
        out_col[i] = pc;
        size_t mask = ((1ull << sp) - 1ull) << pc;
        for (size_t kr = pr; kr < pr + rsp && kr < FX_MAX_ITEMS; ++kr) {
            while (nocc <= kr) { occ[nocc] = 0; ++nocc; }
            occ[kr] |= mask;
        }
    }

    /* Pass 2 -- AUTOMATIC placement over whatever cells are left. */
    size_t r = 0, c = 0;
    for (size_t i = 0; i < nitems; ++i) {
        if (fixed_row != NULL && fixed_row[i] >= 0) continue;   /* placed above */
        size_t sp = 1;
        if (span != NULL && span[i] > 1)
            sp = ((size_t)span[i] > ncols) ? ncols : (size_t)span[i];
        size_t rsp = 1;
        if (row_span != NULL && row_span[i] > 1)
            rsp = (size_t)row_span[i];
        int fc = (fixed_col != NULL) ? fixed_col[i] : -1;
        if (fc >= 0) {
            /* 8.5 step 4, definite column: move the cursor to that column (a step
             * back means the next row), then down until the cells are free. */
            size_t pc = ((size_t)fc >= ncols) ? ncols - 1 : (size_t)fc;
            if (pc + sp > ncols) sp = ncols - pc;
            if (pc < c) ++r;
            c = pc;
            size_t mask = ((1ull << sp) - 1ull) << pc;
            for (;;) {
                if (r >= FX_MAX_ITEMS) return FX_ERR_RANGE;
                while (nocc <= r) { occ[nocc] = 0; ++nocc; }
                if (!(occ[r] & mask)) break;
                ++r;
            }
            out_row[i] = r;
            out_col[i] = pc;
            for (size_t kr = r + 1; kr < r + rsp && kr < FX_MAX_ITEMS; ++kr) {
                while (nocc <= kr) { occ[nocc] = 0; ++nocc; }
                occ[kr] |= mask;
            }
            c = pc + sp;
            if (c >= ncols) { ++r; c = 0; }
            continue;
        }

        /* Find the first row where `sp` consecutive columns are free,
         * accounting for occupied cells from row-spanning items above.
         * Start from current `r,c` (the cursor was advanced past the
         * previous item). If this is a fresh function call r=c=0. */
        int placed = 0;
        while (!placed && r < FX_MAX_ITEMS) {
            /* Ensure occ has an entry for this row. */
            while (nocc <= r) { occ[nocc] = 0; ++nocc; }
            /* Search forward from current column. If c was advanced past
             * ncols on the previous item, this inner loop body won't
             * execute and we'll move to the next row below. */
            while (c + sp <= ncols) {
                size_t mask = ((1ull << sp) - 1ull) << c;
                if (mask == 0 || !(occ[r] & mask)) { placed = 1; break; }
                ++c;
            }
            if (!placed) { ++r; c = 0; }
        }
        if (!placed) return FX_ERR_RANGE;

        out_row[i] = r;
        out_col[i] = c;

        /* Advance the cursor so the next item does not re-use these cols. */
        c += sp;
        if (c >= ncols) { ++r; c = 0; }

        /* If this item spans multiple rows, mark its occupied columns in
         * the subsequent (rsp - 1) rows so later items skip them. */
        if (rsp > 1) {
            size_t mask = ((1ull << sp) - 1ull) << out_col[i];
            /* From the item's OWN row: the cursor may already have wrapped. */
            for (size_t kr = out_row[i] + 1; kr < out_row[i] + rsp && kr < FX_MAX_ITEMS; ++kr) {
                while (nocc <= kr) { occ[nocc] = 0; ++nocc; }
                occ[kr] |= mask;
            }
        }
    }
    return FX_OK;
}


/* --- grid-template-areas: named placement (spec/grid_areas.md) --------------- */

unsigned fx_grid_area_hash(const char *name) {
    if (name == NULL) return 0u;
    /* Trim both ends first, so the hash of a template token and the hash of the
     * item's `grid-area` value agree no matter how either was spaced. */
    const char *b = name;
    while (*b == ' ' || *b == '\t' || *b == '\n' || *b == '\r' || *b == '\f') ++b;
    const char *e = b;
    while (*e != '\0') ++e;
    while (e > b && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\n' ||
                     e[-1] == '\r' || e[-1] == '\f')) --e;
    if (e == b) return 0u;

    /* FNV-1a, 32-bit. */
    unsigned h = 2166136261u;
    for (const char *p = b; p < e; ++p) {
        h ^= (unsigned char)*p;
        h *= 16777619u;
    }
    /* 0 is reserved for "no name" (the null cell token), so a name that hashes to
     * it is nudged; the alternative is a name that silently reads as a hole. */
    return (h == 0u) ? 1u : h;
}

/* True for the null cell token: a single `.` or a run of them (CSS Grid 1 7.3). */
static int area_token_is_null_cell(const char *tok, size_t len) {
    if (len == 0) return 0;
    for (size_t i = 0; i < len; ++i) if (tok[i] != '.') return 0;
    return 1;
}

fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out) {
    if (tmpl == NULL || out == NULL) return FX_ERR_NULL_ARG;
    out->rows = 0;
    out->cols = 0;
    for (size_t i = 0; i < FX_AREA_MAX_CELLS; ++i) out->cell[i] = 0u;

    int rows = 0, cols = -1;
    const char *p = tmpl;
    while (*p != '\0') {
        /* Each ROW of the template is one quoted string; anything between them is
         * ignored (that is where the `grid-template` shorthand's track sizes live). */
        while (*p != '\0' && *p != '\'' && *p != '"') ++p;
        if (*p == '\0') break;
        char quote = *p++;
        const char *row_start = p;
        while (*p != '\0' && *p != quote) ++p;
        if (*p == '\0') { out->rows = 0; return FX_ERR_RANGE; }  /* unterminated */
        const char *row_end = p++;

        if (rows >= FX_AREA_MAX_ROWS) { out->rows = 0; return FX_ERR_RANGE; }

        /* Split this row into whitespace-separated cell tokens. */
        int c = 0;
        const char *q = row_start;
        while (q < row_end) {
            while (q < row_end && (*q == ' ' || *q == '\t')) ++q;
            if (q >= row_end) break;
            const char *tok = q;
            while (q < row_end && *q != ' ' && *q != '\t') ++q;
            size_t len = (size_t)(q - tok);

            if (c >= FX_AREA_MAX_COLS) { out->rows = 0; return FX_ERR_RANGE; }
            size_t idx = (size_t)rows * (size_t)FX_AREA_MAX_COLS + (size_t)c;
            if (idx >= FX_AREA_MAX_CELLS) { out->rows = 0; return FX_ERR_RANGE; }

            if (area_token_is_null_cell(tok, len) || len >= FX_AREA_NAME_MAX) {
                /* A null cell, or a name too long to hold: both are HOLES. An
                 * over-long name is deliberately not truncated -- truncating would
                 * invent a different name and could collide with a real one. */
                out->cell[idx] = 0u;
            } else {
                char name[FX_AREA_NAME_MAX];
                for (size_t k = 0; k < len; ++k) name[k] = tok[k];
                name[len] = '\0';
                out->cell[idx] = fx_grid_area_hash(name);
            }
            ++c;
        }

        if (c == 0) { out->rows = 0; return FX_ERR_RANGE; }      /* empty row */
        /* Every row must declare the same number of columns; CSS 7.3 calls a ragged
         * template invalid, and a ragged grid has no defined geometry to place into. */
        if (cols < 0) cols = c;
        else if (c != cols) { out->rows = 0; return FX_ERR_RANGE; }
        ++rows;
    }

    if (rows == 0 || cols <= 0) { out->rows = 0; return FX_ERR_RANGE; }
    if ((size_t)rows * (size_t)cols > FX_AREA_MAX_CELLS) { out->rows = 0; return FX_ERR_RANGE; }

    /* Cells were written on an FX_AREA_MAX_COLS stride so a ragged template could be
     * detected before committing; compact to the real stride now that cols is known. */
    if (cols != FX_AREA_MAX_COLS) {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                out->cell[(size_t)r * (size_t)cols + (size_t)c] =
                    out->cell[(size_t)r * (size_t)FX_AREA_MAX_COLS + (size_t)c];
            }
        }
    }
    out->rows = rows;
    out->cols = cols;
    return FX_OK;
}

fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int *row, int *col, int *row_span, int *col_span) {
    if (m == NULL || row == NULL || col == NULL ||
        row_span == NULL || col_span == NULL) return FX_ERR_NULL_ARG;
    if (name == 0u || m->rows <= 0 || m->cols <= 0) return FX_ERR_RANGE;

    int r0 = m->rows, r1 = -1, c0 = m->cols, c1 = -1;
    int found = 0;
    for (int r = 0; r < m->rows; ++r) {
        for (int c = 0; c < m->cols; ++c) {
            if (m->cell[(size_t)r * (size_t)m->cols + (size_t)c] != name) continue;
            found = 1;
            if (r < r0) r0 = r;
            if (r > r1) r1 = r;
            if (c < c0) c0 = c;
            if (c > c1) c1 = c;
        }
    }
    if (!found) return FX_ERR_RANGE;

    /* A named area is rectangular BY DEFINITION (CSS Grid 1 7.3): if the bounding
     * box holds a cell that is not this name, the template is invalid. Reporting
     * that as "no placement" degrades the one item to auto-placement instead of
     * silently giving it a rectangle that covers someone else's cells. */
    for (int r = r0; r <= r1; ++r) {
        for (int c = c0; c <= c1; ++c) {
            if (m->cell[(size_t)r * (size_t)m->cols + (size_t)c] != name)
                return FX_ERR_RANGE;
        }
    }

    *row = r0;
    *col = c0;
    *row_span = r1 - r0 + 1;
    *col_span = c1 - c0 + 1;
    return FX_OK;
}

/* Shared packer: wrap == 0 is the single-row v1 contract (overflow clamps in
 * place); wrap != 0 starts a new row (cursors reset) for an item that no longer
 * fits between the cursors, reporting rows via out_row. Half-pixel tolerance so
 * a 99.8% item is not wrapped by floating-point jitter. */
static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                                 double avail, double gap, int wrap, const double *quant,
                                 double *out_x, size_t *out_row) {
    if (n == 0) return FX_OK;
    if (width == NULL || side == NULL || out_x == NULL ||
        (wrap && out_row == NULL))
        return FX_ERR_NULL_ARG;
    if (avail < 0.0 || gap < 0.0 || n > FX_MAX_ITEMS) return FX_ERR_RANGE;

    double cur_l = 0.0;      /* left cursor advances rightward */
    double cur_r = avail;    /* right cursor advances leftward */
    size_t row = 0;
    int row_used = 0;
    double row_quant = 0.0;   /* summed storage quanta of the row (spec/float.md §7c.2b) */
    for (size_t i = 0; i < n; ++i) {
        double w = nn(width[i]);
        double q = (quant != NULL) ? nn(quant[i]) : 0.0;
        if (wrap && row_used) {
            double tol = 0.5 + row_quant + q;
            int fits = (side[i] == 1) ? (cur_r - w >= cur_l - tol)
                                      : (cur_l + w <= cur_r + tol);
            if (!fits) {
                ++row;
                cur_l = 0.0;
                cur_r = avail;
                row_used = 0;
                row_quant = 0.0;
            }
        }
        row_quant += q;
        if (side[i] == 1) {          /* right float: pack from the right edge */
            double x = cur_r - w;
            if (x < 0.0) x = 0.0;
            out_x[i] = x;
            cur_r = x - gap;
        } else {                     /* left float (default): pack from the left edge */
            out_x[i] = (cur_l < 0.0) ? 0.0 : cur_l;
            cur_l += w + gap;
        }
        if (out_row != NULL) out_row[i] = row;
        row_used = 1;
    }
    return FX_OK;
}

fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                          double avail, double *out_l, double *out_r) {
    if (out_l == NULL || out_r == NULL) return FX_ERR_NULL_ARG;
    if (r == NULL && n > 0) return FX_ERR_NULL_ARG;
    if (h < 0.0 || avail < 0.0 || n > FX_MAX_ITEMS) return FX_ERR_RANGE;

    double left = 0.0;
    double right_edge = avail;      /* innermost left edge of any right float */
    for (size_t i = 0; i < n; ++i) {
        /* Half-open overlap: a line that starts exactly at a float's bottom has
         * cleared it and returns to the full width. A zero-height line (measured
         * before its height is known) still consults a float starting at its y,
         * hence the `>=` on the top edge rather than a strict band intersection. */
        if (r[i].bottom <= y) continue;
        if (r[i].top > y + h) continue;
        if (h > 0.0 && r[i].top >= y + h) continue;
        if (r[i].side == 1) {
            if (r[i].edge < right_edge) right_edge = r[i].edge;
        } else {
            if (r[i].edge > left) left = r[i].edge;
        }
    }
    double right = avail - right_edge;
    if (left < 0.0) left = 0.0;
    if (right < 0.0) right = 0.0;

    /* Fail-open geometry: a float wider than its container (or a left and a right
     * float that together overflow it) must still leave a usable line box. The left
     * inset yields first, since dropping it keeps text inside the content rect. */
    double room = avail - FX_FLOAT_MIN_LINE;
    if (room < 0.0) room = 0.0;
    if (right > room) right = room;
    if (left > room - right) left = room - right;
    if (left < 0.0) left = 0.0;

    *out_l = left;
    *out_r = right;
    return FX_OK;
}

fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        double avail, double gap, double *out_x) {
    return float_pack_impl(width, side, n, avail, gap, 0, NULL, out_x, NULL);
}

fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                             double avail, double gap, double *out_x,
                             size_t *out_row) {
    return float_pack_impl(width, side, n, avail, gap, 1, NULL, out_x, out_row);
}

/* Margin-aware float packing (spec/float.md §7c.2). The outer width is what the
 * cursor discipline sees; the reported x is where the BORDER lands. A fixed
 * scratch array (no allocation) holds the outer widths: FX_MAX_ITEMS bounds n
 * (checked below like the shared impl does), so the buffer cannot overflow. */
fx_status fx_float_pack_m(const double *width, const int *side,
                          const double *ml, const double *mr, size_t n,
                          double avail, double gap,
                          double *out_x, size_t *out_row) {
    return fx_float_pack_mq(width, side, ml, mr, NULL, n, avail, gap, out_x, out_row);
}

fx_status fx_float_pack_mq(const double *width, const int *side,
                           const double *ml, const double *mr, const double *quant,
                           size_t n, double avail, double gap,
                           double *out_x, size_t *out_row) {
    if (n == 0) return FX_OK;
    if (width == NULL || side == NULL || ml == NULL || mr == NULL ||
        out_x == NULL || out_row == NULL)
        return FX_ERR_NULL_ARG;
    if (avail < 0.0 || gap < 0.0 || n > FX_MAX_ITEMS) return FX_ERR_RANGE;
    double outer[FX_MAX_ITEMS] = { 0.0 };
    for (size_t i = 0; i < n; ++i) {
        /* Signed arithmetic, THEN clamped: a negative margin narrows the slot
         * (the holy-grail pull-up), a positive one widens it. An outer width
         * below zero (margins more negative than the border is wide) reads as
         * zero room taken — fail-open geometry, never an error. */
        double o = width[i] + ml[i] + mr[i];
        outer[i] = (o > 0.0) ? o : 0.0;
    }
    double packed[FX_MAX_ITEMS];
    size_t row[FX_MAX_ITEMS];
    fx_status st = float_pack_impl(outer, side, n, avail, gap, 1, quant, packed, row);
    if (st != FX_OK) return st;
    for (size_t i = 0; i < n; ++i) {
        /* The margin box sits at the packed position; the border sits one (signed)
         * left margin inside it. Deliberately NOT clamped to >= 0: a negative
         * margin legally pulls the border off-band, which is where CSS puts it. */
        out_x[i] = packed[i] + ml[i];
        out_row[i] = row[i];
    }
    return FX_OK;
}

void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col) {
    if (row == NULL || col == NULL) return;
    if (ncols == 0) {
        *row = 0;
        *col = 0;
        return;
    }
    *row = index / ncols;
    *col = index % ncols;
}

/* CSS Flexbox 4.5. See the contract in flex_layout.h. */
fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                          const unsigned char *auto_r, double avail, double gap) {
    if (n == 0) return FX_OK;
    if (res == NULL || auto_l == NULL || auto_r == NULL) return FX_ERR_NULL_ARG;
    if (avail < 0.0 || gap < 0.0 || n > FX_MAX_ITEMS) return FX_ERR_RANGE;
    double used = gap * (double)(n - 1);
    size_t nauto = 0;
    for (size_t i = 0; i < n; ++i) {
        used += nn(res[i].size);
        nauto += (auto_l[i] != 0) + (auto_r[i] != 0);
    }
    double free_space = avail - used;
    if (nauto == 0 || !(free_space > 0.0)) return FX_OK;
    double share = free_space / (double)nauto;
    double pen = 0.0;
    for (size_t i = 0; i < n; ++i) {
        if (auto_l[i]) pen += share;
        res[i].pos = pen;
        pen += nn(res[i].size) + (auto_r[i] ? share : 0.0) + gap;
    }
    return FX_OK;
}

double fx_auto_min_size(double min_content, double basis, double author_min,
                        int scroll_container) {
    /* An explicit author min-width means min-width is not `auto`, so the automatic
     * minimum size never applies -- it wins whether it is larger or smaller. */
    if (author_min >= 0.0) return author_min;
    /* A scroll container's automatic minimum size is 0: its content can be scrolled
     * (or clipped) rather than forcing the box wider. */
    if (scroll_container) return 0.0;
    double mc = nn(min_content);
    /* No specified size (negative, or NaN): nothing clamps the content size
     * suggestion. `flex:1 1 0%` has a flex-basis of 0 but no `width`, so the item
     * keeps its min-content rather than collapsing with its base size. */
    if (!(basis >= 0.0)) return mc;
    /* Content size suggestion, clamped by the specified size suggestion. */
    return (mc < basis) ? mc : basis;
}

fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
                           double gap, int *out_n, double *out_w) {
    if (out_n == NULL || out_w == NULL) return FX_ERR_NULL_ARG;

    if (!(avail_w > 0.0)) { *out_n = 1; *out_w = (avail_w > 0.0) ? avail_w : 1.0; return FX_OK; }
    if (!(gap > 0.0)) gap = 0.0;

    int have_count = (column_count > 0);
    int have_width = (column_width > 0.0);

    int n;
    if (!have_count && !have_width) {
        /* Not a multi-column container. Fail closed: with neither property the
         * element must lay out exactly as it did before this feature existed. */
        *out_n = 1;
        *out_w = avail_w;
        return FX_OK;
    }
    if (!have_width) {
        n = column_count;
    } else {
        /* How many columns of at least column_width fit, gaps included. */
        double fit = (avail_w + gap) / (column_width + gap);
        n = (fit >= 1.0) ? (int)fit : 1;
        if (have_count && column_count < n) n = column_count;
    }
    if (n < 1) n = 1;
    if (n > (int)FX_MAX_COLUMNS) n = (int)FX_MAX_COLUMNS;

    double w = (avail_w - gap * (double)(n - 1)) / (double)n;
    if (!(w >= 1.0)) w = 1.0;

    *out_n = n;
    *out_w = w;
    return FX_OK;
}

fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                              int *out_col, double *out_colh) {
    if (ncol < 1 || ncol > (int)FX_MAX_COLUMNS) return FX_ERR_RANGE;
    if (n > FX_MAX_ITEMS) return FX_ERR_RANGE;
    if (out_colh == NULL) return FX_ERR_NULL_ARG;
    for (int c = 0; c < ncol; ++c) out_colh[c] = 0.0;
    if (n == 0) return FX_OK;
    if (heights == NULL || out_col == NULL) return FX_ERR_NULL_ARG;

    double total = 0.0;
    for (size_t i = 0; i < n; ++i) if (heights[i] > 0.0) total += heights[i];
    double target = total / (double)ncol;

    int c = 0;
    double acc = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double h = (heights[i] > 0.0) ? heights[i] : 0.0;
        /* Move on once this column has reached the balanced target, but never
         * leave a column empty just to honour it, and never run past the last
         * column -- the remainder always lands somewhere. */
        if (c < ncol - 1 && acc > 0.0 && acc >= target) {
            ++c;
            acc = 0.0;
        }
        out_col[i] = c;
        acc += h;
        out_colh[c] += h;
    }
    return FX_OK;
}

const char *fx_justify_name(fx_justify j) {
    switch (j) {
        case FX_JUSTIFY_START:         return "start";
        case FX_JUSTIFY_END:           return "end";
        case FX_JUSTIFY_CENTER:        return "center";
        case FX_JUSTIFY_SPACE_BETWEEN: return "space-between";
        case FX_JUSTIFY_SPACE_AROUND:  return "space-around";
        case FX_JUSTIFY_SPACE_EVENLY:  return "space-evenly";
        case FX_JUSTIFY_NORMAL:        return "normal";
    }
    return "start";
}

fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
                          double inner_h, int justify, int reverse,
                          double *y_out, double *h_out, double *extent) {
    return fx_column_place_m(h, grow, NULL, n, gap, inner_h, justify, reverse,
                             y_out, h_out, extent);
}

fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
                            size_t n, double gap, double inner_h, int justify,
                            int reverse, double *y_out, double *h_out, double *extent) {
    if (extent != NULL) *extent = 0.0;
    if (n == 0) return FX_OK;
    if (h == NULL || y_out == NULL || h_out == NULL) return FX_ERR_NULL_ARG;
    if (gap < 0.0) gap = 0.0;
    double sum = 0.0, gsum = 0.0;
    for (size_t i = 0; i < n; ++i) {
        h_out[i] = (h[i] > 0.0) ? h[i] : 0.0;
        sum += h_out[i];
        if (grow != NULL && grow[i] > 0.0) gsum += grow[i];
    }
    sum += gap * (double)(n - 1);
    double free_px = (inner_h > 0.0) ? inner_h - sum : 0.0;
    if (free_px < 0.0) free_px = 0.0;
    if (free_px > 0.0 && gsum > 0.0) {
        for (size_t i = 0; i < n; ++i)
            if (grow[i] > 0.0) h_out[i] += free_px * grow[i] / gsum;
        free_px = 0.0;
    }
    /* Auto margins take whatever grow left (Flexbox 8.1), and then there is no
     * free space for justify-content. */
    double per_auto = 0.0;
    if (free_px > 0.0 && mauto != NULL) {
        int na = 0;
        for (size_t i = 0; i < n; ++i)
            na += ((mauto[i] & FX_MAUTO_TOP) != 0) + ((mauto[i] & FX_MAUTO_BOTTOM) != 0);
        if (na > 0) { per_auto = free_px / (double)na; free_px = 0.0; }
    }
    double lead = 0.0, between = gap;
    switch (justify) {
        case FX_JUSTIFY_END:    lead = free_px; break;
        case FX_JUSTIFY_CENTER: lead = free_px / 2.0; break;
        case FX_JUSTIFY_SPACE_BETWEEN:
            if (n > 1) between += free_px / (double)(n - 1);
            else lead = 0.0;
            break;
        case FX_JUSTIFY_SPACE_AROUND:
            lead = free_px / (double)(2 * n);
            between += free_px / (double)n;
            break;
        case FX_JUSTIFY_SPACE_EVENLY:
            lead = free_px / (double)(n + 1);
            between += lead;
            break;
        default: break;
    }
    double y = lead;
    for (size_t k = 0; k < n; ++k) {
        size_t i = reverse ? n - 1 - k : k;
        if (mauto != NULL && (mauto[i] & FX_MAUTO_TOP)) y += per_auto;
        y_out[i] = y;
        y += h_out[i];
        if (mauto != NULL && (mauto[i] & FX_MAUTO_BOTTOM)) y += per_auto;
        if (extent != NULL) *extent = y;
        if (k + 1 < n) y += between;
    }
    return FX_OK;
}

double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r) {
    double room = avail - w;
    if (room <= 0.0) return 0.0;
    if (mauto_l && mauto_r) return room / 2.0;
    if (mauto_l) return room;
    if (mauto_r) return 0.0;
    if (align == 1) return room / 2.0;
    if (align == 2) return room;
    return 0.0;
}

/* ASCII whitespace per CSS Syntax (tab, LF, FF, CR, space). */
static int gl_ws(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

static int gl_lower(char c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; }

/* Case-insensitive keyword at [p, p+n) followed by end or whitespace. */
static int gl_kw(const char *p, const char *end, const char *kw) {
    size_t k = 0;
    for (; kw[k] != '\0'; ++k)
        if (p + k >= end || gl_lower(p[k]) != kw[k]) return 0;
    return (p + k == end) || gl_ws(p[k]);
}

/* A CSS <integer> (optional sign, digits only) filling exactly [p, end). The
 * magnitude SATURATES at cap (anti-DoS clamp like every other CSS factor; it also
 * keeps the accumulation overflow-free on a hostile digit string). */
static int gl_int(const char *p, const char *end, long cap, long *out) {
    int neg = 0;
    if (p < end && (*p == '+' || *p == '-')) { neg = (*p == '-'); ++p; }
    if (p >= end) return 0;
    long v = 0;
    for (; p < end; ++p) {
        if (*p < '0' || *p > '9') return 0;
        if (v < cap) v = v * 10 + (*p - '0');
        if (v > cap) v = cap;
    }
    *out = neg ? -v : v;
    return 1;
}

#define GL_FNV_SEED 2166136261u

/* The low 30 bits of the FNV-1a fx_grid_area_hash runs. FNV only multiplies and xors
 * low bytes, so those bits depend on nothing above them: the hash of "a-start" can be
 * continued from the hash of "a", with no text kept. */
static unsigned gl_hash(unsigned h, const char *p, const char *end) {
    for (; p < end; ++p) {
        h ^= (unsigned char)*p;
        h *= 16777619u;
    }
    return h & FX_GL_NAME_MASK;
}

/* A <custom-ident> filling [p, end) that may name a line: not span, auto or a CSS-wide
 * keyword. Escapes are not taken: the name they spell is not the one written. */
static int gl_ident(const char *p, const char *end) {
    static const char *const no[] = { "auto", "span", "inherit", "initial", "unset", "revert",
                                      "revert-layer", "default" };
    if (p >= end || (*p >= '0' && *p <= '9')) return 0;
    if (*p == '-' && (p + 1 == end || (p[1] >= '0' && p[1] <= '9'))) return 0;
    for (const char *q = p; q < end; ++q) {
        unsigned char c = (unsigned char)*q;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
              c == '-' || c == '_' || c >= 0x80)) return 0;
    }
    for (size_t k = 0; k < sizeof no / sizeof no[0]; ++k)
        if (gl_kw(p, end, no[k])) return 0;
    return 1;
}

/* One side over [p, end), trimmed by the caller or not. */
static int gl_side_range(const char *p, const char *end, int *out) {
    while (p < end && gl_ws(*p)) ++p;
    while (end > p && gl_ws(end[-1])) --end;
    if (p >= end) return 0;
    if (gl_kw(p, end, "auto")) {
        if (p + 4 != end) return 0;
        *out = FX_GL_AUTO;
        return 1;
    }
    if (gl_kw(p, end, "span")) {
        const char *q = p + 4;
        while (q < end && gl_ws(*q)) ++q;
        long n;
        if (!gl_int(q, end, FX_GL_SPAN_MAX, &n) || n < 1) return 0;
        *out = FX_GL_SPAN_BASE + (int)n;
        return 1;
    }
    if (gl_ident(p, end)) {
        *out = FX_GL_NAME_BASE + (int)gl_hash(GL_FNV_SEED, p, end);
        return 1;
    }
    long n;
    if (!gl_int(p, end, FX_GL_LINE_MAX, &n) || n == 0) return 0;   /* line 0: invalid (8.3) */
    *out = (int)n;
    return 1;
}

int fx_grid_line_side(const char *s, int *out) {
    if (s == NULL || out == NULL) return 0;
    int v;
    if (!gl_side_range(s, s + strlen(s), &v)) return 0;
    *out = v;
    return 1;
}

int fx_grid_line_parse(const char *v, int *start, int *end) {
    if (v == NULL || start == NULL || end == NULL) return 0;
    const char *slash = strchr(v, '/');
    const char *stop = v + strlen(v);
    int s, e = FX_GL_AUTO;
    if (slash == NULL) {
        if (!gl_side_range(v, stop, &s)) return 0;
        if (s >= FX_GL_NAME_BASE) e = s;      /* 8.4: an omitted end repeats the name */
    } else {
        if (strchr(slash + 1, '/') != NULL) return 0;
        if (!gl_side_range(v, slash, &s) || !gl_side_range(slash + 1, stop, &e))
            return 0;
    }
    *start = s;
    *end = e;
    return 1;
}

static int gl_is_span(int v) { return v > FX_GL_SPAN_BASE && v < FX_GL_NAME_BASE; }
static int gl_is_line(int v) { return v != FX_GL_AUTO && v < FX_GL_SPAN_BASE; }

/* One track list level: *line is the line before the next track. 0 = give up. */
static int names_walk(const char *p, const char *end, int depth, int *line, fx_line_names *o) {
    while (p < end) {
        if (gl_ws(*p)) { ++p; continue; }
        if (*p == '[') {
            const char *q = ++p;
            while (q < end && *q != ']') ++q;
            if (q >= end) return 0;
            while (p < q) {
                while (p < q && gl_ws(*p)) ++p;
                const char *b = p;
                while (p < q && !gl_ws(*p)) ++p;
                if (b == p) break;
                if (!gl_ident(b, p) || o->n >= FX_LINE_NAMES_MAX) return 0;
                o->name[o->n] = gl_hash(GL_FNV_SEED, b, p);
                o->line[o->n++] = *line;
            }
            p = q + 1;
            continue;
        }
        const char *b = p;
        int par = 0;
        for (; p < end; ++p) {
            if (*p == '(') ++par;
            else if (*p == ')') { if (--par < 0) return 0; }
            else if (par == 0 && (gl_ws(*p) || *p == '[')) break;
        }
        if (par != 0) return 0;
        static const char rep[] = "repeat(";
        size_t k = 0;
        while (k < sizeof rep - 1 && b + k < p && gl_lower(b[k]) == rep[k]) ++k;
        if (k == sizeof rep - 1) {
            const char *in = b + k, *comma = in, *stop = p - 1;
            while (comma < stop && *comma != ',') ++comma;
            const char *ce = comma;
            while (in < ce && gl_ws(*in)) ++in;
            while (ce > in && gl_ws(ce[-1])) --ce;
            long reps;
            if (depth > 0 || comma >= stop || !gl_int(in, ce, FX_GL_LINE_MAX, &reps) || reps < 1) return 0;
            for (long r = 0; r < reps; ++r) {
                int at = *line;
                if (!names_walk(comma + 1, stop, depth + 1, line, o) || *line == at) return 0;
            }
        } else if (++*line > FX_GL_LINE_MAX) {
            return 0;
        }
    }
    return 1;
}

void fx_line_names_parse(const char *tracks, fx_line_names *out) {
    if (out == NULL) return;
    out->n = 0;
    if (tracks == NULL || strchr(tracks, '[') == NULL) return;
    int line = 1;
    if (!names_walk(tracks, tracks + strlen(tracks), 0, &line, out)) out->n = 0;
}

static int names_find(const fx_line_names *l, unsigned h) {
    for (int i = 0; l != NULL && i < l->n && i < FX_LINE_NAMES_MAX; ++i)
        if (l->name[i] == h) return l->line[i];
    return 0;
}

static unsigned gl_suffix(unsigned h, int is_end) {
    const char *s = is_end ? "-end" : "-start";
    return gl_hash(h, s, s + strlen(s));
}

void fx_grid_area_side(const fx_line_names *names, unsigned area, int *start, int *end) {
    unsigned h = area & FX_GL_NAME_MASK;
    if (names == NULL || start == NULL || end == NULL) return;
    if (names_find(names, h) == 0 && names_find(names, gl_suffix(h, 0)) == 0 &&
        names_find(names, gl_suffix(h, 1)) == 0) return;
    *start = *end = FX_GL_NAME_BASE + (int)h;
}

/* The line an area gives the name h: its own edge (h names the area), or the edge the
 * implied `<area>-start` / `<area>-end` stands for. */
static int area_line(const fx_area_map *m, int col, unsigned h, int is_end, int implied) {
    int cells = (m != NULL && m->rows > 0 && m->cols > 0) ? m->rows * m->cols : 0;
    for (int i = 0; i < cells; ++i) {
        unsigned full = m->cell[i], a = full & FX_GL_NAME_MASK;
        if (full == 0u || (i > 0 && m->cell[i - 1] == full)) continue;
        int edge = is_end;
        if (implied) {
            if (gl_suffix(a, 0) == h) edge = 0;
            else if (gl_suffix(a, 1) == h) edge = 1;
            else continue;
        } else if (a != h) {
            continue;
        }
        int r, c, rs, cs;
        if (fx_grid_area_rect(m, full, &r, &c, &rs, &cs) != FX_OK) continue;
        return col ? c + 1 + (edge ? cs : 0) : r + 1 + (edge ? rs : 0);
    }
    return 0;
}

static int name_line(const fx_line_names *l, const fx_area_map *m, int col, int ntracks,
                     int side, int is_end) {
    if (side < FX_GL_NAME_BASE) return side;
    unsigned h = (unsigned)(side - FX_GL_NAME_BASE);
    int at = names_find(l, gl_suffix(h, is_end));
    if (at == 0) at = area_line(m, col, h, is_end, 0);
    if (at == 0) at = names_find(l, h);
    if (at == 0) at = area_line(m, col, h, is_end, 1);
    if (at != 0) return at;
    /* 8.3: every implicit line is taken to carry the name; the first one follows the
     * explicit grid. Under an unknown count there is no telling which that is. */
    return (ntracks >= 0 && ntracks + 2 <= FX_GL_LINE_MAX) ? ntracks + 2 : FX_GL_AUTO;
}

void fx_grid_names_resolve(const fx_line_names *names, const fx_area_map *areas, int col,
                           int ntracks, int *start, int *end) {
    if (start == NULL || end == NULL) return;
    *start = name_line(names, areas, col, ntracks, *start, 0);
    *end = name_line(names, areas, col, ntracks, *end, 1);
}

void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span) {
    *pos0 = -1;
    *span = 1;
    /* Negative lines count from the explicit grid's end (8.3.1): -1 is the line
     * after the last track. Unknown track count: the line is unresolvable, so the
     * side degrades to auto rather than inventing a cell. */
    if (gl_is_line(start) && start < 0)
        start = (ntracks > 0 && ntracks + 2 + start >= 1) ? ntracks + 2 + start : FX_GL_AUTO;
    if (gl_is_line(end) && end < 0) {
        /* `1 / -1` under repeat(auto-fill) (count only known at layout) still
         * means "to the last line": the placer clamps an oversized span to it. */
        if (ntracks <= 0 && end == -1 && gl_is_line(start) && start > 0) {
            *pos0 = start - 1;
            *span = FX_GL_SPAN_MAX;
            return;
        }
        end = (ntracks > 0 && ntracks + 2 + end >= 1) ? ntracks + 2 + end : FX_GL_AUTO;
    }

    if (gl_is_line(start) && gl_is_line(end)) {
        if (end == start) end = start + 1;
        if (end < start) { int t = start; start = end; end = t; }
        *pos0 = start - 1;
        *span = end - start;
    } else if (gl_is_line(start)) {
        *pos0 = start - 1;
        if (gl_is_span(end)) *span = end - FX_GL_SPAN_BASE;
    } else if (gl_is_line(end)) {
        int n = gl_is_span(start) ? start - FX_GL_SPAN_BASE : 1;
        int s = end - n;
        if (s < 1) s = 1;              /* no implicit tracks before line 1 */
        *pos0 = s - 1;
        *span = end - s;
        if (*span < 1) { *span = 1; }
    } else if (gl_is_span(start)) {
        *span = start - FX_GL_SPAN_BASE;   /* two spans: the end one is ignored */
    } else if (gl_is_span(end)) {
        *span = end - FX_GL_SPAN_BASE;
    }
    if (*span > FX_GL_SPAN_MAX) *span = FX_GL_SPAN_MAX;
}

fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
                            double *before, double *grow_px, double *after) {
    if (n == 0) return FX_OK;
    if (grow == NULL || mauto == NULL || before == NULL || grow_px == NULL || after == NULL)
        return FX_ERR_NULL_ARG;
    double gsum = 0.0;
    int na = 0;
    for (size_t i = 0; i < n; ++i) {
        before[i] = grow_px[i] = after[i] = 0.0;
        if (grow[i] > 0) gsum += (double)grow[i];
        na += ((mauto[i] & FX_MAUTO_TOP) != 0) + ((mauto[i] & FX_MAUTO_BOTTOM) != 0);
    }
    if (!(free_px > 0.0)) return FX_OK;
    if (gsum > 0.0) {
        for (size_t i = 0; i < n; ++i)
            if (grow[i] > 0) grow_px[i] = free_px * (double)grow[i] / gsum;
        return FX_OK;
    }
    if (na == 0) return FX_OK;
    double per = free_px / (double)na;
    for (size_t i = 0; i < n; ++i) {
        if (mauto[i] & FX_MAUTO_TOP) before[i] = per;
        if (mauto[i] & FX_MAUTO_BOTTOM) after[i] = per;
    }
    return FX_OK;
}

/* Flexbox 4.1 static position (see the header). css_align_kw and css_flex_direction values are
 * taken by number so this pure module stays free of the cascade's headers: center 5, end 4,
 * column 3, column-reverse 4. */
void fx_abspos_static(int justify, int align, int direction, double cw, double ch,
                      double w, double h, double *dx, double *dy) {
    int column = (direction == 3 || direction == 4);
    double main_free = column ? ch - h : cw - w;
    double cross_free = column ? cw - w : ch - h;
    double m = 0.0, c = 0.0;
    if (justify == FX_JUSTIFY_END) m = main_free;
    else if (justify == FX_JUSTIFY_CENTER || justify == FX_JUSTIFY_SPACE_AROUND
             || justify == FX_JUSTIFY_SPACE_EVENLY) m = main_free / 2.0;
    if (align == 5) c = cross_free / 2.0;
    else if (align == 4) c = cross_free;
    if (dx != NULL) *dx = column ? c : m;
    if (dy != NULL) *dy = column ? m : c;
}
