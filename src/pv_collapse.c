/* pv_collapse.c - the collapsing border model over the parsed tables (spec/border_collapse.md).
 *
 * Runs once per view, before any box is registered: the borders that win are written into the memoized
 * styles of the cells, and the row, group and table borders that took part are taken out of theirs. */
#include "page_view_internal.h"

#include <stdlib.h>
#include <string.h>

#include "border_collapse.h"

typedef struct {
    lxb_dom_element_t **el;   /* the cells, in tree order */
    bcl_cell           *cell;
    size_t              n, cap;
    bcl_side           *rows; /* four per row */
    int                 nrows, rows_cap, ncols;
    int                *busy; /* per column: rows a rowspan above still covers */
    lxb_dom_element_t **strip; /* rows and groups that lose their borders */
    size_t              nstrip, strip_cap;
} table_grid;

static css_style *own_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache) {
    (void)cached_element_style_ref(el, sheet, cache);
    return pv_cached_style(cache, (const lxb_dom_node_t *)el);
}

static void read_sides(const css_style *cs, bcl_side out[4]) {
    const int w[4] = { cs->border_top_width, cs->border_right_width, cs->border_bottom_width, cs->border_left_width };
    const int s[4] = { cs->border_top_style, cs->border_right_style, cs->border_bottom_style, cs->border_left_style };
    const int c[4] = { cs->border_top_color, cs->border_right_color, cs->border_bottom_color, cs->border_left_color };
    for (int k = 0; k < 4; ++k) {
        int none = s[k] < CSS_BST_SOLID;
        out[k] = (bcl_side){ none ? 0 : (w[k] == CSS_LEN_UNSET) ? PV_BORDER_MEDIUM : (w[k] > 0) ? w[k] : 0, s[k],
                             (c[k] == -1 && cs->color >= 0) ? cs->color : c[k] };
        /* 17.6.2: the two bevels swap their meaning, and one px of either is a plain line. */
        if (out[k].style >= CSS_BST_GROOVE && out[k].width == 1) out[k].style = CSS_BST_SOLID;
        else if (out[k].style == CSS_BST_INSET) out[k].style = CSS_BST_RIDGE;
        else if (out[k].style == CSS_BST_OUTSET) out[k].style = CSS_BST_GROOVE;
    }
}

static void write_sides(css_style *cs, const bcl_side in[4]) {
    int *w[4] = { &cs->border_top_width, &cs->border_right_width, &cs->border_bottom_width, &cs->border_left_width };
    int *s[4] = { &cs->border_top_style, &cs->border_right_style, &cs->border_bottom_style, &cs->border_left_style };
    int *c[4] = { &cs->border_top_color, &cs->border_right_color, &cs->border_bottom_color, &cs->border_left_color };
    for (int k = 0; k < 4; ++k) { *w[k] = in[k].width; *s[k] = in[k].style; *c[k] = in[k].color; }
}

static int grow(void **p, size_t *cap, size_t need, size_t size) {
    if (need <= *cap) return 1;
    size_t nc = (*cap != 0) ? *cap * 2 : 32;
    if (nc < need) nc = need;
    if (nc > SIZE_MAX / size) return 0;
    void *g = realloc(*p, nc * size);
    if (g == NULL) return 0;
    *p = g;
    *cap = nc;
    return 1;
}

static int keep_strip(table_grid *t, lxb_dom_element_t *el) {
    if (!grow((void **)&t->strip, &t->strip_cap, t->nstrip + 1, sizeof *t->strip)) return 0;
    t->strip[t->nstrip++] = el;
    return 1;
}

/* Places the cells of one row (HTML 4.9.12.1). 0 when the table cannot be modelled. */
static int add_row(table_grid *t, lxb_dom_element_t *row, const bcl_side group[4], const css_sheet *sheet,
                   pv_style_cache *cache) {
    const css_style *rs = own_style(row, sheet, cache);
    if (rs == NULL) return 0;
    if (rs->display == CSS_DISP_NONE) return 1;
    if (rs->display != CSS_DISP_UNSET && rs->display != CSS_DISP_TABLE_ROW) return 0;
    size_t cap = (size_t)t->rows_cap;
    if (!grow((void **)&t->rows, &cap, (size_t)t->nrows + 1, 4 * sizeof *t->rows) || cap > INT_MAX / 2) return 0;
    t->rows_cap = (int)cap;
    bcl_side *side = &t->rows[(size_t)t->nrows * 4];
    read_sides(rs, side);
    side[BCL_LEFT] = bcl_winner(side[BCL_LEFT], group[BCL_LEFT]);
    side[BCL_RIGHT] = bcl_winner(side[BCL_RIGHT], group[BCL_RIGHT]);
    if (!keep_strip(t, row)) return 0;
    int col = 0;
    for (lxb_dom_node_t *n = ((lxb_dom_node_t *)row)->first_child; n != NULL; n = n->next) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT || (node_tag(n) != LXB_TAG_TD && node_tag(n) != LXB_TAG_TH)) continue;
        const css_style *cs = own_style(lxb_dom_interface_element(n), sheet, cache);
        if (cs == NULL) return 0;
        if (cs->display == CSS_DISP_NONE) continue;
        if (cs->display != CSS_DISP_UNSET && cs->display != CSS_DISP_TABLE_CELL) return 0;
        while (col < PV_MAX_GRID_COLS && t->busy[col] > 0) ++col;
        int cols = cell_span_attr(n, "colspan", 7, PV_MAX_GRID_COLS), down = cell_span_attr(n, "rowspan", 7, PV_MAX_ROW_SPAN);
        if (cols < 1) cols = 1;
        if (down < 1) down = 1;
        if (col + cols > PV_MAX_GRID_COLS) return 0;
        size_t cc = t->cap, ec = t->cap;
        if (!grow((void **)&t->cell, &cc, t->n + 1, sizeof *t->cell) ||
            !grow((void **)&t->el, &ec, t->n + 1, sizeof *t->el)) return 0;
        t->cap = cc;
        bcl_cell *c = &t->cell[t->n];
        *c = (bcl_cell){ .row = t->nrows, .col = col, .rows = down, .cols = cols };
        read_sides(cs, c->side);
        t->el[t->n++] = lxb_dom_interface_element(n);
        for (int k = 0; k < cols; ++k) t->busy[col + k] = down;
        col += cols;
        if (col > t->ncols) t->ncols = col;
    }
    for (int k = 0; k < PV_MAX_GRID_COLS; ++k) if (t->busy[k] > 0) --t->busy[k];
    ++t->nrows;
    return 1;
}

