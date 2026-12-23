/* table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md. */
#include "table_layout.h"

#include <math.h>

/* A width from the caller: non-finite or negative reads as 0, and anything past TL_WIDTH_MAX
 * is capped so sums over 64 columns stay finite (a hostile calc() can yield 1e308). */
static double tl_width(double v) {
    if (!isfinite(v) || v <= 0.0) return 0.0;
    return (v > TL_WIDTH_MAX) ? TL_WIDTH_MAX : v;
}

/* Weights that sum to less than this px carry no proportion: a denormal one loses it to rounding,
 * and the columns then added up to more than the table. */
#define TL_WEIGHT_MIN 1e-9

/* Adds `extra` to w[c0..c1), in proportion to weight[] (equally when the weights sum to nothing). */
static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra) {
    double base = 0.0;
    for (size_t c = c0; c < c1; ++c) base += weight[c];
    double each = extra / (double)(c1 - c0);
    for (size_t c = c0; c < c1; ++c)
        w[c] += (base > TL_WEIGHT_MIN) ? extra * weight[c] / base : each;
}

/* Min-content and max-content width of every column (CSS 2.1 17.5.2.2 steps 1-3). */
static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                       double *minw, double *maxw, int *sized, int *pct) {
    for (size_t c = 0; c < ncols; ++c) { minw[c] = 0.0; maxw[c] = 0.0; sized[c] = 0; pct[c] = 0; }

    /* Cells of one column. */
    for (size_t i = 0; i < n; ++i) {
        const tl_cell *k = &cells[i];
        if (k->col < 0 || (size_t)k->col >= ncols || k->span > 1) continue;
        size_t c = (size_t)k->col;
        double mn = tl_width(k->min_w), mx = tl_width(k->max_w);
        if (mx < mn) mx = mn;
        if (isfinite(k->decl_w) && k->decl_w >= 0.0) {
            double dw = tl_width(k->decl_w);
            mx = (dw > mn) ? dw : mn;
            sized[c] = 1;
        }
        if (mn > minw[c]) minw[c] = mn;
        if (mx > maxw[c]) maxw[c] = mx;
        int share = (k->pct > TL_PER_MILLE) ? TL_PER_MILLE : k->pct;
        if (share > pct[c]) pct[c] = share;
    }

    /* Spanning cells, narrowest span first: what the covered columns lack is spread over
     * them. The weights are the max widths BEFORE this cell, so the proportions a row of
     * plain cells established are kept. */
    for (size_t span = 2; span <= ncols; ++span) {
        for (size_t i = 0; i < n; ++i) {
            const tl_cell *k = &cells[i];
            if (k->col < 0 || (size_t)k->col >= ncols || k->span < 2) continue;
            size_t c0 = (size_t)k->col;
            size_t sp = (size_t)k->span;
            if (sp > ncols - c0) sp = ncols - c0;
            if (sp != span) continue;
            size_t c1 = c0 + sp;
            double mn = tl_width(k->min_w), mx = tl_width(k->max_w);
            if (mx < mn) mx = mn;
            if (isfinite(k->decl_w) && k->decl_w >= 0.0) {
                double dw = tl_width(k->decl_w);
                mx = (dw > mn) ? dw : mn;
            }
            double inner = gap * (double)(sp - 1);
            double have_min = inner, have_max = inner;
            double weight[TL_MAX_COLS];
            for (size_t c = c0; c < c1; ++c) {
                have_min += minw[c]; have_max += maxw[c];
                weight[c] = maxw[c];
            }
            /* A percentage column has said what part of the table it takes: it absorbs the span's
             * surplus in that proportion, and the plain ones beside it keep their content. */
            int shares = 0;
            for (size_t c = c0; c < c1; ++c) shares += pct[c];
            if (shares > 0) for (size_t c = c0; c < c1; ++c) weight[c] = (double)pct[c];
            if (mn > have_min) tl_spread(minw, weight, c0, c1, mn - have_min);
            if (mx > have_max) tl_spread(maxw, weight, c0, c1, mx - have_max);
            for (size_t c = c0; c < c1; ++c)
                if (maxw[c] < minw[c]) maxw[c] = minw[c];
        }
    }
}

