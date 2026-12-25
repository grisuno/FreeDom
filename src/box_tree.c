/*
 * box_tree — implementation: pure recursive block/flex/grid layout, plus the
 * Stage 2 out-of-flow positioning pass.
 *
 * One recursive pass resolves the tree. Block containers stack children vertically
 * with adjacent-margin collapsing; flex and grid containers delegate the main-axis
 * distribution to flex_layout and then recurse into each child with its resolved
 * width. Leaves take their content height. No I/O, no global state, no dynamic
 * allocation: per-container scratch lives in fixed-size stack arrays bounded by
 * BT_MAX_CHILDREN, and the recursion budget BT_MAX_DEPTH keeps a hostile tree from
 * overflowing the stack.
 *
 * Stage 2 (bt_resolve_positioning) walks the pv_box_def box tree, assigns
 * depth-first doc_order, and resolves every box with position != STATIC into a
 * final content-box rect against its containing block. Output is ordered by
 * the compositor's pure paint-order logic (cx_box_layer + cx_sort, see
 * include/compositor.h) for the GUI's stacking pass -- for this box def's
 * positioned-only subset that is equivalent to (z_index ASC, doc_order ASC).
 */

#include "box_tree.h"
#include "compositor.h" /* cx_item/cx_sort: paint-order for Stage 2 (M1.1 increment 2) */
#include "css.h"        /* CSS_VIS_HIDDEN/COLLAPSE for bt_box_hidden (Stage 2b) */
#include "box_style.h"  /* bx_lp_px: the one place a percentage becomes pixels */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Inset sentinels. PV_LEN_UNSET comes from page_view.h (= INT_MIN). CSS_LEN_AUTO
 * is INT_MIN + 1 in css.h; we define it locally to keep box_tree.c free of the
 * css.h dependency (the layout cares about the values, not their name). */
#define BT_LEN_AUTO (PV_LEN_UNSET + 1)

static bt_status layout_node(bt_node *node, double avail_w, unsigned depth);

/* Block container: stack non-none children vertically, collapsing each child's top
 * margin with the previous child's bottom margin. */
static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,
                              double pl, double pt, double pb, double cw, unsigned depth) {
    double cursor = pt;
    double prev_bottom = 0.0;
    for (size_t i = 0; i < nk; ++i) {
        bt_node *c = kids[i];
        double cavail = cw - c->margin.left - c->margin.right;
        if (cavail < 0.0) cavail = 0.0;
        bt_status r = layout_node(c, cavail, depth + 1);
        if (r != BT_OK) return r;
        double top_gap = (prev_bottom > c->margin.top) ? prev_bottom : c->margin.top;
        c->y = cursor + top_gap;
        c->x = pl + c->margin.left;
        cursor = c->y + c->h;
        prev_bottom = c->margin.bottom;
    }
    node->h = cursor + prev_bottom + pb;
    return BT_OK;
}


#define BT_WRAP_EPS 1e-6

/* Flex: distributes the main axis with flex_layout, one line at a time.
 *
 * Without wrap (node->wrap == 0, the default), every child is one line -- this is
 * exactly the pre-wrap behaviour (a single fx_flex_line call, height = padding +
 * tallest child), byte-identical output for every caller that predates flex-wrap.
 *
 * With wrap, children are greedily packed into lines by their flex basis (CSS's
 * "flex base size": the layout only sees basis, not the grown/shrunk result, so
 * wrap points are stable regardless of how a line's slack later gets distributed) --
 * a child that would overflow the line starts a new one. Lines stack vertically
 * with the cross-axis gap (row_gap if set, else gap, matching a plain CSS
 * `gap: R C` shorthand). Within a line, a child is positioned per its resolved
 * align (start/center/end; stretch fills the line), never affecting the line
 * height itself. A single-line container with a definite inner_h has a line of
 * exactly that height (Flexbox 9.4 step 15).
 *
 * wrap_reverse (node->wrap_reverse): when node->wrap is active and node->wrap_reverse
 * is nonzero, the cross-axis line order is reversed: the first line packs at the
 * bottom, the last line at the top. Total height is the same as normal wrap. */
/* Main-axis auto margins of one resolved flex line (Flexbox 8.1): the kids' mauto
 * bits feed the pure fx_auto_margins, which re-places res[] in the free space. */
static fx_status apply_auto_margins(bt_node *const *kids, size_t ln, double cw, double gap,
                                    fx_result *res) {
    unsigned char al[BT_MAX_CHILDREN], ar[BT_MAX_CHILDREN];
    int any = 0;
    for (size_t k = 0; k < ln && k < BT_MAX_CHILDREN; ++k) {
        al[k] = (kids[k]->mauto & BT_MAUTO_LEFT) != 0;
        ar[k] = (kids[k]->mauto & BT_MAUTO_RIGHT) != 0;
        any |= al[k] | ar[k];
    }
    if (!any) return FX_OK;
    return fx_auto_margins(res, ln, al, ar, cw, gap);
}

/* What a wrapping line is packed with (Flexbox 9.3.5). */
static double hypothetical_main(const bt_node *n) {
    return fx_hypothetical(n->basis, n->min_main, n->max_main);
}

/* align-content: what the lines of a wrapping row do with the free cross space (Box Alignment 5.3). */
static void pack_lines(int align_content, double free_h, size_t n, double *line_h,
                       double *lead, double *between) {
    switch (align_content) {
        case CSS_AK_UNSET: case CSS_AK_AUTO: case CSS_AK_STRETCH:
            for (size_t L = 0; L < n; ++L) line_h[L] += free_h / (double)n;
            break;
        case CSS_AK_CENTER: *lead = free_h / 2.0; break;
        case CSS_AK_END:    *lead = free_h; break;
        case CSS_AK_SPACE_BETWEEN: if (n > 1) *between = free_h / (double)(n - 1); break;
        case CSS_AK_SPACE_AROUND:  *between = free_h / (double)n; *lead = *between / 2.0; break;
        case CSS_AK_SPACE_EVENLY:  *between = *lead = free_h / (double)(n + 1); break;
        default: break;
    }
}