static int add_group(table_grid *t, lxb_dom_node_t *g, const css_sheet *sheet, pv_style_cache *cache) {
    const css_style *gs = own_style(lxb_dom_interface_element(g), sheet, cache);
    if (gs == NULL) return 0;
    if (gs->display == CSS_DISP_NONE) return 1;
    if (gs->display != CSS_DISP_UNSET && gs->display != CSS_DISP_TABLE_ROW_GROUP) return 0;
    bcl_side side[4];
    read_sides(gs, side);
    int first = t->nrows;
    size_t cells = t->n;
    memset(t->busy, 0, PV_MAX_GRID_COLS * sizeof *t->busy);
    for (lxb_dom_node_t *r = g->first_child; r != NULL; r = r->next)
        if (r->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(r) == LXB_TAG_TR &&
            !add_row(t, lxb_dom_interface_element(r), side, sheet, cache)) return 0;
    if (t->nrows == first) return 1;
    /* A rowspan ends with its row group. */
    for (size_t i = cells; i < t->n; ++i)
        if (t->cell[i].rows > t->nrows - t->cell[i].row) t->cell[i].rows = t->nrows - t->cell[i].row;
    bcl_side *top = &t->rows[(size_t)first * 4 + BCL_TOP], *bottom = &t->rows[(size_t)(t->nrows - 1) * 4 + BCL_BOTTOM];
    *top = bcl_winner(*top, side[BCL_TOP]);
    *bottom = bcl_winner(*bottom, side[BCL_BOTTOM]);
    return keep_strip(t, lxb_dom_interface_element(g));
}

static void collapse_table(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache) {
    const css_style *ts = own_style(table, sheet, cache);
    if (ts == NULL || ts->border_collapse != CSS_BCOL_COLLAPSE ||
        (ts->display != CSS_DISP_UNSET && ts->display != CSS_DISP_TABLE)) return;
    bcl_side frame[4];
    read_sides(ts, frame);
    table_grid t;
    memset(&t, 0, sizeof t);
    t.busy = (int *)calloc(PV_MAX_GRID_COLS, sizeof *t.busy);
    int ok = t.busy != NULL;
    static const lxb_tag_id_t order[] = { LXB_TAG_THEAD, LXB_TAG_TBODY, LXB_TAG_TFOOT };
    for (size_t k = 0; ok && k < sizeof order / sizeof order[0]; ++k)
        for (lxb_dom_node_t *g = ((lxb_dom_node_t *)table)->first_child; ok && g != NULL; g = g->next)
            if (g->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(g) == order[k]) ok = add_group(&t, g, sheet, cache);
    if (ok && t.n > 0 && bcl_resolve(t.cell, t.n, t.rows, t.nrows, t.ncols, frame)) {
        static const bcl_side gone[4] = { { 0, CSS_BST_NONE, -1 }, { 0, CSS_BST_NONE, -1 },
                                          { 0, CSS_BST_NONE, -1 }, { 0, CSS_BST_NONE, -1 } };
        css_style *cs;
        for (size_t i = 0; i < t.n; ++i)
            if ((cs = own_style(t.el[i], sheet, cache)) != NULL) write_sides(cs, t.cell[i].side);
        for (size_t i = 0; i < t.nstrip; ++i)
            if ((cs = own_style(t.strip[i], sheet, cache)) != NULL) write_sides(cs, gone);
        if ((cs = own_style(table, sheet, cache)) != NULL) {
            write_sides(cs, gone);
            cs->pad_top = cs->pad_right = cs->pad_bottom = cs->pad_left = 0;   /* 17.6.2 */
        }
    }
    free(t.busy);
    free(t.cell);
    free(t.el);
    free(t.rows);
    free(t.strip);
}

void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache) {
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root))
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(n) == LXB_TAG_TABLE) {
            pv_col_widths(lxb_dom_interface_element(n), sheet, cache);
            collapse_table(lxb_dom_interface_element(n), sheet, cache);
        }
}