void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  double *min_total, double *max_total) {
    if (min_total != NULL) *min_total = 0.0;
    if (max_total != NULL) *max_total = 0.0;
    if (ncols == 0 || ncols > TL_MAX_COLS) return;
    if (cells == NULL) n = 0;
    gap = tl_width(gap);
    double minw[TL_MAX_COLS], maxw[TL_MAX_COLS];
    int sized[TL_MAX_COLS], pct[TL_MAX_COLS];
    tl_measure(cells, n, ncols, gap, minw, maxw, sized, pct);
    double mn = gap * (double)(ncols - 1), mx = mn;
    for (size_t c = 0; c < ncols; ++c) { mn += minw[c]; mx += maxw[c]; }
    if (min_total != NULL) *min_total = mn;
    if (max_total != NULL) *max_total = mx;
}

/* Shares `used` px among the columns with take[c] != 0 (CSS 2.1 17.5.2.2, css-tables-3 3.9):
 * above the sum of their max widths the surplus goes to the auto columns in proportion to
 * their max (to all, when none is auto; equally on a zero base); between min and max each gets
 * its min plus a share of the slack; below the sum of minima they shrink in proportion. */
static void tl_distribute(const double *minw, const double *maxw, const int *sized,
                          const int *take, size_t ncols, double used, double *out) {
    double sum_min = 0.0, sum_max = 0.0;
    int any_auto = 0;
    size_t takers = 0;
    for (size_t c = 0; c < ncols; ++c) {
        if (!take[c]) continue;
        sum_min += minw[c]; sum_max += maxw[c];
        if (!sized[c]) any_auto = 1;
    }
    if (used >= sum_max) {
        double surplus = used - sum_max, base = 0.0;
        for (size_t c = 0; c < ncols; ++c) {
            if (!take[c]) continue;
            out[c] = maxw[c];
            if (any_auto && sized[c]) continue;
            base += maxw[c];
            ++takers;
        }
        if (surplus <= 0.0 || takers == 0) return;
        for (size_t c = 0; c < ncols; ++c) {
            if (!take[c] || (any_auto && sized[c])) continue;
            out[c] += (base > 0.0) ? surplus * maxw[c] / base : surplus / (double)takers;
        }
    } else if (used >= sum_min) {
        double slack = used - sum_min, range = sum_max - sum_min;
        for (size_t c = 0; c < ncols; ++c)
            if (take[c])
                out[c] = minw[c] + ((range > 0.0) ? slack * (maxw[c] - minw[c]) / range : 0.0);
    } else {
        double k = (sum_min > 0.0 && used > 0.0) ? used / sum_min : 0.0;
        for (size_t c = 0; c < ncols; ++c)
            if (take[c]) out[c] = minw[c] * k;
    }
}