static bt_status layout_flex_ltr(bt_node *node, bt_node *const *kids, size_t nk,
                                 double pl, double pt, double pb, double cw, unsigned depth) {
    if (node->gap < 0.0 || (node->has_row_gap && node->row_gap < 0.0)) return BT_ERR_RANGE;
    if (nk == 0) { node->h = pt + pb; return BT_OK; }
    double rgap = node->has_row_gap ? node->row_gap : node->gap;

    size_t line_start[BT_MAX_CHILDREN + 1];
    size_t nlines;
    line_start[0] = 0;   /* line 0 always starts at item 0 (both paths read it) */
    if (node->wrap) {
        nlines = 0;
        size_t i = 0;
        while (i < nk) {
            double used = hypothetical_main(kids[i]);
            size_t j = i + 1;
            while (j < nk) {
                double w = hypothetical_main(kids[j]);
                if (used + node->gap + w > cw + BT_WRAP_EPS) break;
                used += node->gap + w;
                ++j;
            }
            line_start[++nlines] = j;
            i = j;
        }
    } else {
        nlines = 1;
        line_start[1] = nk;
    }

    double line_h[BT_MAX_CHILDREN], total = (nlines > 0) ? (double)(nlines - 1) * rgap : 0.0;
    for (size_t L = 0; L < nlines; ++L) {
        size_t a = line_start[L], ln = line_start[L + 1] - a;
        fx_item items[BT_MAX_CHILDREN];
        fx_result res[BT_MAX_CHILDREN];
        for (size_t k = 0; k < ln; ++k) {
            items[k].basis = kids[a + k]->basis;
            items[k].grow = kids[a + k]->grow;
            items[k].shrink = kids[a + k]->shrink;
            items[k].min = kids[a + k]->min_main;
            items[k].max = kids[a + k]->max_main;
        }
        if (fx_flex_line(items, ln, cw, node->gap, node->justify, res) != FX_OK)
            return BT_ERR_RANGE;
        if (apply_auto_margins(kids + a, ln, cw, node->gap, res) != FX_OK)
            return BT_ERR_RANGE;
        line_h[L] = 0.0;
        for (size_t k = 0; k < ln; ++k) {
            bt_status r = layout_node(kids[a + k], res[k].size, depth + 1);
            if (r != BT_OK) return r;
            kids[a + k]->x = pl + res[k].pos;
            if (kids[a + k]->h > line_h[L]) line_h[L] = kids[a + k]->h;
        }
        total += line_h[L];
    }
    double lead = 0.0, between = 0.0, free_h = node->inner_h - total;
    if (free_h > 0.0 && !node->wrap) {
        line_h[0] = node->inner_h;   /* the one line IS the definite cross size (9.4 step 15) */
        total = node->inner_h;
    } else if (free_h > 0.0) {
        pack_lines(node->align_content, free_h, nlines, line_h, &lead, &between);
        total = node->inner_h;
    }
    double at = lead;                /* from the cross start, which wrap-reverse puts at the bottom */
    for (size_t L = 0; L < nlines; ++L) {
        double ytop = node->wrap && node->wrap_reverse ? pt + total - at - line_h[L] : pt + at;
        for (size_t k = line_start[L]; k < line_start[L + 1]; ++k) {
            bt_node *c = kids[k];
            double extra = line_h[L] - c->h, dy = 0.0;
            /* stretch fills the line (9.4 step 11); the caller downgrades it
             * to start for an item with a definite height. */
            const int at_top = (c->mauto & BT_MAUTO_TOP) != 0, at_bot = (c->mauto & BT_MAUTO_BOTTOM) != 0;
            if ((at_top || at_bot) && extra > 0.0) {      /* 8.1: they take the free space, no alignment left */
                c->y = ytop + (at_top ? extra / (at_bot ? 2.0 : 1.0) : 0.0);
                continue;
            }
            if (c->align == BT_ALIGN_STRETCH && extra > 0.0) { c->h = line_h[L]; extra = 0.0; }
            if (c->align == BT_ALIGN_CENTER) dy = extra / 2.0;
            else if (c->align == BT_ALIGN_END) dy = extra;
            c->y = ytop + dy;
        }
        at += line_h[L] + rgap + between;
    }
    node->h = pt + total + pb;
    return BT_OK;
}

static void swap_auto_margins(bt_node *const *kids, size_t nk) {
    for (size_t k = 0; k < nk; ++k) {
        int m = kids[k]->mauto, l = m & BT_MAUTO_LEFT, r = m & BT_MAUTO_RIGHT;
        kids[k]->mauto = (m & ~(BT_MAUTO_LEFT | BT_MAUTO_RIGHT)) | (l ? BT_MAUTO_RIGHT : 0) | (r ? BT_MAUTO_LEFT : 0);
    }
}

/* row-reverse is the same line seen in a mirror: main start is the right edge. */
static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                             double pl, double pt, double pb, double cw, unsigned depth) {
    if (!node->row_reverse) return layout_flex_ltr(node, kids, nk, pl, pt, pb, cw, depth);
    swap_auto_margins(kids, nk);
    bt_status st = layout_flex_ltr(node, kids, nk, pl, pt, pb, cw, depth);
    swap_auto_margins(kids, nk);
    for (size_t k = 0; st == BT_OK && k < nk; ++k)
        kids[k]->x = pl + cw - (kids[k]->x - pl) - kids[k]->w;
    return st;
}

/* Grid: sized columns via flex_layout (fixed px reserved first, the rest split by
 * fr weight; a NULL grid_track keeps the historical equal columns), placement
 * row-major honouring per-item column spans (fx_grid_place_span: a span occupies
 * N consecutive columns plus the gaps between them; one that does not fit in the
 * row's remaining columns jumps to the next row), per-row max height. The column
 * gap is always `gap`; the ROW gap is `row_gap` when has_row_gap is set (author
 * `row-gap`, distinct from `column-gap`), else it falls back to `gap` too (a plain
 * `gap: N` applies to both axes) -- has_row_gap defaults to 0 under zero-init, so
 * every caller that predates row-gap keeps its exact geometry. */
/* Row track sizing (CSS Grid 1 11.4-11.8, the parts this engine models): a px
 * row is that size; with a definite inner height the fr rows share what the other
 * rows and the gaps leave (never below their content), and with no fr row the
 * auto rows stretch equally into it (align-content: normal). rowh holds each
 * row's content height on entry. No tracks: untouched. */
static int row_track(const bt_node *node, size_t r) {
    return (node->grid_row_track != NULL && r < node->grid_nrow_track) ? node->grid_row_track[r] : 0;
}

/* Flex factor x100 of a row, 0 when it takes no share (`0fr` travels as -1). */
static double row_flex(const bt_node *node, size_t r) {
    int t = row_track(node, r);
    return t < -1 ? (double)-t : 0.0;
}

/* align-content packs the rows where it says instead of letting the auto ones stretch. */
static int rows_packed(const bt_node *node) {
    return node->align_content != CSS_AK_UNSET && node->align_content != CSS_AK_AUTO
        && node->align_content != CSS_AK_STRETCH;
}

static void grid_size_rows(const bt_node *node, double *rowh, size_t nrows, double rgap) {
    double fixed = 0.0, frsum = 0.0;
    size_t nauto = 0;
    for (size_t r = 0; r < nrows; ++r) {
        int t = row_track(node, r);
        if (t > 0) { rowh[r] = (double)t; fixed += rowh[r]; }
        else if (t < 0) frsum += row_flex(node, r);
        else { fixed += rowh[r]; ++nauto; }
    }
    double inner = node->inner_h;
    if (!(inner > 0.0)) return;
    double free_px = inner - fixed - rgap * (double)(nrows > 0 ? nrows - 1 : 0);
    if (frsum > 0.0) {
        /* A fr row whose content needs more than its share keeps its content and
         * leaves the flexible pool (11.7.1, find the size of an fr). */
        double pool = free_px, fs = frsum;
        for (int pass = 0; pass < 4; ++pass) {
            int changed = 0;
            double unit = (fs > 0.0 && pool > 0.0) ? pool / fs : 0.0;
            for (size_t r = 0; r < nrows; ++r) {
                int t = row_track(node, r);
                if (t >= 0 || rowh[r] < 0.0) continue;
                if (rowh[r] > unit * row_flex(node, r)) {
                    pool -= rowh[r];
                    fs -= row_flex(node, r);
                    rowh[r] = -rowh[r] - 1.0;   /* mark inflexible (restored below) */
                    changed = 1;
                }
            }
            if (!changed) break;
        }
        double unit = (fs > 0.0 && pool > 0.0) ? pool / fs : 0.0;
        for (size_t r = 0; r < nrows; ++r) {
            int t = row_track(node, r);
            if (t >= 0) continue;
            if (rowh[r] < 0.0) rowh[r] = -rowh[r] - 1.0;
            else rowh[r] = unit * row_flex(node, r);
        }
    } else if (nauto > 0 && free_px > 0.0 && !rows_packed(node)) {
        double each = free_px / (double)nauto;
        for (size_t r = 0; r < nrows; ++r) {
            int t = row_track(node, r);
            if (t == 0) rowh[r] += each;
        }
    }
}

/* Items that span rows, once the rows their neighbours alone ask for are known (CSS Grid 1 11.5
 * steps 3 and 4), the shorter spans first. What the spanned rows do not hold already goes to the
 * content-sized ones in equal parts, or in a table to every row by its height (the last one when
 * all are empty: Gecko's rule); an item crossing a fr row asks nothing of them. */
