/*
 * tab_child_box -- the box of an element the layout gave none (spec/js_geom.md «Bloques sin caja»).
 *
 * The painter registers a box only for what paints or moves something; a plain block reaches the
 * geometry table as the union of its text, 9 px wide where CSS 2.1 10.3.3 makes it as wide as its
 * container. A page that measures its container to size a carousel, a canvas or a virtual list read
 * that 9. The answer is worked out when a script asks, from the nearest laid-out ancestor.
 */
#define _GNU_SOURCE

#include "tab_internal.h"

#define CB_DEPTH 256        /* boxless ancestors climbed */
#define CB_SIBLINGS 64      /* earlier siblings looked at for the top of an empty block */

typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt; } cb_edges;

static int px_of(int v, int pm, int base) {
    if (v == CSS_LEN_UNSET || v == CSS_LEN_AUTO) v = 0;
    return v + (int)lround(pm / 1000.0 * base);
}

static int tag_is(child_state *cs, dom_node_id h, const char *const *names, size_t n) {
    size_t tl = 0;
    const char *t = dom_tag_name(cs->idx, h, &tl);
    for (size_t i = 0; t != NULL && i < n; ++i)
        if (strlen(names[i]) == tl && strncasecmp(names[i], t, tl) == 0) return 1;
    return 0;
}

/* h's horizontal edges and those above its content, `base` = its containing block's width. */
static cb_edges edges_of(child_state *cs, dom_node_id h, const css_style *st, int base) {
    static const char *const LISTS[] = { "ul", "ol", "menu", "dir" };
    static const char *const BOTH[] = { "blockquote", "figure" };
    static const char *const DD[] = { "dd" };
    static const char *const BODY[] = { "body" };
    cb_edges e = { px_of(st->margin_left, st->pct[CSS_PCT_MARGIN_LEFT], base), px_of(st->margin_right, st->pct[CSS_PCT_MARGIN_RIGHT], base),
                   px_of(st->pad_left, st->pct[CSS_PCT_PAD_LEFT], base), px_of(st->pad_right, st->pct[CSS_PCT_PAD_RIGHT], base),
                   px_of(st->pad_top, st->pct[CSS_PCT_PAD_TOP], base),
                   st->border_left_style > CSS_BST_HIDDEN ? px_of(st->border_left_width, 0, 0) : 0,
                   st->border_right_style > CSS_BST_HIDDEN ? px_of(st->border_right_width, 0, 0) : 0,
                   st->border_top_style > CSS_BST_HIDDEN ? px_of(st->border_top_width, 0, 0) : 0 };
    if (st->pad_left == CSS_LEN_UNSET && st->pct[CSS_PCT_PAD_LEFT] == 0 && tag_is(cs, h, LISTS, 4)) e.pl = 40;
    if (st->margin_left == CSS_LEN_UNSET && st->pct[CSS_PCT_MARGIN_LEFT] == 0 && (tag_is(cs, h, BOTH, 2) || tag_is(cs, h, DD, 1))) e.ml = 40;
    if (st->margin_right == CSS_LEN_UNSET && st->pct[CSS_PCT_MARGIN_RIGHT] == 0 && tag_is(cs, h, BOTH, 2)) e.mr = 40;
    if (tag_is(cs, h, BODY, 1)) {
        if (st->margin_left == CSS_LEN_UNSET && st->pct[CSS_PCT_MARGIN_LEFT] == 0) e.ml = 8;
        if (st->margin_right == CSS_LEN_UNSET && st->pct[CSS_PCT_MARGIN_RIGHT] == 0) e.mr = 8;
    }
    return e;
}

static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32]) {
    double fp;
    int inh, item;
    if (child_computed(cs, h, "display", disp, 32) <= 0) return 0;
    return child_computed_style(cs, h, st, &fp, &inh, &item) == 0;
}

static int block_level(const char *d) {
    return strcmp(d, "block") == 0 || strcmp(d, "list-item") == 0 || strcmp(d, "flow-root") == 0 || strcmp(d, "flex") == 0 || strcmp(d, "grid") == 0;
}

/* The content width and left edge h gives its children, `r` being its border box. */
static void content_of(child_state *cs, dom_node_id h, const css_style *st, const jg_rect *r, int *x, int *y, int *w) {
    cb_edges e = edges_of(cs, h, st, r->lw);
    *x = r->x + e.bl + e.pl;
    *y = r->y + e.bt + e.pt;
    *w = r->lw - e.bl - e.br - e.pl - e.pr;
    if (*w < 0) *w = 0;
}

/* The bottom of the last earlier sibling that was laid out, or `top`. */
static int below_siblings(child_state *cs, dom_node_id parent, dom_node_id h, int top) {
    int seen = 0;
    for (dom_node_id c = dom_tree_sibling_node(cs->idx, h, 1, 1); c != DOM_NODE_NONE && seen < CB_SIBLINGS; c = dom_tree_sibling_node(cs->idx, c, 1, 1), ++seen) {
        const jg_rect *r = jg_find(&cs->geom, c);
        if (r != NULL && (r->flags & JG_OOF) == 0) return r->y + r->h;
    }
    (void)parent;
    return top;
}

/* The margins of flex and grid items are inside their container (Flexbox 1 4.2): they never collapse
 * through it. st is scratch, the container's again when it returns. */
