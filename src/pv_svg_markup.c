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

#define SVM_MAX_DEFS 16

static void svm_paint(svm_buf *o, const char *name, int v) {
    char t[40];
    if (v == CSS_SVG_PAINT_NONE)      snprintf(t, sizeof t, " %s=\"none\"", name);
    else if (v == CC_COLOR_CURRENT)   snprintf(t, sizeof t, " %s=\"currentColor\"", name);
    else if (v >= 0)                  snprintf(t, sizeof t, " %s=\"#%06x\"", name, (unsigned)v & 0xffffffu);
    else return;
    svm_puts(o, t);
}

static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,
                             pv_style_cache *cache);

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
        if (cs->opacity >= 0 && cs->opacity < 100) {
            char t[32];
            snprintf(t, sizeof t, " opacity=\"0.%02d\"", cs->opacity);
            svm_puts(o, t);
        }
    }
    svm_puts(o, ">");
    for (const lxb_dom_node_t *c = n->first_child; c != NULL && !o->bad; c = c->next)
        svm_node(o, c, 0, depth + 1, sheet, cache);
    if (root) svm_foreign_defs(o, n, sheet, cache);
    svm_puts(o, "</");
    svm_put(o, (const char *)name, nl);
    svm_puts(o, ">");
}

/* The local id a <use>/gradient href names, or NULL. */
static const lxb_char_t *svm_href_id(lxb_dom_element_t *el, size_t *n) {
    static const char *const names[] = { "href", "xlink:href" };
    for (size_t i = 0; i < sizeof names / sizeof *names; ++i) {
        const lxb_char_t *v = lxb_dom_element_get_attribute(el, (const lxb_char_t *)names[i],
                                                            strlen(names[i]), n);
        if (v != NULL && *n > 1 && v[0] == '#') { --*n; return v + 1; }
    }
    return NULL;
}

static const lxb_dom_node_t *svm_next(const lxb_dom_node_t *n, const lxb_dom_node_t *root) {
    if (n->first_child != NULL) return n->first_child;
    while (n != root && n->next == NULL) n = n->parent;
    return (n == root || n == NULL) ? NULL : n->next;
}

static const lxb_dom_node_t *svm_by_id(const lxb_dom_node_t *root, const lxb_char_t *id, size_t n) {
    for (const lxb_dom_node_t *p = root; p != NULL; p = svm_next(p, root)) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        size_t vl = 0;
        const lxb_char_t *v = lxb_dom_element_id(lxb_dom_interface_element((lxb_dom_node_t *)p), &vl);
        if (v != NULL && vl == n && memcmp(v, id, n) == 0) return p;
    }
    return NULL;
}

/* A <use> often names a symbol of ANOTHER <svg> of the page (an icon sprite): those targets travel
 * with the markup inside a <defs>, where svg_render finds them by id. What a target uses in turn is
 * followed too, up to SVM_MAX_DEFS targets. */
static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,
                             pv_style_cache *cache) {
    const lxb_dom_node_t *todo[SVM_MAX_DEFS + 1], *top = svg;
    size_t n = 0;
    while (top->parent != NULL) top = top->parent;
    todo[n++] = svg;
    for (size_t k = 0; k < n; ++k) {
        for (const lxb_dom_node_t *p = todo[k]; p != NULL && n <= SVM_MAX_DEFS; p = svm_next(p, todo[k])) {
            if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
            size_t il = 0;
            const lxb_char_t *id = svm_href_id(lxb_dom_interface_element((lxb_dom_node_t *)p), &il);
            if (id == NULL || svm_by_id(svg, id, il) != NULL) continue;
            const lxb_dom_node_t *t = svm_by_id(top, id, il);
            size_t seen = 0;
            while (t != NULL && seen < n && todo[seen] != t) ++seen;
            if (t != NULL && seen == n) todo[n++] = t;
        }
    }
    if (n == 1) return;
    svm_puts(o, "<defs>");
    for (size_t k = 1; k < n; ++k) svm_node(o, todo[k], 0, 1, sheet, cache);
    svm_puts(o, "</defs>");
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
