/*
 * The markup of an inline <svg> as svg_render receives it (spec/svg_render.md, "Author
 * CSS on descendants"). Author CSS reaches EVERY element of the subtree: each
 * descendant's own fill/stroke/stroke-width declarations are written as attributes
 * AFTER its own (CSS beats a presentation attribute; svg_render folds attributes in
 * order and applies style="" last, so an inline style still wins), and a descendant
 * with display:none is not written at all. The root keeps svg_css_paint_attrs (it also
 * carries what the HTML ancestors inherit). Bounded by SV_MAX_INPUT: past it NULL,
 * and the page renders without that graphic (fail closed).
 */
#include "page_view_internal.h"

#include <stdlib.h>
#include <string.h>

typedef struct svm_buf {
    char  *b;
    size_t n, cap;
    int    bad;
} svm_buf;

static void svm_put(svm_buf *o, const char *s, size_t n) {
    if (o->bad) return;
    if (n > SV_MAX_INPUT || o->n > SV_MAX_INPUT - n) { o->bad = 1; return; }
    if (o->n + n + 1 > o->cap) {
        size_t nc = o->cap ? o->cap : 1024;
        while (nc < o->n + n + 1) nc *= 2;
        char *g = (char *)realloc(o->b, nc);
        if (g == NULL) { o->bad = 1; return; }
        o->b = g;
        o->cap = nc;
    }
    memcpy(o->b + o->n, s, n);
    o->n += n;
    o->b[o->n] = '\0';
}

static void svm_puts(svm_buf *o, const char *s) { svm_put(o, s, strlen(s)); }

/* Escapes &, <, > (and " inside an attribute value). */
static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr) {
    size_t run = 0;
    for (size_t i = 0; i < n; ++i) {
        const char *rep = NULL;
        switch (s[i]) {
        case '&': rep = "&amp;"; break;
        case '<': rep = "&lt;"; break;
        case '>': rep = "&gt;"; break;
        case '"': rep = attr ? "&quot;" : NULL; break;
        default: break;
        }
        if (rep == NULL) continue;
        svm_put(o, (const char *)s + run, i - run);
        svm_puts(o, rep);
        run = i + 1;
    }
    svm_put(o, (const char *)s + run, n - run);
}

static void svm_paint(svm_buf *o, const char *name, int v) {
    char t[40];
    if (v == CSS_SVG_PAINT_NONE)      snprintf(t, sizeof t, " %s=\"none\"", name);
    else if (v == CC_COLOR_CURRENT)   snprintf(t, sizeof t, " %s=\"currentColor\"", name);
    else if (v >= 0)                  snprintf(t, sizeof t, " %s=\"#%06x\"", name, (unsigned)v & 0xffffffu);
    else return;
    svm_puts(o, t);
}

static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,
                     const css_sheet *sheet, pv_style_cache *cache) {
    if (o->bad) return;
    if (depth > PV_SVG_MARKUP_DEPTH) { o->bad = 1; return; }
    if (n->type == LXB_DOM_NODE_TYPE_TEXT) {
        const lxb_dom_character_data_t *cd = lxb_dom_interface_character_data((lxb_dom_node_t *)n);
        svm_escaped(o, cd->data.data, cd->data.length, 0);
        return;
    }
    if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) return;   /* comments, PIs: not geometry */
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    const css_style *cs = (sheet != NULL && !root) ? cached_element_style_ref(el, sheet, cache) : NULL;
    if (cs != NULL && cs->display == CSS_DISP_NONE) return;
    size_t nl = 0;
    const lxb_char_t *name = lxb_dom_element_local_name(el, &nl);
    if (name == NULL || nl == 0) return;
    svm_puts(o, "<");
    svm_put(o, (const char *)name, nl);
    for (lxb_dom_attr_t *at = lxb_dom_element_first_attribute(el); at != NULL;
         at = lxb_dom_element_next_attribute(at)) {
        size_t al = 0, vl = 0;
        const lxb_char_t *an = lxb_dom_attr_local_name(at, &al);
        if (an == NULL || al == 0) continue;
        const lxb_char_t *av = lxb_dom_attr_value(at, &vl);
        svm_puts(o, " ");
        svm_put(o, (const char *)an, al);
        svm_puts(o, "=\"");
        if (av != NULL) svm_escaped(o, av, vl, 1);
        svm_puts(o, "\"");
    }
    if (cs != NULL) {
        svm_paint(o, "fill", cs->svg_fill);
        svm_paint(o, "stroke", cs->svg_stroke);
        if (cs->svg_stroke_w >= 0) {
            char t[48];
            snprintf(t, sizeof t, " stroke-width=\"%d.%02d\"", cs->svg_stroke_w / 100,
                     cs->svg_stroke_w % 100);
            svm_puts(o, t);
        }
    }
    svm_puts(o, ">");
    for (const lxb_dom_node_t *c = n->first_child; c != NULL && !o->bad; c = c->next)
        svm_node(o, c, 0, depth + 1, sheet, cache);
    svm_puts(o, "</");
    svm_put(o, (const char *)name, nl);
    svm_puts(o, ">");
}

char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,
                    size_t *out_len) {
    if (out_len != NULL) *out_len = 0;
    if (n == NULL) return NULL;
    svm_buf o = { NULL, 0, 0, 0 };
    svm_node(&o, n, 1, 0, sheet, cache);
    if (o.bad || o.b == NULL || o.n == 0) { free(o.b); return NULL; }
    if (out_len != NULL) *out_len = o.n;
    return o.b;
}