double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  double avail, double table_w, double *out) {
    if (out == NULL || ncols == 0 || ncols > TL_MAX_COLS) return 0.0;
    if (cells == NULL) n = 0;
    gap = tl_width(gap);
    avail = tl_width(avail);
    if (avail < 1.0) avail = 1.0;
    if (isfinite(table_w) && table_w > TL_WIDTH_MAX) table_w = TL_WIDTH_MAX;

    double minw[TL_MAX_COLS], maxw[TL_MAX_COLS];
    int sized[TL_MAX_COLS], pct[TL_MAX_COLS], take[TL_MAX_COLS];
    tl_measure(cells, n, ncols, gap, minw, maxw, sized, pct);

    double gaps = gap * (double)(ncols - 1);
    double sum_min = 0.0, sum_max = 0.0;
    for (size_t c = 0; c < ncols; ++c) { sum_min += minw[c]; sum_max += maxw[c]; }

    /* The width the columns share (gaps excluded). */
    double room = avail - gaps;
    if (room < 1.0) room = 1.0;
    int fixed_w = isfinite(table_w) && table_w >= 0.0;
    double used;
    if (fixed_w) {
        used = table_w - gaps;
        if (used < sum_min) used = sum_min;
    } else {
        used = (sum_max < room) ? sum_max : room;
        if (used < sum_min) used = sum_min;   /* min-content is a floor: the table overflows */
    }

    /* Percentage columns take their share of a SIZED table first (an auto table has no width
     * to take a share of). Shares are capped at the whole table in column order and floored
     * at the column's min-content. */
    double pct_total = 0.0, pct_slack = 0.0, rest_min = 0.0;
    int npct = 0, nrest = 0, cum = 0;
    for (size_t c = 0; c < ncols; ++c) {
        take[c] = 1;
        if (!fixed_w || pct[c] <= 0) { ++nrest; rest_min += minw[c]; continue; }
        int share = (pct[c] < TL_PER_MILLE - cum) ? pct[c] : TL_PER_MILLE - cum;
        cum += share;
        pct[c] = share;
        double want = used * (double)share / (double)TL_PER_MILLE;
        out[c] = (want > minw[c]) ? want : minw[c];
        pct_total += out[c];
        pct_slack += out[c] - minw[c];
        take[c] = 0;
        ++npct;
    }
    if (npct > 0) {
        double rest = used - pct_total;
        /* What the others need at least (or an overdraw with no others) comes back out of
         * the percentage columns that have room above their minimum. */
        double need = (nrest > 0) ? rest_min - rest : -rest;
        if (need > 0.0 && pct_slack > 0.0) {
            double back = (need < pct_slack) ? need : pct_slack;
            for (size_t c = 0; c < ncols; ++c)
                if (!take[c]) out[c] -= back * (out[c] - minw[c]) / pct_slack;
            rest += back;
        }
        if (nrest == 0 && rest > 0.0) {
            for (size_t c = 0; c < ncols; ++c)
                out[c] += (cum > 0) ? rest * (double)pct[c] / (double)cum : rest / (double)npct;
        }
        if (nrest > 0) tl_distribute(minw, maxw, sized, take, ncols, rest, out);
    } else {
        tl_distribute(minw, maxw, sized, take, ncols, used, out);
    }

    double total = gaps;
    for (size_t c = 0; c < ncols; ++c) {
        if (!isfinite(out[c]) || out[c] < 0.0) out[c] = 0.0;
        total += out[c];
    }
    return total;
}

double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
                        double table_w, double *out) {
    if (out == NULL || ncols == 0 || ncols > TL_MAX_COLS) return 0.0;
    if (!isfinite(table_w) || table_w < 0.0) return 0.0;
    double gaps = tl_width(gap) * (double)(ncols - 1);
    double room = tl_width(table_w) - gaps;
    if (room < 0.0) room = 0.0;
    int sized[TL_MAX_COLS];
    for (size_t c = 0; c < ncols; ++c) { out[c] = 0.0; sized[c] = 0; }
    if (cells == NULL) n = 0;
    for (size_t i = 0; i < n; ++i) {
        const tl_cell *k = &cells[i];
        if (k->col < 0 || (size_t)k->col >= ncols) continue;
        double want;
        if (isfinite(k->decl_w) && k->decl_w >= 0.0) want = tl_width(k->decl_w);
        else if (k->pct > 0)
            want = room * (double)((k->pct > TL_PER_MILLE) ? TL_PER_MILLE : k->pct) / (double)TL_PER_MILLE;
        else continue;
        size_t c0 = (size_t)k->col, sp = (k->span > 1) ? (size_t)k->span : 1;
        if (sp > ncols - c0) sp = ncols - c0;
        want -= tl_width(gap) * (double)(sp - 1);
        if (want < 0.0) want = 0.0;
        for (size_t c = c0; c < c0 + sp; ++c)
            if (!sized[c]) { out[c] = want / (double)sp; sized[c] = 1; }
    }
    double used = 0.0;
    size_t open = 0;
    for (size_t c = 0; c < ncols; ++c) { used += out[c]; open += !sized[c]; }
    double left = room - used;
    if (left > 0.0 && open > 0) {
        for (size_t c = 0; c < ncols; ++c) if (!sized[c]) out[c] = left / (double)open;
    } else if (left > 0.0) {
        double weight[TL_MAX_COLS];
        for (size_t c = 0; c < ncols; ++c) weight[c] = out[c];
        tl_spread(out, weight, 0, ncols, left);
    }
    return gaps + ((used > room) ? used : room);
}