static void grid_span_rows(const bt_node *node, bt_node *const *kids, size_t nk, const size_t *prow,
                           const int *row_span, double *rowh, size_t nrows, double rgap) {
    for (size_t r = 0; r < nrows; ++r)
        if (row_track(node, r) > 0) rowh[r] = (double)row_track(node, r);
    for (size_t sp = 2, more = 1; more && sp <= nrows; ++sp) {
        double need[BT_MAX_CHILDREN] = { 0.0 };
        more = 0;
        for (size_t i = 0; i < nk; ++i) {
            if (row_span[i] < 2 || (size_t)row_span[i] < sp) continue;
            if ((size_t)row_span[i] > sp) { more = 1; continue; }
            double have = rgap * (double)(sp - 1);
            size_t autos = 0, fr = 0;
            for (size_t r = prow[i]; r < prow[i] + sp && r < nrows; ++r) {
                have += rowh[r];
                autos += row_track(node, r) == 0;
                fr += row_track(node, r) < 0;
            }
            if (node->grid_table) {
                double rows = have - rgap * (double)(sp - 1), more_h = kids[i]->h - have;
                size_t last = prow[i] + sp - 1;
                for (size_t r = prow[i]; more_h > 0.0 && r <= last && r < nrows; ++r) {
                    double add = (rows > 0.0) ? more_h * rowh[r] / rows : (r == last) ? more_h : 0.0;
                    if (add > need[r]) need[r] = add;
                }
                continue;
            }
            double each = (autos > 0 && fr == 0) ? (kids[i]->h - have) / (double)autos : 0.0;
            for (size_t r = prow[i]; each > 0.0 && r < prow[i] + sp && r < nrows; ++r)
                if (row_track(node, r) == 0 && each > need[r]) need[r] = each;
        }
        for (size_t r = 0; r < nrows; ++r) rowh[r] += need[r];
    }
}

/* 11.7.1 with no definite height: 1fr is what the most demanding fr row, or item across fr rows,
 * needs, and every fr row takes its share of it. */
static void grid_fr_rows(const bt_node *node, bt_node *const *kids, size_t nk, const size_t *prow,
                         const int *row_span, double *rowh, size_t nrows, double rgap) {
    double fr = 0.0;
    for (size_t r = 0; r < nrows; ++r) {
        double f = row_flex(node, r) / 100.0;
        if (f > 0.0 && rowh[r] / (f > 1.0 ? f : 1.0) > fr) fr = rowh[r] / (f > 1.0 ? f : 1.0);
    }
    for (size_t i = 0; i < nk; ++i) {
        if (row_span[i] < 2) {      /* one that gives counted for nothing in its row, and for all here */
            double f = prow[i] < nrows ? row_flex(node, prow[i]) / 100.0 : 0.0;
            if (f > 0.0 && kids[i]->h / (f > 1.0 ? f : 1.0) > fr) fr = kids[i]->h / (f > 1.0 ? f : 1.0);
            continue;
        }
        size_t end = prow[i] + (size_t)row_span[i];
        double f = 0.0, left = kids[i]->h - rgap * (double)(row_span[i] - 1);
        for (size_t r = prow[i]; r < end && r < nrows; ++r) {
            int t = row_track(node, r);
            if (t < 0) f += row_flex(node, r) / 100.0;
            else left -= rowh[r];
        }
        if (f > 0.0 && left / (f > 1.0 ? f : 1.0) > fr) fr = left / (f > 1.0 ? f : 1.0);
    }
    for (size_t r = 0; r < nrows; ++r) {
        double h = fr * row_flex(node, r) / 100.0;
        if (h > rowh[r]) rowh[r] = h;
    }
}

static int rows_are_px(const bt_node *node, size_t r0, size_t r1) {
    for (size_t r = r0; r <= r1; ++r) if (row_track(node, r) <= 0) return 0;
    return 1;
}

static double size_px(const bt_size *z, double area) { return z->px + (double)z->pm * area / 1000.0; }

/* The width of a grid item in its area (CSS Grid 1 6.2): the declared one, else its fit width if it does
 * not stretch, else the area; within its min-width and max-width. */
static double grid_item_width(const bt_node *k, double area) {
    double w = area;
    if (k->size.set) w = size_px(&k->size, area);
    else if (k->fit_w > 0.0 && k->fit_w < area) w = k->fit_w;
    if (k->size_max.set && w > size_px(&k->size_max, area)) w = size_px(&k->size_max, area);
    if (k->size_min.set && w < size_px(&k->size_min, area)) w = size_px(&k->size_min, area);
    return w > 0.0 ? w : 0.0;
}

/* Where it sits: auto margins take the free space (10.2), else justify-self places it. */
static double grid_item_shift(const bt_node *k, double slack) {
    int l = k->mauto & BT_MAUTO_LEFT, r = k->mauto & BT_MAUTO_RIGHT;
    if (l || r) return (slack > 0.0 && l) ? (r ? slack / 2.0 : slack) : 0.0;
    return k->justify_self == BT_ALIGN_CENTER ? slack / 2.0 : k->justify_self == BT_ALIGN_END ? slack : 0.0;
}

