/*
 * pv_generated — the ::before / ::after of an element that has children but no text node of its own to
 * carry them (`<a><span>Read</span></a>`): the ::before goes out where the walk enters the element, the
 * ::after where it leaves it. spec/page_view.md "Cajas generadas".
 */
#include "page_view_internal.h"

#include <stdlib.h>
#include <string.h>

/* Elements waiting for their ::after at once: the depth of the tree, bounded. */
#define PV_GEN_DEPTH_MAX ((size_t)4096)

int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block) {
    int opens = (oof && !o->in);
    if (opens) { o->pending = *pending_break; o->block = *prev_block; }
    else if (!oof && o->in) { *pending_break = o->pending; *prev_block = o->block; }
    o->in = oof;
    return opens;
}

void float_line_flag(oof_line *o, pv_view *v) {
    if (o->mark != 0 && o->mark <= v->count) v->runs[o->mark - 1].br_line |= PV_BR_FLOAT;
    o->mark = 0;
}

void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet,
                     pv_style_cache *cache, int *pending_break, const lxb_dom_node_t **prev_block) {
    float_line_flag(o, v);
    if (o->in) return;
    if (o->aside != NULL) {
        for (const lxb_dom_node_t *p = n; p != NULL; p = p->parent)
            if (p == o->aside) return;
        o->aside = NULL;
        *prev_block = o->aside_block;
        *pending_break = 0;
    }
    if (*pending_break || *prev_block == NULL || v->count == 0) return;
    const lxb_dom_node_t *fl = NULL;
    for (const lxb_dom_node_t *p = n; p != NULL && p != *prev_block; p = p->parent) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)p), sheet, cache);
        if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED) return;
        int breaks = causes_block_break(node_tag(p), cs->display);
        if (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) fl = breaks ? p : NULL;
        else if (breaks) fl = NULL;         /* a block between the float and the line */
        if (p->parent == NULL) return;
        if (p->parent == *prev_block && fl != NULL) {
            o->aside = fl;
            o->aside_block = *prev_block;
            o->mark = v->count + 1;
        }
    }
}

static int blank(const char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' || *s == '\f') ++s;
    return *s == '\0';
}

static int inside(const lxb_dom_node_t *n, const lxb_dom_node_t *anc) {
    for (; n != NULL; n = n->parent)
        if (n == anc) return 1;
    return 0;
}

/* A block of no height that paints nothing, like every clearfix (0 is stored as 1). */
static int takes_no_space(const css_style *ps) {
    if (pseudo_is_oof(ps) || (!pseudo_is_block(ps) && !clears_floats(ps))) return 0;
    int edges = ps->pad_top > 0 || ps->pad_bottom > 0 || ps->border_top_width > 0 || ps->border_bottom_width > 0
             || ps->margin_top > 0 || ps->margin_bottom > 0 || ps->pct[CSS_PCT_PAD_TOP] > 0
             || ps->pct[CSS_PCT_PAD_BOTTOM] > 0;
    return !edges && ps->height <= 1 && ps->min_height <= 1 && ps->background < 0
        && ps->bg_image_url[0] == '\0' && ps->box_shadow_color == -1;
}

