/* pv_cols.c - `<col>`/`<colgroup>` widths (CSS 2.1 17.3, spec/table_layout.md).
 *
 * The layout reads a column's width from its cells. Runs with the collapsing pass, before any box is
 * registered: the cells of the first row that say nothing about their width take their column's.
 * A group's own width sizes nothing, as in Firefox. */
#include "page_view_internal.h"

#include <string.h>

typedef struct { int px, pct; } col_width;   /* px of the column (its cells' border box), or per-mille */

static css_style *own_style(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache) {
    (void)cached_element_style_ref(lxb_dom_interface_element(n), sheet, cache);
    return pv_cached_style(cache, n);
}

static col_width width_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache) {
    const css_style *cs = own_style(n, sheet, cache);
    const col_width none = { 0, 0 };
    if (cs == NULL) return none;
    if (cs->width != CSS_LEN_UNSET && cs->width > 0 && cs->pct[CSS_PCT_WIDTH] == 0)
        return (col_width){ cs->width, 0 };
    if (cs->pct[CSS_PCT_WIDTH] > 0) return (col_width){ 0, cs->pct[CSS_PCT_WIDTH] };
    size_t len = 0;
    const char *v = (const char *)lxb_dom_element_get_attribute(lxb_dom_interface_element(n),
                                                                (const lxb_char_t *)"width", 5, &len);
    int px = 0, pm = 0;
    int kind = (v != NULL) ? ph_parse_dimension(v, len, &px, &pm) : 0;
    if (kind == 1) return (col_width){ px, 0 };
    if (kind == 2) return (col_width){ 0, pm };
    return none;
}

static int add_cols(lxb_dom_node_t *n, col_width w, col_width *col, int at) {
    int span = cell_span_attr(n, "span", 4, PV_MAX_GRID_COLS);
    if (span < 1) span = 1;
    for (int k = 0; k < span && at < PV_MAX_GRID_COLS; ++k) col[at++] = w;
    return at;
}

static int side_px(int v) { return (v != CSS_LEN_UNSET && v > 0) ? v : 0; }

static void give_width(css_style *cs, col_width w) {
    if (cs->width != CSS_LEN_UNSET || cs->pct[CSS_PCT_WIDTH] != 0 || cs->width_auto) return;
    if (w.pct > 0) { 
        cs->pct[CSS_PCT_WIDTH] = w.pct;
        cs->width = 0;
        /* The column's share is the cell's border box. */
        if (cs->height == CSS_LEN_UNSET && cs->pct[CSS_PCT_HEIGHT] == 0) cs->box_sizing = CSS_BOXS_BORDER;
        return;
    }
    if (w.px <= 0) return;
    int px = w.px;
    if (cs->box_sizing != CSS_BOXS_BORDER)
        px -= side_px(cs->pad_left) + side_px(cs->pad_right) + side_px(cs->border_left_width) +
              side_px(cs->border_right_width);
    cs->width = (px > 1) ? px : 1;
}

static lxb_dom_node_t *first_row(lxb_dom_node_t *table, const css_sheet *sheet, pv_style_cache *cache) {
    static const lxb_tag_id_t order[] = { LXB_TAG_THEAD, LXB_TAG_TBODY, LXB_TAG_TFOOT };
    for (size_t k = 0; k < sizeof order / sizeof order[0]; ++k)
        for (lxb_dom_node_t *g = table->first_child; g != NULL; g = g->next) {
            if (g->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(g) != order[k]) continue;
            const css_style *gs = own_style(g, sheet, cache);
            if (gs == NULL || gs->display == CSS_DISP_NONE) continue;
            for (lxb_dom_node_t *r = g->first_child; r != NULL; r = r->next) {
                if (r->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(r) != LXB_TAG_TR) continue;
                const css_style *rs = own_style(r, sheet, cache);
                if (rs != NULL && rs->display != CSS_DISP_NONE) return r;
            }
        }
    return NULL;
}

void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache) {
    col_width col[PV_MAX_GRID_COLS];
    const col_width none = { 0, 0 };
    int n = 0;
    lxb_dom_node_t *t = (lxb_dom_node_t *)table;
    for (lxb_dom_node_t *g = t->first_child; g != NULL; g = g->next) {
        if (g->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (node_tag(g) == LXB_TAG_COL) { n = add_cols(g, width_of(g, sheet, cache), col, n); continue; }
        if (node_tag(g) != LXB_TAG_COLGROUP) continue;
        int had = 0;
        for (lxb_dom_node_t *c = g->first_child; c != NULL; c = c->next)
            if (c->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(c) == LXB_TAG_COL) {
                n = add_cols(c, width_of(c, sheet, cache), col, n);
                had = 1;
            }
        if (!had) n = add_cols(g, none, col, n);
    }
    if (n == 0) return;
    lxb_dom_node_t *row = first_row(t, sheet, cache);
    int at = 0;
    for (lxb_dom_node_t *c = (row != NULL) ? row->first_child : NULL; c != NULL && at < n; c = c->next) {
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT || (node_tag(c) != LXB_TAG_TD && node_tag(c) != LXB_TAG_TH)) continue;
        css_style *cs = own_style(c, sheet, cache);
        if (cs == NULL) return;
        if (cs->display == CSS_DISP_NONE) continue;
        int span = cell_span_attr(c, "colspan", 7, PV_MAX_GRID_COLS);
        if (span < 1) span = 1;
        col_width sum = none;
        int all_px = 1, all_pct = 1;
        for (int k = at; k < at + span; ++k) {
            const col_width w = (k < n) ? col[k] : none;
            sum.px += w.px;
            sum.pct += w.pct;
            if (w.px <= 0) all_px = 0;
            if (w.pct <= 0) all_pct = 0;
        }
        if (!all_px) sum.px = 0;
        if (!all_pct) sum.pct = 0;
        give_width(cs, sum);
        at += span;
    }
}
