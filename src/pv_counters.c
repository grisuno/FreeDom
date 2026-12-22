/*
 * pv_counters -- the document-order pass of page_view (spec/css_counter.md): counters and quotation
 * marks depend on what came before them, so the per-element cascade leaves markers that this pass
 * resolves.
 */
#include "page_view_internal.h"

static const char *pv_cnt_attr(void *ctx, const char *name) {
    pv_cnt_attr_ctx *c = (pv_cnt_attr_ctx *)ctx;
    size_t vl = 0;
    const lxb_char_t *v = lxb_dom_element_get_attribute(c->el, (const lxb_char_t *)name,
                                                        strlen(name), &vl);
    if (v == NULL) return NULL;
    if (vl >= sizeof c->val) vl = sizeof c->val - 1;
    memcpy(c->val, v, vl);
    c->val[vl] = '\0';
    return c->val;
}

/* Replaces `field` (CSS_URL_MAX bytes) by its resolved text when it holds a marker. */
static void pv_cnt_resolve_field(cnt_state *st, lxb_dom_element_t *el, char *field) {
    if (!cnt_is_marker(field)) return;
    char out[CSS_URL_MAX];
    pv_cnt_attr_ctx ctx = { el, { 0 } };
    cnt_resolve(st, field, pv_cnt_attr, &ctx, out, sizeof out);
    memcpy(field, out, sizeof out);
}

/* The marks of `el`'s generated text: its nearest declared `quotes`, the pseudo-element's own first,
 * and for auto the language of its parent (as Firefox: a French <q> in German text is quoted in
 * German). */
static void pv_quotes_for(cnt_state *st, lxb_dom_element_t *el, const char *own,
                          const css_sheet *sheet, pv_style_cache *cache) {
    char q[CNT_QUOTES_MAX];
    memcpy(q, own, sizeof q);
    const lxb_char_t *lang = NULL;
    size_t ll = 0;
    lxb_dom_node_t *self = lxb_dom_interface_node(el);
    for (lxb_dom_node_t *n = self; n != NULL && (q[0] == '\0' || lang == NULL); n = n->parent) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_dom_element_t *e = lxb_dom_interface_element(n);
        if (q[0] == '\0') memcpy(q, cached_element_style_ref(e, sheet, cache)->quotes, sizeof q);
        if (n != self && lang == NULL)
            lang = lxb_dom_element_get_attribute(e, (const lxb_char_t *)"lang", 4, &ll);
    }
    cnt_quotes(st, q, (const char *)lang, ll);
}

/* Element entry: its own counter operations, then its ::before's, then the resolution of
 * the generated text. Returns 0 for display:none (no box, so no counter effects and no
 * descent), 1 otherwise. */
static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
                        pv_style_cache *cache) {
    lxb_dom_element_t *el = lxb_dom_interface_element(n);
    const css_style *cs = cached_element_style_ref(el, sheet, cache);
    if (cs->display == CSS_DISP_NONE) return 0;
    cnt_reset(st, depth, cs->cnt_reset, cs->cnt_reset_n);
    cnt_increment(st, depth, cs->cnt_inc, cs->cnt_inc_n);
    cnt_set(st, depth, cs->cnt_set, cs->cnt_set_n);
    int before = cs->content_before_on, own = cs->content_on;
    char quotes[CNT_QUOTES_MAX] = "";
    if (before) {
        css_style bps = cached_pseudo_style(el, sheet, cache, CSS_PSEUDO_BEFORE);
        if (bps.display == CSS_DISP_NONE) return 1;      /* no box: no counters, no quotes */
        cnt_reset(st, depth + 1, bps.cnt_reset, bps.cnt_reset_n);
        cnt_increment(st, depth + 1, bps.cnt_inc, bps.cnt_inc_n);
        cnt_set(st, depth + 1, bps.cnt_set, bps.cnt_set_n);
        memcpy(quotes, bps.quotes, sizeof quotes);
    }
    if (before || own) {
        /* Re-read the entry: asking for the pseudo style may have grown (and retired)
         * the block the first pointer pointed into. */
        css_style *w = (css_style *)cached_element_style_ref(el, sheet, cache);
        if (!cnt_is_marker(w->content_before_str) && !cnt_is_marker(w->content_str)) return 1;
        pv_quotes_for(st, el, quotes, sheet, cache);
        w = (css_style *)cached_element_style_ref(el, sheet, cache);
        /* content_str mirrors the ::before: resolved twice, it would open its quotes twice. */
        int mirror = strcmp(w->content_str, w->content_before_str) == 0;
        pv_cnt_resolve_field(st, el, w->content_before_str);
        if (mirror) memcpy(w->content_str, w->content_before_str, sizeof w->content_str);
        else pv_cnt_resolve_field(st, el, w->content_str);
    }
    return 1;
}

/* Element exit (its children are done): its ::after. */
static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
                        pv_style_cache *cache) {
    lxb_dom_element_t *el = lxb_dom_interface_element(n);
    const css_style *cs = cached_element_style_ref(el, sheet, cache);
    if (cs->display == CSS_DISP_NONE || !cs->content_after_on) return;
    css_style aps = cached_pseudo_style(el, sheet, cache, CSS_PSEUDO_AFTER);
    if (aps.display == CSS_DISP_NONE) return;
    cnt_reset(st, depth + 1, aps.cnt_reset, aps.cnt_reset_n);
    cnt_increment(st, depth + 1, aps.cnt_inc, aps.cnt_inc_n);
    cnt_set(st, depth + 1, aps.cnt_set, aps.cnt_set_n);
    css_style *w = (css_style *)cached_element_style_ref(el, sheet, cache);
    if (!cnt_is_marker(w->content_after_str)) return;
    pv_quotes_for(st, el, aps.quotes, sheet, cache);
    w = (css_style *)cached_element_style_ref(el, sheet, cache);
    pv_cnt_resolve_field(st, el, w->content_after_str);
}

void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache) {
    if (!css_sheet_uses_counters(sheet)) return;
    cnt_state *st = cnt_state_new();
    if (st == NULL) return;
    int depth = 0;
    int enter = 1;
    lxb_dom_node_t *n = root;
    while (n != NULL) {
        int is_el = (n->type == LXB_DOM_NODE_TYPE_ELEMENT);
        if (enter) {
            int descend = is_el ? pv_cnt_enter(st, n, depth, sheet, cache) : 1;
            if (descend && n->first_child != NULL) { n = n->first_child; ++depth; continue; }
        }
        if (is_el) pv_cnt_exit(st, n, depth, sheet, cache);
        if (n == root) break;
        if (n->next != NULL) { n = n->next; enter = 1; continue; }
        n = n->parent;
        --depth;
        cnt_leave(st, depth + 1);
        enter = 0;
    }
    cnt_state_free(st);
}