static pv_status emit(pv_gen *g, lxb_dom_node_t *host, int which) {
    const css_style *hs = cached_element_style_ref(lxb_dom_interface_element(host), g->sheet, g->cache);
    int after = which == CSS_PSEUDO_AFTER, seen = 0;
    const void *key = pseudo_key(host, which);
    if (!(after ? hs->content_after_on : hs->content_before_on)) return PV_OK;
    if (after && pv_ptrmap_get(g->after_emitted, host, &seen)) return PV_OK;
    if (pv_ptrmap_get(g->memo, key, &seen) && (!after || seen == -2)) return PV_OK;
    const char *src = after ? hs->content_after_str : hs->content_str;
    char *text = dup_n(src, strlen(src));
    if (text == NULL) return PV_ERR_OOM;
    css_style ps = cached_pseudo_style(lxb_dom_interface_element(host), g->sheet, g->cache, which);

    if (blank(text)) text[0] = '\0';               /* a line of white space does not exist */

    /* What a text node there would get: container, item, box and text style. */
    lxb_dom_node_t slot;
    memset(&slot, 0, sizeof slot);
    slot.type = LXB_DOM_NODE_TYPE_TEXT;
    slot.parent = host;
    if (after) slot.prev = host->last_child;
    else slot.next = host->first_child;
    const char *href = NULL;
    size_t href_len = 0;
    const lxb_dom_node_t *block = NULL, *li = NULL;
    int heading = 0, fg = -1, bg = -1, bold = 0, italic = 0, align = 0, fs = 0, fs_abs = 0, lh = 0, deco = -1;
    int depth = 0, ordered = 0, bdeco = -1;
    pv_cont_info cont;
    pv_box_info box;
    pv_text_ext ext;
    resolve_context(&slot, g->base, g->sheet, &href, &href_len, &block, &heading, &fg, &bg, &bold, &italic,
                    &align, &fs, &fs_abs, &lh, &deco, &li, &depth, &ordered, g->reg, &cont, &box, &ext,
                    g->box_reg, g->float_reg, &bdeco, g->cache, g->flowreg);

    int item = cont.id >= 0 && (cont.item == NULL || cont.item == &slot), id = -1;
    /* An item of its host is blockified, also in the column that the block flow lays out. */
    if ((item || pv_generates_items(hs)) &&
        (ps.display == CSS_DISP_UNSET || ps.display == CSS_DISP_INLINE || (item && ps.display == CSS_DISP_TABLE)))
        ps.display = CSS_DISP_BLOCK;
    if (item) {
        cont.grow = ps.flex_grow;
        cont.shrink = ps.flex_shrink;
        cont.basis = ps.flex_basis;
        cont.order = ps.order;
        cont.align_self = ps.align_self;
        cont.justify_self = ps.justify_self;
    }
    int oof = pseudo_is_oof(&ps), blk = pseudo_is_block(&ps);
    double px = pv_cached_font_px(g->cache, host);
    int written = text[0] != '\0' && ps.visibility != CSS_VIS_HIDDEN;
    if (ps.display != CSS_DISP_NONE && (item || pv_generates_items(hs) || written || !takes_no_space(&ps))) {
        /* An item is one however empty: it holds its place among the gaps (Flexbox 4). One with a height
         * or a visibility of its own holds it in its own box. */
        if (pseudo_generates_box(&ps) || (item && !oof && text[0] == '\0') ||
            (blk && (ps.height > 0 || ps.visibility == CSS_VIS_HIDDEN)))
            id = pseudo_box_reg(g->box_reg, host, which, &ps, bdeco, px);
        else if (text[0] != '\0' && pseudo_inline_box(&ps))
            id = pseudo_inline_reg(g->box_reg, host, which, &ps, bdeco, px);
    }
    /* A clearfix, or text that only separates: nothing to show, and never a line of its own. */
    int shown = ps.display != CSS_DISP_NONE && (id >= 0 || (text[0] != '\0' && !clears_floats(&ps)));
    if (!after || !shown) pv_ptrmap_put(g->memo, key, -2);
    if (!shown) {
        free(text);
        return PV_OK;
    }
    if (after) pv_ptrmap_put(g->after_emitted, host, 1);

    int host_oof = subtree_is_oof(host, g->sheet, g->cache), brk = 0;
    if (!oof) {
        int opens = oof_line_step(g->oofl, host_oof, g->pending_break, g->prev_block);
        float_line_step(g->oofl, g->v, host, g->sheet, g->cache, g->pending_break, g->prev_block);
        brk = (blk || *g->pending_break || block != *g->prev_block) && !opens;
        *g->pending_break = blk;
        *g->prev_block = block;
    }
    char *to = (href != NULL && href_len > 0 && !blank(text)) ? dup_n(href, href_len) : NULL;
    pv_status st = pv_append(g->v, to != NULL ? PV_LINK : PV_TEXT, heading, brk, text, to);
    free(to);
    free(text);
    if (st != PV_OK) return st;
    pv_set_node_id(g->v, pv_node_map_id(g->ids, host));
    pv_set_oof(g->v, oof || host_oof);
    pseudo_text_style(&ps, pv_inherited_color(host, g->sheet, g->cache), bold, italic, &fg, &bold, &italic);
    if (fg >= 0) pv_set_color(g->v, fg);
    pv_set_emphasis(g->v, bold, italic);
    if (id < 0) {
        pv_set_bgcolor(g->v, bg);
        if (bg >= 0) g->v->runs[g->v->count - 1].bg_inline = bg_from_inline(host, block, g->sheet, g->cache);
    }
    pv_set_indent(g->v, depth);
    pv_set_text_style(g->v, align, fs, fs_abs, lh, deco);
    annotate_flow_run(g->v, g->reg, g->items, &cont, &box);
    if (item && (size_t)cont.id < PV_MAX_CONTAINERS) g->items->node[cont.id] = NULL;   /* slot dies here */
    pseudo_text_ext(&ext, &ps);
    pv_set_text_ext(g->v, &ext);
    pv_set_block_id(g->v, id >= 0 ? id : bdeco);
    return PV_OK;
}

pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host) {
    const css_style *own = cached_element_style_ref(lxb_dom_interface_element(host), g->sheet, g->cache);
    if (own->content_before_on && !pv_generates_items(own)) {
        const css_style ps = cached_pseudo_style(lxb_dom_interface_element(host), g->sheet, g->cache, CSS_PSEUDO_BEFORE);
        if (clears_floats(&ps) && !pseudo_is_oof(&ps) && (pseudo_is_block(&ps) || ps.display == CSS_DISP_TABLE))
            pv_clear_gap_before(g->gap, g->v, host, ps.clear);
    }
    const lxb_dom_node_t *c = host->first_child;
    while (c != NULL && c->type != LXB_DOM_NODE_TYPE_TEXT && c->type != LXB_DOM_NODE_TYPE_ELEMENT) c = c->next;
    if (c == NULL) return PV_OK;
    const css_style *hs = cached_element_style_ref(lxb_dom_interface_element(host), g->sheet, g->cache);
    if (hs->content_after_on && g->n < PV_GEN_DEPTH_MAX) {
        if (g->n == g->cap) {
            size_t nc = g->cap ? g->cap * 2 : 16;
            lxb_dom_node_t **h = realloc(g->host, nc * sizeof *h);
            if (h == NULL) return PV_ERR_OOM;
            g->host = h;
            g->cap = nc;
        }
        g->host[g->n++] = host;
    }
    /* A leading text node, blank or not, carries the ::before itself, unless the two are different
     * items of a flex or grid container (Flexbox 4). */
    return c->type == LXB_DOM_NODE_TYPE_ELEMENT || pv_generates_items(hs) ? emit(g, host, CSS_PSEUDO_BEFORE) : PV_OK;
}

pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within) {
    while (g->n > 0) {
        lxb_dom_node_t *h = g->host[g->n - 1];
        if (inside(next, h) || (within != NULL && !inside(h, within))) break;
        --g->n;
        pv_status st = emit(g, h, CSS_PSEUDO_AFTER);
        if (st != PV_OK) return st;
    }
    return PV_OK;
}