static void hold_item_margins(child_state *cs, dom_node_id h, css_style *st, jg_rect *out) {
    char disp[32];
    int seen = 0, y0 = out->y, y1 = out->y + out->h;
    for (dom_node_id c = dom_first_child(cs->idx, h); c != DOM_NODE_NONE && seen < CB_SIBLINGS; c = dom_next_sibling(cs->idx, c), ++seen) {
        const jg_rect *r = jg_find(&cs->geom, c);
        if (r == NULL || (r->flags & (JG_OOF | JG_MOVED)) != 0 || !style_of(cs, c, st, disp)) continue;
        int top = r->y - px_of(st->margin_top, st->pct[CSS_PCT_MARGIN_TOP], out->w);
        int low = r->y + r->h + px_of(st->margin_bottom, st->pct[CSS_PCT_MARGIN_BOTTOM], out->w);
        if (top < y0) y0 = top;
        if (low > y1) y1 = low;
    }
    out->y = y0;
    out->h = out->lh = y1 - y0;
    (void)style_of(cs, h, st, disp);
}

static int resolve(child_state *cs, dom_node_id h, jg_rect *out, int depth) {
    const jg_rect *own = jg_find(&cs->geom, h);
    if (own != NULL && (own->flags & JG_BOX) != 0) { *out = *own; return 1; }
    int have = own != NULL;
    if (have) *out = *own;
    if (depth >= CB_DEPTH) return have;
    dom_node_id p = dom_parent(cs->idx, h);
    css_style *st = (css_style *)calloc(1, sizeof *st);
    char disp[32], pdisp[32];
    jg_rect pr;
    if (st == NULL || !style_of(cs, h, st, disp) || strcmp(disp, "none") == 0 || strcmp(disp, "contents") == 0) { free(st); return have && st != NULL; }
    int moved = st->float_side > CSS_FLOAT_NONE || st->position > CSS_POS_RELATIVE;
    cb_edges e = { 0 };
    if (p == DOM_NODE_NONE) {                       /* the root element: the page's width */
        if (have) { out->x = 0; out->w = out->lw = cs->geom.doc_w; }
        free(st);
        return have;
    }
    if (strcmp(disp, "table") == 0 && have && !moved) {   /* the spacing around its cells (CSS 2.1 17.6.1) */
        int sp = st->border_collapse == CSS_BCOL_COLLAPSE ? 0 : st->border_spacing == CSS_LEN_UNSET ? 2 : st->border_spacing;
        out->x -= sp; out->y -= sp;
        out->w += 2 * sp; out->h += 2 * sp;
        out->lw = out->w; out->lh = out->h;
    }
    if (have && (strcmp(disp, "flex") == 0 || strcmp(disp, "grid") == 0)) hold_item_margins(cs, h, st, out);
    if (!block_level(disp) || moved) { free(st); return have; }
    if (!style_of(cs, p, st, pdisp) || strcmp(pdisp, "none") == 0) { free(st); return have; }
    int column = strcmp(pdisp, "flex") == 0 && (st->flex_direction == CSS_FD_COLUMN || st->flex_direction == CSS_FD_COLUMN_REVERSE)
              && (st->align_items == CSS_AK_UNSET || st->align_items == CSS_AK_STRETCH);
    int x = 0, y = 0, w = 0;
    int ok = (column || strcmp(pdisp, "block") == 0 || strcmp(pdisp, "list-item") == 0 || strcmp(pdisp, "flow-root") == 0
              || strcmp(pdisp, "inline-block") == 0 || strcmp(pdisp, "table-cell") == 0)
          && resolve(cs, p, &pr, depth + 1);
    if (ok) content_of(cs, p, st, &pr, &x, &y, &w);
    if (ok && style_of(cs, h, st, disp)) {
        e = edges_of(cs, h, st, w);
        int nw = w - e.ml - e.mr;
        if (nw < 0) nw = 0;
        if (!have) {
            memset(out, 0, sizeof *out);
            out->node = h;
            out->y = below_siblings(cs, p, h, y);
        }
        /* text that overflows its block stays its extent, never its width */
        out->x = x + e.ml;
        out->w = out->lw = nw;
        if (!have) { out->ex = out->x; out->ey = out->y; out->ew = nw; }
        have = 1;
    }
    free(st);
    return have;
}

/* jd_rect_fn: h's rect and, in client[2], its padding box (CSSOM View 7: 0 for an inline box). */
int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]) {
    child_state *cs = (child_state *)ctx;
    if (cs == NULL || cs->idx == NULL || cs->geom.n == 0 || !resolve(cs, h, out, 0)) return 0;
    client[0] = out->lw;
    client[1] = out->lh;
    css_style *st = (css_style *)calloc(1, sizeof *st);
    char disp[32];
    if (st != NULL && style_of(cs, h, st, disp)) {
        static const char *const REPL[] = { "img", "canvas", "video", "iframe", "svg", "object", "embed" };
        if (strcmp(disp, "inline") == 0 && !tag_is(cs, h, REPL, 7)) client[0] = client[1] = 0;
        else {
            cb_edges e = edges_of(cs, h, st, 0);
            int bb = st->border_bottom_style > CSS_BST_HIDDEN ? px_of(st->border_bottom_width, 0, 0) : 0;
            client[0] = client[0] > e.bl + e.br ? client[0] - e.bl - e.br : 0;
            client[1] = client[1] > e.bt + bb ? client[1] - e.bt - bb : 0;
        }
    }
    free(st);
    return 1;
}
