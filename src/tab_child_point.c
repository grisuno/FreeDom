/*
 * tab_child_point -- document.elementsFromPoint over the page's laid-out geometry and its cascade
 * (spec/hit_stack.md). Trusted page only: no other has a geometry table.
 */
#include "tab_internal.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "hit_stack.h"
#include "js_geom.h"

static int by_handle(const void *a, const void *b) {
    dom_node_id x = *(const dom_node_id *)a, y = *(const dom_node_id *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static int has(const dom_node_id *set, size_t n, dom_node_id h) {
    return bsearch(&h, set, n, sizeof *set, by_handle) != NULL;
}

/* The sibling after c (first child of p when c is none) as the flat tree paints them: what a shadow root
 * brings, then the host's own children, which its slots put on top of that. */
static dom_node_id step(const dom_index *ix, dom_node_id p, dom_node_id c) {
    int top = c == DOM_NODE_NONE || dom_is_shadow_top(ix, c);
    dom_node_id n = c == DOM_NODE_NONE ? dom_first_child(ix, p) : dom_next_sibling(ix, c);
    for (int pass = top ? 0 : 1; pass < 2; ++pass, n = dom_first_child(ix, p))
        for (; n != DOM_NODE_NONE; n = dom_next_sibling(ix, n))
            if (dom_is_shadow_top(ix, n) == (pass == 0)) return n;
    return DOM_NODE_NONE;
}

/* The next element of `set` in tree order after cur (which is in the set, as are its ancestors). */
static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur, int32_t *up) {
    dom_node_id c = step(ix, cur, DOM_NODE_NONE);
    *up = 0;
    for (size_t left = JG_MAX_RECTS * 4u; left > 0; --left) {
        for (; c != DOM_NODE_NONE && left > 1; --left, c = step(ix, dom_parent(ix, c), c))
            if (has(set, n, c)) return c;
        dom_node_id up1 = dom_parent(ix, cur);
        if (up1 == DOM_NODE_NONE || !has(set, n, up1)) return DOM_NODE_NONE;
        c = step(ix, up1, cur);
        cur = up1;
        ++*up;
    }
    return DOM_NODE_NONE;
}

static void stack_inputs(child_state *cs, hs_elem *e) {
    css_style st;
    double font_px = 0.0;
    int inherited = -1, item = 0;
    if (child_computed_style(cs, e->node, &st, &font_px, &inherited, &item) != 0) return;
    e->positioned = st.position > CSS_POS_STATIC;
    e->fixed = st.position == CSS_POS_FIXED;
    e->has_z = e->positioned && st.z_index != CSS_LEN_UNSET;
    e->z = e->has_z ? st.z_index : 0;
    e->context = e->fixed || st.position == CSS_POS_STICKY || (st.opacity >= 0 && st.opacity < 100)
              || st.isolation == CSS_ISO_ISOLATE || st.mix_blend_mode > CSS_MB_NORMAL
              || st.transform_tx != CSS_LEN_UNSET || st.transform_sx != CSS_LEN_UNSET
              || st.transform_rotate != CSS_LEN_UNSET || st.filter_blur > 0;
    e->cut = e->boxed && !csh_text_holds(st.clip_shape, e->w, e->h, e->lx, e->ly);
    e->clips = st.overflow_x > CSS_OF_VISIBLE || st.overflow_y > CSS_OF_VISIBLE;
    e->pointer = st.pointer_events == CSS_PE_UNSET ? 0 : (st.pointer_events == CSS_PE_NONE ? -1 : 1);
    const int px[4] = { st.border_radius, st.border_radius_tr, st.border_radius_br, st.border_radius_bl };
    static const int PM[4] = { CSS_PCT_RADIUS_TL, CSS_PCT_RADIUS_TR, CSS_PCT_RADIUS_BR, CSS_PCT_RADIUS_BL };
    for (int k = 0; k < 4; ++k)
        e->radius[k] = (px[k] == CSS_LEN_UNSET ? 0 : px[k]) + st.pct[PM[k]] / 1000.0 * (e->w < e->h ? e->w : e->h);
    e->visible = st.visibility == CSS_VIS_UNSET ? 0 : (st.visibility == CSS_VIS_VISIBLE ? 1 : -1);
}

#define SETTLE_REACH 200     /* px above and below its children a container's item margins may take it */

/* The geometry of an element that has no box of its own is worked out once per layout: a plain block is as
 * wide as its container, not as its text (tab_child_box.c), and a point beside the text is still in it. */
static void settle_blocks(child_state *cs, double py) {
    jg_table *g = &cs->geom;
    for (size_t i = 0; i < g->n; ++i) {
        jg_rect *r = &g->r[i], full;
        int client[2];
        if ((r->flags & (JG_BOX | JG_SETTLED)) != 0 || py < (double)r->y - SETTLE_REACH || py >= (double)r->y + r->h + SETTLE_REACH) continue;
        r->flags |= JG_SETTLED;
        if (child_rect(cs, r->node, &full, client) && full.w >= r->w) { r->x = full.x; r->w = full.w; r->y = full.y; r->h = full.h; }
    }
}

int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap) {
    child_state *cs = (child_state *)ctx;
    const jg_table *g = &cs->geom;
    if (cs->idx == NULL || cap < 2 || !isfinite(x) || !isfinite(y)) return -1;
    if (g->view_w == 0) {        /* asked before the first layout: the canvas, never "nothing is there" */
        int k0 = 0;
        if (x >= 0 && y >= 0 && x < PV_VIEWPORT_W(cs->last_viewport_w) && y < PV_VIEWPORT_H(cs->last_viewport_w)) {
            k0 += dom_get_by_tag(cs->idx, "body", &out[k0], 1) > 0;
            k0 += dom_get_by_tag(cs->idx, "html", &out[k0], 1) > 0;
        }
        return k0 > 0 ? k0 : -1;
    }
    if (!(x >= 0 && y >= 0 && x < g->view_w && y < g->view_h)) return -1;
    double px = x + g->scroll_x, py = y + g->scroll_y;
    settle_blocks(cs, py);
    dom_node_id root = DOM_NODE_NONE;
    (void)dom_get_by_tag(cs->idx, "html", &root, 1);
    dom_node_id *set = (dom_node_id *)calloc(HS_MAX_ELEMS, sizeof *set);
    hs_elem *e = (hs_elem *)calloc(HS_MAX_ELEMS, sizeof *e);
    size_t n = 0, m = 0, k = 0;
    if (set == NULL || e == NULL || root == DOM_NODE_NONE) goto done;
    for (size_t i = 0; i < g->n && n < HS_MAX_ELEMS; ++i) {
        const jg_rect *r = &g->r[i];
        if (px >= r->x && py >= r->y && px < (double)r->x + r->w && py < (double)r->y + r->h) set[n++] = r->node;
    }
    /* close the set over its ancestors: each pass adds the parents of what the last one added */
    for (size_t from = 0, lvl = 0; from < n && lvl < JG_MAX_DEPTH; ++lvl) {
        size_t end = n;
        dom_node_id last = DOM_NODE_NONE;
        for (size_t i = from; i < end && n < HS_MAX_ELEMS; ++i) {
            dom_node_id p = dom_parent(cs->idx, set[i]);
            if (p == DOM_NODE_NONE || p == last) continue;
            last = p;
            int seen = 0;
            for (size_t j = n; j-- > 0 && !seen;) seen = set[j] == p;
            if (!seen) set[n++] = p;
        }
        from = end;
    }
    qsort(set, n, sizeof *set, by_handle);
    int32_t up = 0, at = -1;
    for (dom_node_id c = has(set, n, root) ? root : DOM_NODE_NONE; c != DOM_NODE_NONE && k < HS_MAX_ELEMS;
         c = next_in(cs->idx, set, n, c, &up)) {
        if (k > 0) {                                     /* up steps back from the last element, then a child */
            at = (int32_t)k - 1;
            for (int32_t s = 0; s < up && at >= 0; ++s) at = e[at].parent;
        }
        const jg_rect *r = jg_find(g, c);
        e[k] = (hs_elem){ .node = c, .parent = k > 0 ? at : -1, .boxed = r != NULL };
        if (r != NULL) {
            int flat = (r->flags & JG_MOVED) == 0;
            e[k].w = flat ? r->w : r->lw;
            e[k].h = flat ? r->h : r->lh;
            e[k].boxed = jg_local(r, px, py, &e[k].lx, &e[k].ly);
        }
        stack_inputs(cs, &e[k++]);
    }
    e[0].context = 1;                                    /* the root element's */
    m = hs_pick(e, k, out, cap);
    if (cap > 0 && (m == 0 || out[m - 1] != root)) {     /* the canvas belongs to the root element */
        if (m == cap) --m;
        out[m++] = root;
    }
done:
    free(set);
    free(e);
    return m > 0 ? (int)m : -1;
}