/* Whether cell i is the first of the n whose top is its row's (tops closer than half a pixel are one row). */
static int tl_row_head(const double *y, size_t i) {
    for (size_t k = 0; k < i; ++k)
        if (fabs(y[k] - y[i]) <= 0.5) return 0;
    return 1;
}

typedef struct {
    const double *y, *h;
    const unsigned char *fixed;
    size_t n;
    double gap, used_h;
    int all;      /* every row takes a share: none is free of a declared height */
    int evenly;   /* the rows that take one are empty */
} tl_fill;

/* The height of the row whose head is cell i, and whether a cell of it declares one. */
static double tl_row_height(const tl_fill *f, size_t i, int *fixed) {
    double end = f->used_h + f->gap;
    for (size_t k = 0; k < f->n; ++k)
        if (f->y[k] > f->y[i] + 0.5 && f->y[k] < end) end = f->y[k];
    double tall = end - f->gap - f->y[i];
    *fixed = 0;
    for (size_t k = 0; f->fixed != NULL && k < f->n && !*fixed; ++k)
        *fixed = f->fixed[k] && fabs(f->y[k] - f->y[i]) <= 0.5 && f->y[k] + f->h[k] <= end + 0.5;
    return (tall > 0.0) ? tall : 0.0;
}

/* The weight of the rows above p that take a share, the one p falls in counted up to p. `own` is the
 * top of a row counted whole whatever p says (-1: none): an empty cell still covers its row. */
static double tl_weight_above(const tl_fill *f, double p, double own) {
    double sum = 0.0;
    for (size_t i = 0; i < f->n; ++i) {
        int whole = fabs(f->y[i] - own) <= 0.5;
        if ((!(f->y[i] < p - 0.5) && !whole) || !tl_row_head(f->y, i)) continue;
        int fixed;
        double tall = tl_row_height(f, i, &fixed);
        if (fixed && !f->all) continue;
        double part = (whole || tall <= 0.0) ? 1.0 : fmin((p - f->y[i]) / tall, 1.0);
        sum += part * (f->evenly ? 1.0 : tall);
    }
    return sum;
}

double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, double gap,
                    double used_h, double fill_h, double *out_y, double *out_h) {
    if (y == NULL || h == NULL || out_y == NULL || out_h == NULL || n == 0 || !isfinite(used_h) ||
        !isfinite(fill_h) || used_h < 0.0 || fill_h <= used_h || fill_h > TL_WIDTH_MAX)
        return used_h;
    for (size_t i = 0; i < n; ++i)
        if (!isfinite(y[i]) || !isfinite(h[i]) || y[i] < 0.0 || h[i] < 0.0 || y[i] + h[i] > TL_WIDTH_MAX)
            return used_h;
    if (!isfinite(gap) || gap < 0.0) gap = 0.0;
    tl_fill f = { y, h, fixed, n, gap, used_h, 1, 0 };
    for (size_t i = 0; i < n && f.all; ++i) {
        int fx;
        if (!tl_row_head(y, i)) continue;
        (void)tl_row_height(&f, i, &fx);
        if (!fx) f.all = 0;
    }
    const double past = 4.0 * TL_WIDTH_MAX;                /* below every row */
    double total = tl_weight_above(&f, past, -1.0);
    if (total <= 0.0) { f.evenly = 1; total = tl_weight_above(&f, past, -1.0); }
    double extra = fill_h - used_h;
    for (size_t i = 0; i < n; ++i) {
        double top = y[i] + extra * tl_weight_above(&f, y[i], -1.0) / total;
        double end = y[i] + h[i];
        double bottom = end + extra * tl_weight_above(&f, end, (h[i] <= 0.5) ? y[i] : -1.0) / total;
        out_y[i] = top;
        out_h[i] = (bottom > top) ? bottom - top : 0.0;
    }
    return fill_h;
}