static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                             double pl, double pt, double pb, double cw, unsigned depth) {
    size_t cols = node->grid_cols;
    if (cols == 0 || cols > BT_MAX_CHILDREN || node->gap < 0.0 ||
        (node->has_row_gap && node->row_gap < 0.0))
        return BT_ERR_RANGE;
    double rgap = node->has_row_gap ? node->row_gap : node->gap;

    double col_x[BT_MAX_CHILDREN];
    double col_w[BT_MAX_CHILDREN];
    if (node->grid_col_x != NULL && node->grid_col_w != NULL) {
        memcpy(col_x, node->grid_col_x, cols * sizeof *col_x);
        memcpy(col_w, node->grid_col_w, cols * sizeof *col_w);
    } else if (fx_grid_columns_minmax(cw, cols, node->gap, node->grid_track, node->grid_track_min,
                               node->grid_ntrack, col_x, col_w) != FX_OK)
        return BT_ERR_RANGE;

    /* Place every child (row, start column) honouring its span. Each row index
     * holds at least one item, so nrows <= nk <= BT_MAX_CHILDREN. */
    int    span[BT_MAX_CHILDREN] = { 0 };
    int    row_span[BT_MAX_CHILDREN] = { 0 };
    /* Explicit cells from `grid-area: <name>` (spec/grid_areas.md), -1 = auto.
     * An all-auto grid passes the same values it always did, so its placement is
     * byte-identical. */
    int    frow[BT_MAX_CHILDREN] = { 0 }, fcol[BT_MAX_CHILDREN] = { 0 };
    size_t prow[BT_MAX_CHILDREN], pcol[BT_MAX_CHILDREN];
    for (size_t i = 0; i < nk; ++i) {
        span[i] = kids[i]->grid_span;
        row_span[i] = kids[i]->grid_row_span;
        /* 1-based on the struct (0 = auto), 0-based in the solver. */
        frow[i] = kids[i]->grid_row_start - 1;
        fcol[i] = kids[i]->grid_col_start - 1;
    }
    if (fx_grid_place_span(nk, cols, span, row_span, frow, fcol, prow, pcol) != FX_OK)
        return BT_ERR_RANGE;

    /* The tallest row index over ALL items, not the last item's: with explicit
     * placement document order no longer implies row order, so reading the last
     * item's row would cut every row a named area put below it. */
    size_t nrows = 0;
    for (size_t i = 0; i < nk; ++i) {
        size_t rsp = (row_span[i] > 1) ? (size_t)row_span[i] : 1;
        size_t end = prow[i] + rsp;
        if (end > nrows) nrows = end;
    }
    /* Explicit grid rows (grid-template-rows) set a floor row count. When
     * the placement algorithm produces fewer rows than declared, the explicit
     * rows still occupy space (with zero-height measurements, their row-gap
     * still applies). More items than explicit rows flow into implicit rows,
     * already handled by the placement algorithm above. */
    if (node->grid_rows > nrows) nrows = node->grid_rows;
    if (nrows > BT_MAX_CHILDREN) return BT_ERR_RANGE;
    double rowh[BT_MAX_CHILDREN];
    for (size_t r = 0; r < nrows; ++r) rowh[r] = 0.0;
    int tracked = (node->grid_row_track != NULL && node->grid_nrow_track > 0);
    /* Inline-axis slack of each item in its area: an item that does not stretch
     * (fit_w, justify-self) is narrower than its columns (CSS Box Alignment 6.1). */
    double jx[BT_MAX_CHILDREN] = { 0 };

    for (size_t i = 0; i < nk; ++i) {
        size_t sp = (span[i] > 1) ? ((size_t)span[i] > cols ? cols : (size_t)span[i]) : 1;
        double iw = 0.0;
        for (size_t c = pcol[i]; c < pcol[i] + sp && c < cols; ++c) iw += col_w[c];
        iw += node->gap * (double)(sp - 1);
        double area = iw;
        iw = grid_item_width(kids[i], area);
        jx[i] = grid_item_shift(kids[i], area - iw);
        bt_status r = layout_node(kids[i], iw, depth + 1);
        if (r != BT_OK) return r;
        /* Items spanning several rows come last (CSS Grid 1 11.5): grid_span_rows. */
        if (row_span[i] > 1) continue;
        double least = kids[i]->h;
        if (kids[i]->gives) {
            int t = row_track(node, prow[i]);
            if (t < 0) least = 0.0;
            else if (node->inner_h > 0.0 && t == 0 && nrows == 1 && least > node->inner_h) least = node->inner_h;
        }
        if (least > rowh[prow[i]]) rowh[prow[i]] = least;
    }
    grid_span_rows(node, kids, nk, prow, row_span, rowh, nrows, rgap);
    if (tracked || node->inner_h > 0.0) grid_size_rows(node, rowh, nrows, rgap);
    if (!(node->inner_h > 0.0)) grid_fr_rows(node, kids, nk, prow, row_span, rowh, nrows, rgap);

    double rowy[BT_MAX_CHILDREN];
    double yy = pt;
    for (size_t r = 0; r < nrows; ++r) {
        rowy[r] = yy;
        yy += rowh[r] + rgap;
    }
    for (size_t i = 0; i < nk; ++i) {
        kids[i]->x = pl + col_x[pcol[i]] + jx[i];
        kids[i]->y = rowy[prow[i]];
        /* Block-axis alignment inside the item's grid area (CSS Box Alignment
         * 6.1): only once rows are sized by tracks, so a content-sized grid --
         * every row as tall as its tallest item -- keeps its exact placement. */
        if (node->grid_align || (node->grid_row_track != NULL && node->grid_nrow_track > 0)) {
            size_t r1 = prow[i] + ((row_span[i] > 1) ? (size_t)row_span[i] : 1) - 1;
            if (r1 >= nrows) r1 = nrows - 1;
            double area = rowy[r1] + rowh[r1] - rowy[prow[i]];
            double slack = area - kids[i]->h;
            if (kids[i]->align == BT_ALIGN_STRETCH && (slack > 0.0 || kids[i]->gives || (rows_are_px(node, prow[i], r1) && !node->grid_table)))
                kids[i]->h = area;
            else if (kids[i]->align == BT_ALIGN_CENTER && slack > 0.0) kids[i]->y += slack / 2.0;
            else if (kids[i]->align == BT_ALIGN_END && slack > 0.0) kids[i]->y += slack;
        }
        /* For rowspanning cells, set height to the cumulative spanned rows' height
         * so the paint rect (background/border) covers the full spanned area. */
        int rsp = row_span[i], placed = node->grid_align && kids[i]->align != BT_ALIGN_STRETCH;
        if (rsp > 1 && !placed) {
            size_t r0 = prow[i], r1 = r0 + (size_t)rsp - 1;
            if (r1 >= nrows) r1 = nrows > 0 ? nrows - 1 : 0;
            double span_h = rowy[r1] + rowh[r1] - rowy[r0];
            if (span_h > kids[i]->h) kids[i]->h = span_h;
        }
    }
    /* yy = pt + sum(rowh) + rgap*nrows; drop the trailing gap, add bottom padding. */
    node->h = (nrows > 0) ? (yy - rgap + pb) : (pt + pb);
    double left = node->inner_h - (node->h - pt - pb);
    if (node->inner_h > 0.0 && left > 0.0 && rows_packed(node)) {
        double dy = (node->align_content == CSS_AK_END) ? left
                  : (node->align_content == CSS_AK_CENTER || node->align_content == CSS_AK_SPACE_AROUND ||
                     node->align_content == CSS_AK_SPACE_EVENLY) ? left / 2.0 : 0.0;   /* space-*: kept together */
        for (size_t i = 0; i < nk; ++i) kids[i]->y += dy;
        node->h += left;
    }
    return BT_OK;
}

static bt_status layout_node(bt_node *node, double avail_w, unsigned depth) {
    if (depth > BT_MAX_DEPTH) return BT_ERR_RANGE;
    if (avail_w < 0.0) avail_w = 0.0;

    if (node->display == BX_DISPLAY_NONE) {
        node->w = 0.0;
        node->h = 0.0;
        return BT_OK;
    }

    node->w = avail_w;
    double pl = node->padding.left, pr = node->padding.right;
    double pt = node->padding.top, pb = node->padding.bottom;
    double cw = avail_w - pl - pr;
    if (cw < 0.0) cw = 0.0;

    /* Leaf: content height plus vertical padding. */
    if (node->child_count == 0 || node->children == NULL) {
        node->h = node->content_h + pt + pb;
        return BT_OK;
    }
    if (node->child_count > BT_MAX_CHILDREN) return BT_ERR_RANGE;

    /* Collect the rendered (non-none) children; none children get a zero rect. */
    bt_node *kids[BT_MAX_CHILDREN] = { 0 };   /* GCC -O1 cannot see nk bounds every read */
    size_t nk = 0;
    for (size_t i = 0; i < node->child_count; ++i) {
        bt_node *c = &node->children[i];
        if (c->display == BX_DISPLAY_NONE) {
            c->x = c->y = c->w = c->h = 0.0;
            continue;
        }
        kids[nk++] = c;
    }

    switch (node->display) {
        case BX_DISPLAY_FLEX:
            return layout_flex(node, kids, nk, pl, pt, pb, cw, depth);
        case BX_DISPLAY_GRID:
            return layout_grid(node, kids, nk, pl, pt, pb, cw, depth);
        default:
            return layout_block(node, kids, nk, pl, pt, pb, cw, depth);
    }
}

bt_status bt_layout(bt_node *root, double avail_w) {
    if (root == NULL) return BT_ERR_NULL_ARG;
    root->x = 0.0;
    root->y = 0.0;
    return layout_node(root, avail_w, 0);
}

/* --- Stage 2: position + z-index ----------------------------------------
 *
 * bt_resolve_positioning is a pure, allocation-free pass over the pv_box_def box
 * tree. It walks the tree depth-first (each box's children are the boxes whose
 * parent_id == this box's index; root boxes are those with parent_id == -1),
 * assigns a stable pre-order doc_order to every box, and for each box with
 * position != BT_POS_STATIC computes a final content-box rect:
 *
 *   - RELATIVE: keep the in-flow (box_x[i], box_y[i]) and offset by (inset_left,
 *     inset_top). Siblings are unaffected (the box's own content moves).
 *   - STICKY: the in-flow place; scrolling moves it (spec/sticky.md).
 *   - ABSOLUTE: walk the parent_id chain to the nearest positioned ancestor; its
 *     (box_x[a], box_y[a], box_w[a], box_h[a]) is the containing block (or the
 *     viewport if no positioned ancestor exists). Offset by (inset_left,
 *     inset_top).
 *   - FIXED: containing block is the viewport. Offset by (inset_left, inset_top).
 *
 * CSS_LEN_UNSET / CSS_LEN_AUTO on an inset → 0 offset on that axis (the box
 * anchors at the containing block's edge). Only top/left are honored in v1.
 *
 * Output is sorted by (z_index ASC, doc_order ASC) so the GUI can paint in
 * stacking order. CSS_LEN_UNSET on z_index → 0 in the output. NULL geometry
 * arrays are allowed: boxes without an in-flow rect resolve to zero-size at
 * the containing block's origin.
 *
 * Fails closed: out_count == NULL or (boxes == NULL && nbox > 0) →
 * BT_ERR_NULL_ARG; nbox > BT_MAX_POSITIONED → BT_ERR_RANGE (the GUI skips the
 * pass for that frame rather than painting garbage).
 */

/* The box tree's depth-first order: order[i] is the rank of box i, children in index order,
 * roots (parent_id == -1) first; a box no root reaches (a cycle, a dangling parent) ranks after
 * them in index order. Linear and iterative: GitHub resolves this once per out-of-flow
 * sub-layout, hundreds of times per frame, and the depth is the page's choice.
 * nbox <= BT_MAX_POSITIONED (the callers check). */
static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order) {
    int first[BT_MAX_POSITIONED], next[BT_MAX_POSITIONED];
    char visited[BT_MAX_POSITIONED] = {0};
    size_t rank = 0;
    for (size_t i = 0; i < nbox; ++i) first[i] = next[i] = -1;
    for (size_t i = nbox; i-- > 0;) {        /* descending, so each child list ascends */
        int p = boxes[i].parent_id;
        if (p < 0 || (size_t)p >= nbox) continue;
        next[i] = first[p];
        first[p] = (int)i;
    }
    for (size_t r = 0; r < nbox; ++r) {
        if (boxes[r].parent_id != -1) continue;
        int cur = (int)r;                    /* a tree: one parent each, so no node repeats */
        while (cur >= 0) {
            visited[cur] = 1;
            order[cur] = rank++;
            if (first[cur] >= 0) { cur = first[cur]; continue; }
            while (cur >= 0 && cur != (int)r && next[cur] < 0) cur = boxes[cur].parent_id;
            cur = (cur == (int)r) ? -1 : next[cur];
        }
    }
    for (size_t i = 0; i < nbox; ++i)
        if (!visited[i]) order[i] = rank++;
}

/* Walk the parent_id chain from `start` to find the nearest ancestor with
 * position != STATIC. Returns the ancestor's index, or -1 if none exists
 * (caller falls back to the viewport). Bounded by BT_MAX_DEPTH to keep a
 * hostile tree from looping. */
static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                                    size_t start) {
    int cur = (start < nbox) ? (int)boxes[start].parent_id : -1;
    unsigned hops = 0;
    while (cur >= 0 && (size_t)cur < nbox && hops < BT_MAX_DEPTH) {
        if (boxes[cur].position != BT_POS_STATIC) return cur;
        cur = (int)boxes[cur].parent_id;
        hops++;
    }
    return -1;
}

/* Resolves an inset <length-percentage>: PV_LEN_UNSET or BT_LEN_AUTO with no
 * percentage half → 0 (anchor at the containing block's edge); otherwise the px
 * half plus pct per-mille of `basis`.
 *
 * `basis` is the containing block's WIDTH for left/right and its HEIGHT for
 * top/bottom (CSS 2.1 9.3.2). Passing the wrong one is the only way to get this
 * wrong, which is why the two axes are resolved at separate call sites below
 * rather than through a shared four-value helper. */
static double resolve_inset(int v, int pct_pm, double basis) {
    return bx_lp_px(v, pct_pm, basis);
}

/* Stage 2b: an inset axis the author left undeclared (UNSET) or `auto`. Both
 * mean "no inset" for the unset checks; resolve_inset maps them to a 0 offset.
 * A percentage half makes the axis DECLARED even when the px half is the unset
 * sentinel -- `left: 50%` sets left, and reading only the px half would file it
 * under "author said nothing" and fall back to the static position. */
static int inset_unset(int v, int pct_pm) {
    return pct_pm == 0 && (v == PV_LEN_UNSET || v == BT_LEN_AUTO);
}

static double border_px(int w) { return (w > 0 && w != PV_LEN_UNSET) ? (double)w : 0.0; }

void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                         const double *box_x, const double *box_y,
                         const double *box_w, const double *box_h,
                         const char *placed, double viewport_w, double viewport_h,
                         double *cb_x, double *cb_y, double *cb_w, double *cb_h) {
    *cb_x = 0.0; *cb_y = 0.0; *cb_w = viewport_w; *cb_h = viewport_h;
    if (boxes == NULL || i >= nbox || boxes[i].position != BT_POS_ABSOLUTE) return;
    int ancestor = find_positioned_ancestor(boxes, nbox, i);
    /* The containing block may never have been placed (no in-flow rect): its
     * offsets would resolve against a zero rect. Climb to the nearest placed
     * ancestor, whose rect is real; a static ancestor is an approximation of the
     * true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps legacy behaviour. */
    if (placed != NULL) {
        unsigned hops = 0;
        while (ancestor >= 0 && (size_t)ancestor < nbox &&
               !placed[ancestor] && hops < BT_MAX_DEPTH) {
            ancestor = (int)boxes[ancestor].parent_id;
            hops++;
        }
    }
    if (ancestor >= 0 && (size_t)ancestor < nbox) {
        *cb_x = (box_x != NULL) ? box_x[ancestor] : 0.0;
        *cb_y = (box_y != NULL) ? box_y[ancestor] : 0.0;
        *cb_w = (box_w != NULL) ? box_w[ancestor] : 0.0;
        *cb_h = (box_h != NULL) ? box_h[ancestor] : 0.0;
        const pv_box_def *a = &boxes[ancestor];
        double l = border_px(a->bord_lw), r = border_px(a->bord_rw);
        double t = border_px(a->bord_tw), b = border_px(a->bord_bw);
        if (*cb_w >= l + r) { *cb_x += l; *cb_w -= l + r; }
        if (*cb_h >= t + b) { *cb_y += t; *cb_h -= t + b; }
    }
    /* else: the viewport (FIXED always; ABSOLUTE with no positioned ancestor). */
}

bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                                 const double *box_x, const double *box_y,
                                 const double *box_w, const double *box_h,
                                 double viewport_w, double viewport_h,
                                 bt_positioned *out, size_t out_cap,
                                 size_t *out_count) {
    return bt_resolve_positioning_ex(boxes, nbox, box_x, box_y, box_w, box_h,
                                     NULL, NULL, NULL, viewport_w, viewport_h,
                                     out, out_cap, out_count);
}

/* Stacking-context nesting (CSS 2.1 App E): a positioned box paints inside the context of
 * its nearest positioned ancestor that forms one, so its paint key is the chain of those
 * ancestors' keys (outermost first) followed by its own. Comparing chains level by level
 * keeps every context's descendants together, right after the context itself and in
 * their own (layer, z, tree order) inside it. A flat (z, tree order) sort painted a
 * z-index:auto pill BELOW the z-index:101 header that contains it.
 *
 * `order` arrives flat-sorted; it is re-sorted in place. Ancestors deeper than
 * BT_SC_DEPTH keep their outermost levels. On allocation failure the flat order stays
 * (fail-open: the old behaviour). */
#define BT_SC_DEPTH 16

typedef struct sc_chain {
    uint16_t len;
    uint16_t lvl[BT_SC_DEPTH];   /* indices into `order` (by ref), outermost first */
} sc_chain;

/* 1 when the box has an author transform other than none. */
static int box_has_transform(const pv_box_def *b) {
    return b->transform_tx != PV_LEN_UNSET || b->transform_ty != PV_LEN_UNSET ||
           b->transform_sx != PV_LEN_UNSET || b->transform_sy != PV_LEN_UNSET ||
           b->transform_rotate != PV_LEN_UNSET || b->transform_skx != PV_LEN_UNSET ||
           b->transform_sky != PV_LEN_UNSET;
}

static int sc_forms(const pv_box_def *b) {
    int has_tf = box_has_transform(b);
    cx_style st = { .position = b->position,
                    .z_index = (b->z_index == PV_LEN_UNSET) ? 0 : b->z_index,
                    .z_auto = (b->z_index == PV_LEN_UNSET), .opacity = b->opacity,
                    .mix_blend = b->mix_blend, .isolation = b->isolation,
                    .has_transform = has_tf };
    return cx_forms_stacking_context(&st);
}

static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref) {
    size_t n = (a->len < b->len) ? a->len : b->len;
    for (size_t k = 0; k < n; ++k) {
        if (a->lvl[k] == b->lvl[k]) continue;
        return cx_item_compare(&by_ref[a->lvl[k]], &by_ref[b->lvl[k]]);
    }
    return (a->len < b->len) ? -1 : (a->len > b->len) ? 1 : 0;
}

static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
                             cx_item *order, size_t n) {
    if (n < 2) return;
    int *ref_of_box = (int *)calloc(nbox, sizeof *ref_of_box);
    cx_item *by_ref = (cx_item *)calloc(n, sizeof *by_ref);
    sc_chain *ch = (sc_chain *)calloc(n, sizeof *ch);
    cx_item *buf = (cx_item *)calloc(n, sizeof *buf);
    sc_chain *cbuf = (sc_chain *)calloc(n, sizeof *cbuf);
    if (ref_of_box == NULL || by_ref == NULL || ch == NULL || buf == NULL || cbuf == NULL)
        goto out;
    for (size_t i = 0; i < nbox; ++i) ref_of_box[i] = -1;
    for (size_t i = 0; i < n; ++i) {
        by_ref[order[i].ref] = order[i];
        ref_of_box[tmp[order[i].ref].box_index] = (int)order[i].ref;
    }
    /* order[] is re-sorted below; chains are built per position in it. */
    for (size_t i = 0; i < n; ++i) {
        size_t self = order[i].ref;
        uint16_t up[BT_SC_DEPTH * 4];
        size_t nup = 0;
        int id = boxes[tmp[self].box_index].parent_id;
        /* A negative-z box keeps its flat place: the leading z<0 run is what the painter
         * draws behind the flow, each one with its owning context (owned-negz). */
        if (order[i].z_index < 0 && !order[i].z_auto) id = -1;
        for (size_t steps = 0; id >= 0 && (size_t)id < nbox && steps <= nbox; ++steps) {
            int r = ref_of_box[id];
            /* Only an OUT-OF-FLOW context captures: an in-flow relative one is painted
             * with its subtree by the deferral pass (bt_defer_roots). */
            int oof = boxes[id].position == BT_POS_ABSOLUTE || boxes[id].position == BT_POS_FIXED;
            if (r >= 0 && oof && sc_forms(&boxes[id]) && nup < sizeof up / sizeof up[0]) {
                up[nup++] = (uint16_t)r;
                /* A negative-z context stays at root level (above), so its subtree is
                 * rooted there too: chaining through ITS ancestors would sort a child
                 * before the context it belongs to (found by fuzz-bt). */
                if (by_ref[r].z_index < 0 && !by_ref[r].z_auto) break;
            }
            id = boxes[id].parent_id;
        }
        size_t keep = (nup < BT_SC_DEPTH - 1) ? nup : BT_SC_DEPTH - 1;
        sc_chain c = { 0, {0} };
        for (size_t k = 0; k < keep; ++k) c.lvl[c.len++] = up[nup - 1 - k];
        c.lvl[c.len++] = (uint16_t)self;
        ch[i] = c;
    }
    /* Stable bottom-up merge sort on (order, ch) together. */
    for (size_t width = 1; width < n; width *= 2) {
        for (size_t lo = 0; lo < n; lo += 2 * width) {
            size_t mid = (lo + width < n) ? lo + width : n;
            size_t hi = (lo + 2 * width < n) ? lo + 2 * width : n;
            size_t a = lo, b = mid, o = lo;
            while (a < mid && b < hi) {
                if (sc_chain_compare(&ch[b], &ch[a], by_ref) < 0) { buf[o] = order[b]; cbuf[o++] = ch[b++]; }
                else { buf[o] = order[a]; cbuf[o++] = ch[a++]; }
            }
            while (a < mid) { buf[o] = order[a]; cbuf[o++] = ch[a++]; }
            while (b < hi)  { buf[o] = order[b]; cbuf[o++] = ch[b++]; }
        }
        memcpy(order, buf, n * sizeof *order);
        memcpy(ch, cbuf, n * sizeof *ch);
    }
out:
    free(ref_of_box);
    free(by_ref);
    free(ch);
    free(buf);
    free(cbuf);
}

double bt_abs_auto_shift(double avail, double size, int horizontal) {
    double room = avail - size;
    return (room < 0.0 && horizontal) ? 0.0 : room / 2.0;
}

double bt_abs_auto_offset(double room, int before, int after, int horizontal) {
    if (!before) return 0.0;
    return after ? bt_abs_auto_shift(room, 0.0, horizontal) : room;
}

/* Where box i goes once it is out of (or offset in) the flow: its border-box origin. 0 when it is not
 * positioned. Reads only i's own insets and its containing block. */
int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const double *box_x, const double *box_y,
                   const double *box_w, const double *box_h,
                   const double *static_x, const double *static_y, const char *placed,
                   double viewport_w, double viewport_h, double *out_x, double *out_y) {
    if (boxes == NULL || i >= nbox || out_x == NULL || out_y == NULL) return 0;
    int pos = boxes[i].position;
    /* Only the four non-static values are positioned. 0/1/garbage → skip. */
    if (pos != BT_POS_RELATIVE && pos != BT_POS_ABSOLUTE &&
        pos != BT_POS_FIXED    && pos != BT_POS_STICKY) {
        return 0;
    }

    double cb_x, cb_y, cb_w, cb_h;
    bt_containing_block(boxes, nbox, i, box_x, box_y, box_w, box_h, placed,
                        viewport_w, viewport_h, &cb_x, &cb_y, &cb_w, &cb_h);
    /* FIXED → viewport (default). RELATIVE/STICKY → in-flow. */

    double x, y;
    double inset_l = resolve_inset(boxes[i].inset_left,   boxes[i].inset_left_pct,   cb_w);
    double inset_r = resolve_inset(boxes[i].inset_right,  boxes[i].inset_right_pct,  cb_w);
    double inset_t = resolve_inset(boxes[i].inset_top,    boxes[i].inset_top_pct,    cb_h);
    double inset_b = resolve_inset(boxes[i].inset_bottom, boxes[i].inset_bottom_pct, cb_h);

    double bw = (box_w != NULL) ? box_w[i] : 0.0;
    double bh = (box_h != NULL) ? box_h[i] : 0.0;

    if (pos == BT_POS_STICKY) {
        x = (box_x != NULL) ? box_x[i] : 0.0;
        y = (box_y != NULL) ? box_y[i] : 0.0;
    } else if (pos == BT_POS_RELATIVE) {
        x = (box_x != NULL) ? box_x[i] : 0.0;
        y = (box_y != NULL) ? box_y[i] : 0.0;
        /* R8: honour right/bottom for relative/sticky. right pushes
         * LEFT (←) and bottom pushes UP (↑) per CSS 2.2 §9.4.3.
         * left beats right when both are set, matching absolute/fixed
         * convention (spec says left wins for relative too). An AUTO inset
         * counts as unset (Stage 2b inset_unset). */
        if (!inset_unset(boxes[i].inset_right, boxes[i].inset_right_pct) && inset_unset(boxes[i].inset_left, boxes[i].inset_left_pct))
            x -= inset_r;
        else
            x += inset_l;
        if (!inset_unset(boxes[i].inset_bottom, boxes[i].inset_bottom_pct) && inset_unset(boxes[i].inset_top, boxes[i].inset_top_pct))
            y -= inset_b;
        else
            y += inset_t;
    } else {
        /* R4: honour right/bottom insets for absolute/fixed.
         * Stage 2b: an axis left UNSET/AUTO uses the STATIC position (the
         * hypothetical in-flow spot, CSS 2.2 §10.3.7/§10.6.4) when the
         * caller provides it; the containing-block edge is the fallback.
         * An explicit inset always wins; right/bottom keep their anchor. */
        if (!inset_unset(boxes[i].inset_right, boxes[i].inset_right_pct) && inset_unset(boxes[i].inset_left, boxes[i].inset_left_pct))
            x = cb_x + cb_w - bw - inset_r;
        else if (inset_unset(boxes[i].inset_left, boxes[i].inset_left_pct) && static_x != NULL)
            x = static_x[i];
        else
            x = cb_x + inset_l;
        if (!inset_unset(boxes[i].inset_bottom, boxes[i].inset_bottom_pct) && inset_unset(boxes[i].inset_top, boxes[i].inset_top_pct))
            y = cb_y + cb_h - bh - inset_b;
        else if (inset_unset(boxes[i].inset_top, boxes[i].inset_top_pct) && static_y != NULL)
            y = static_y[i];
        else
            y = cb_y + inset_t;
    }
    *out_x = x;
    *out_y = y;
    return 1;
}

bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                                    const double *box_x, const double *box_y,
                                    const double *box_w, const double *box_h,
                                    const double *static_x, const double *static_y,
                                    const char *placed,
                                    double viewport_w, double viewport_h,
                                    bt_positioned *out, size_t out_cap,
                                    size_t *out_count) {
    if (out_count == NULL) return BT_ERR_NULL_ARG;
    if (nbox > 0 && boxes == NULL) return BT_ERR_NULL_ARG;
    if (nbox > BT_MAX_POSITIONED) return BT_ERR_RANGE;

    *out_count = 0;
    if (nbox == 0) return BT_OK;

    size_t doc_orders[BT_MAX_POSITIONED];
    tree_order(boxes, nbox, doc_orders);

    /* Collect positioned boxes. We fill a stack-local buffer of the full count
     * (bounded by BT_MAX_POSITIONED), sort it, then copy the top out_cap
     * entries to out. This way the sort is correct even when count > out_cap:
     * the highest-stacking items always make it into the truncated output. */
    bt_positioned tmp[BT_MAX_POSITIONED];
    size_t tmp_count = 0;
    for (size_t i = 0; i < nbox; ++i) {
        double x, y;
        if (!bt_position_of(boxes, nbox, i, box_x, box_y, box_w, box_h, static_x, static_y, placed,
                            viewport_w, viewport_h, &x, &y)) continue;
        int z = (boxes[i].z_index == PV_LEN_UNSET) ? 0 : boxes[i].z_index;
        double bw = (box_w != NULL) ? box_w[i] : 0.0;
        double bh = (box_h != NULL) ? box_h[i] : 0.0;
        tmp[tmp_count].box_index = i;
        tmp[tmp_count].z_index = z;
        tmp[tmp_count].doc_order = doc_orders[i];
        tmp[tmp_count].x = x;
        tmp[tmp_count].y = y;
        tmp[tmp_count].w = bw;
        tmp[tmp_count].h = bh;
        tmp_count++;
    }

    /* Order via the compositor's pure paint-order logic (cx_, M1.1 increment 2)
     * instead of a hand-rolled flat (z_index ASC, doc_order ASC) sort. Every
     * entry here is already positioned (RELATIVE/ABSOLUTE/FIXED/STICKY), so its
     * cx_layer is always one of NEG_Z/ZERO_Z/POS_Z whether z-index, opacity,
     * mix-blend/isolation or transform is what forms the context (all land the
     * box in ZERO_Z when z is 0/auto) -- ordering by (layer, z, doc_order) is
     * therefore exactly the old (z, doc_order) order: byte-identical, per
     * spec/compositor.md section 5. is_float/is_inline are irrelevant here (a
     * positioned box always lands in NEG_Z/ZERO_Z/POS_Z regardless of them). */
    cx_item order[BT_MAX_POSITIONED];
    for (size_t i = 0; i < tmp_count; ++i) {
        int z_auto = (boxes[tmp[i].box_index].z_index == PV_LEN_UNSET) ? 1 : 0;
        int has_tf = box_has_transform(&boxes[tmp[i].box_index]);
        cx_style st = { .position = boxes[tmp[i].box_index].position,
                         .z_index = tmp[i].z_index, .z_auto = z_auto,
                         .opacity = boxes[tmp[i].box_index].opacity,
                         .mix_blend = boxes[tmp[i].box_index].mix_blend,
                         .isolation = boxes[tmp[i].box_index].isolation,
                         .is_float = 0, .is_inline = 0, .has_transform = has_tf };
        order[i].layer = cx_box_layer(&st);
        order[i].z_index = tmp[i].z_index;
        order[i].z_auto = z_auto;
        order[i].doc_order = tmp[i].doc_order;
        order[i].ref = i;
    }
    cx_sort(order, tmp_count);
    nest_in_contexts(boxes, nbox, tmp, order, tmp_count);

    bt_positioned sorted[BT_MAX_POSITIONED];
    for (size_t i = 0; i < tmp_count; ++i) sorted[i] = tmp[order[i].ref];
    for (size_t i = 0; i < tmp_count; ++i) tmp[i] = sorted[i];

    /* Copy the top out_cap entries to out. */
    size_t to_copy = (tmp_count < out_cap) ? tmp_count : out_cap;
    for (size_t i = 0; i < to_copy; ++i) out[i] = tmp[i];
    *out_count = tmp_count;
    return BT_OK;
}

/* Shared walk for the Stage 2d classifiers: nearest==1 stops at the first
 * ABSOLUTE/FIXED box, nearest==0 remembers the last one seen (outermost). */
static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest) {
    if (boxes == NULL || bid < 0 || (size_t)bid >= nbox) return -1;
    int found = -1;
    size_t cur = (size_t)bid;
    for (size_t steps = 0; steps <= nbox; ++steps) {
        const pv_box_def *b = &boxes[cur];
        if (b->position == BT_POS_ABSOLUTE || b->position == BT_POS_FIXED) {
            if (nearest) return (int)cur;
            found = (int)cur;
        }
        if (b->parent_id < 0) return found;                /* reached the root */
        if ((size_t)b->parent_id >= nbox) return -1;       /* dangling: fail open */
        cur = (size_t)b->parent_id;
    }
    return -1;  /* more links than boxes: a parent cycle, fail open */
}

int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid) {
    return oof_walk(boxes, nbox, bid, 1);
}

int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid) {
    return oof_walk(boxes, nbox, bid, 0);
}

/* A transform, a translate percentage or any filter makes a box the containing block of
 * its fixed descendants. */
static int box_captures_fixed(const pv_box_def *b) {
    return box_has_transform(b) || b->transform_tx_pct != 0 || b->transform_ty_pct != 0 ||
           b->filter_blur > 0 || b->filter_grayscale > 0 || b->filter_brightness > 0 ||
           b->filter_contrast > 0 || b->filter_sepia > 0 || b->filter_invert > 0 ||
           b->filter_saturate > 0 || b->filter_hue_rotate > 0 ||
           b->filter_drop_dx != 0 || b->filter_drop_dy != 0 || b->filter_drop_blur > 0;
}

int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid) {
    if (boxes == NULL || bid < 0 || (size_t)bid >= nbox) return 0;
    int fixed_seen = 0;
    size_t cur = (size_t)bid;
    for (size_t steps = 0; steps <= nbox; ++steps) {
        const pv_box_def *b = &boxes[cur];
        /* a capturing ancestor ends that fixed box's pinning; an outer fixed box can
         * still pin the whole chain */
        if (fixed_seen && box_captures_fixed(b)) fixed_seen = 0;
        if (b->position == BT_POS_FIXED) fixed_seen = 1;
        if (b->parent_id < 0) return fixed_seen;           /* reached the root */
        if ((size_t)b->parent_id >= nbox) return 0;        /* dangling: fail open */
        cur = (size_t)b->parent_id;
    }
    return 0;  /* a parent cycle: fail open */
}

int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid) {
    if (boxes == NULL || bid >= nbox) return 1;  /* fail closed: hidden */
    for (size_t steps = 0; steps <= nbox; ++steps) {
        const pv_box_def *b = &boxes[bid];
        if (b->visibility == CSS_VIS_HIDDEN || b->visibility == CSS_VIS_COLLAPSE)
            return 1;
        if (b->visibility == CSS_VIS_VISIBLE) return 0;    /* the nearest one that says so decides */
        if (b->parent_id < 0) return 0;                    /* reached the root */
        if ((size_t)b->parent_id >= nbox) return 1;        /* dangling link */
        bid = (size_t)b->parent_id;
    }
    return 1;  /* more links than boxes: a parent cycle */
}

int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid) {
    if (boxes == NULL || root >= nbox || bid >= nbox) return 0;
    for (size_t steps = 0; steps <= nbox; ++steps) {
        if (bid == root) return 1;
        int p = boxes[bid].parent_id;
        if (p < 0 || (size_t)p >= nbox) return 0;
        bid = (size_t)p;
    }
    return 0;
}

double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both) {
    int ua = inset_unset(a, a_pct), ub = inset_unset(b, b_pct);
    if (both != NULL) *both = (!ua && !ub);
    double v = cb - (ua ? 0.0 : resolve_inset(a, a_pct, cb))
                  - (ub ? 0.0 : resolve_inset(b, b_pct, cb));
    return (v > 0.0) ? v : 0.0;
}

int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i) {
    if (boxes == NULL || i >= nbox || boxes[i].opacity <= 0 || boxes[i].opacity >= 100) return 0;
    if (boxes[i].z_index != PV_LEN_UNSET && boxes[i].z_index < 0) return 0;
    for (size_t k = 0; k < nbox; ++k) if (boxes[k].parent_id == (int)i) return 1;
    return 0;
}

static int own_z(const pv_box_def *b) { return (b->z_index == PV_LEN_UNSET) ? 0 : b->z_index; }

int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i) {
    if (boxes == NULL || i >= nbox) return -1;
    int id = (int)i;
    for (size_t hop = 0; id >= 0 && (size_t)id < nbox && hop < nbox; ++hop) {
        int oof = boxes[id].position == BT_POS_ABSOLUTE || boxes[id].position == BT_POS_FIXED;
        if (oof && own_z(&boxes[id]) < 0) return id;
        /* Inside a context of its own that is not behind: it paints there. */
        if (oof && (size_t)id != i && sc_forms(&boxes[id])) return -1;
        id = boxes[id].parent_id;
    }
    return -1;
}

size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos) {
    size_t n = 0;
    while (pos != NULL && n < npos && (pos[n].z_index < 0 || bt_behind_root(boxes, nbox, pos[n].box_index) >= 0)) ++n;
    return n;
}

int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root) {
    if (boxes == NULL || root_of == NULL || root >= nbox) return 0;
    int z = own_z(&boxes[root]);
    int cur = boxes[root].parent_id;
    for (size_t hop = 0; cur >= 0 && (size_t)cur < nbox && hop < nbox; ++hop) {
        int r = root_of[cur];
        if (r < 0 || (size_t)r >= nbox) break;
        if (own_z(&boxes[r]) > z) z = own_z(&boxes[r]);
        cur = boxes[r].parent_id;
    }
    return z;
}

/* Whether nested root s has to wait for an out-of-flow box of the enclosing root `cur`: one that
 * precedes it in the tree at no higher z, and none stacked above it, which it would cover. `last`
 * is the greatest tree rank inside each box's subtree. */
static int waits_inside(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos,
                        const size_t *order, const size_t *last, size_t cur, size_t s) {
    int under = 0, zs = own_z(&boxes[s]), zc = own_z(&boxes[cur]);
    for (size_t k = 0; k < npos; ++k) {
        size_t p = pos[k].box_index;
        if (p >= nbox || order[p] <= order[cur] || order[p] > last[cur]) continue;
        if (order[p] >= order[s] && order[p] <= last[s]) continue;      /* inside s: goes with it */
        int zp = own_z(&boxes[p]);
        if (zp < 0 || bt_oof_root(boxes, nbox, (int)p) != (int)p) continue;
        if (zp > zs && zp <= zc) return 0;
        if (zp <= zs && order[p] < order[s]) under = 1;
    }
    return under;
}

size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positioned *pos, size_t npos,
                      const char *in_flow, int *root_of, size_t *order_of) {
    if (root_of == NULL) return 0;
    for (size_t i = 0; i < nbox; ++i) root_of[i] = -1;
    if (order_of != NULL)
        for (size_t i = 0; i < nbox; ++i) order_of[i] = i;
    if (boxes == NULL || (pos == NULL && npos > 0) || in_flow == NULL || nbox == 0 ||
        nbox > BT_MAX_POSITIONED)
        return 0;

    /* TREE order, not index order: a child box can be registered before its parent
     * (a nested positioned box reserves its id first), so only the depth-first walk
     * says which of two boxes comes first in the document. */
    size_t order[BT_MAX_POSITIONED] = {0};
    tree_order(boxes, nbox, order);
    if (order_of != NULL)
        for (size_t i = 0; i < nbox; ++i) order_of[i] = order[i];

    size_t by_order[BT_MAX_POSITIONED];
    for (size_t i = 0; i < nbox; ++i) by_order[order[i]] = i;
    size_t last[BT_MAX_POSITIONED];
    for (size_t i = 0; i < nbox; ++i) last[i] = order[i];
    for (size_t k = nbox; k-- > 0; ) {      /* children come after their parent in the walk */
        size_t i = by_order[k];
        int par = boxes[i].parent_id;
        if (par >= 0 && (size_t)par < nbox && order[par] < order[i] && last[i] > last[par]) last[par] = last[i];
    }
    size_t nroots = 0;
    for (size_t s = 0; s < nbox; ++s) {
        int position = boxes[s].position;
        int fades = in_flow[s] && bt_fades(boxes, nbox, s);
        if (!in_flow[s] || (!fades && position != BT_POS_RELATIVE && position != BT_POS_STICKY))
            continue;
        if (bt_oof_root(boxes, nbox, (int)s) >= 0) continue;   /* inside an OOF subtree */
        int zs = own_z(&boxes[s]);
        /* Something painted after the flow belongs UNDER s: an out-of-flow box of lower z, or of its
         * own z and earlier in the tree (not one nested in another out-of-flow box: that one is painted
         * inside its own anchor's subtree), or the in-flow context a negative box paints in. A box
         * that stacks above s then has that same box under it, so the order among them holds. */
        int under = 0;
        for (size_t k = 0; k < npos && !under && !fades; ++k) {
            size_t p = pos[k].box_index;
            if (p >= nbox || (order[p] >= order[s] && order[p] <= last[s])) continue;
            int zp = own_z(&boxes[p]);
            if (zp < 0) {
                int o = boxes[p].parent_id;
                for (size_t hop = 0; o >= 0 && (size_t)o < nbox && hop < nbox && !(in_flow[o] && sc_forms(&boxes[o])); ++hop)
                    o = boxes[o].parent_id;
                if (o < 0 || (size_t)o >= nbox || (order[o] <= order[s] && last[o] >= order[s])) continue;
                under = own_z(&boxes[o]) < zs && order[o] > order[s];
                continue;
            }
            if (zp > zs || (zp == zs && order[p] > order[s])) continue;
            under = bt_oof_root(boxes, nbox, (int)p) == (int)p;
        }
        /* What scrolls under a sticky box may come anywhere after it in the tree. */
        if (!under && !fades && (position != BT_POS_STICKY || zs < 0)) continue;
        /* Outermost: skip when an ancestor is already a deferred root. Roots are met
         * in index order, which is not tree order, so ancestors are settled below. */
        root_of[s] = (int)s;
        ++nroots;
    }
    /* Keep the outermost roots, plus a nested one whose z is STRICTLY above that of the
     * nearest root enclosing it: such a box has its own turn in the positioned layer
     * (after the earlier boxes of the outer root's z), so riding inside the outer root
     * would paint it under a later sibling of lower z. Walking in TREE order settles
     * every ancestor before its descendants. */
    for (size_t k = 0; k < nbox; ++k) {
        size_t s = by_order[k];
        if (root_of[s] != (int)s) continue;
        int cur = boxes[s].parent_id;
        for (size_t hop = 0; cur >= 0 && (size_t)cur < nbox && hop < nbox; ++hop) {
            if (root_of[cur] == cur) {
                int zc = (boxes[cur].z_index == PV_LEN_UNSET) ? 0 : boxes[cur].z_index;
                int zs = (boxes[s].z_index == PV_LEN_UNSET) ? 0 : boxes[s].z_index;
                if (bt_fades(boxes, nbox, (size_t)cur) ||
                    (zs <= zc && !waits_inside(boxes, nbox, pos, npos, order, last, (size_t)cur, s))) {
                    root_of[s] = -1;
                    --nroots;
                }
                break;
            }
            cur = boxes[cur].parent_id;
        }
    }
    for (size_t i = 0; i < nbox; ++i) {
        if (root_of[i] == (int)i) continue;
        int cur = boxes[i].parent_id;
        for (size_t hop = 0; cur >= 0 && (size_t)cur < nbox && hop < nbox; ++hop) {
            if (root_of[cur] == cur) { root_of[i] = cur; break; }
            cur = boxes[cur].parent_id;
        }
    }
    return nroots;
}
