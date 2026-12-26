/*
 * pv_style — per-element style in the builder: pseudo-elements, the style cache,
 * inheritance walks and container ancestry.
 */

#define _POSIX_C_SOURCE 200809L

#include <math.h>
#include "flat_tree.h"
#include "page_view_internal.h"


int pseudo_is_oof(const css_style *ps) {
    return ps->position == CSS_POS_ABSOLUTE || ps->position == CSS_POS_FIXED;
}

/* A plain inline ::before/::after WITH TEXT that paints a background of its own (the run carries
 * its element's) or whose margin/padding/border moves that text (the
 * `margin-right:1ex` after a MediaWiki section number): an inline box of its own, the
 * one a `display:inline` element with the same style gets. Without text there is
 * nothing in the line to carry it, so the textless paths keep pseudo_generates_box. */
int pseudo_inline_box(const css_style *ps) {
    return (ps->display == CSS_DISP_UNSET || ps->display == CSS_DISP_INLINE)
        && !pseudo_is_oof(ps) && ps->float_side != CSS_FLOAT_LEFT
        && ps->float_side != CSS_FLOAT_RIGHT
        && (css_inline_boxdeco(ps) || ps->background >= 0);
}

/* The text style of a generated run: the pseudo's own declared colour, weight and
 * slant over what it inherits from its element (CSS 2.1 12.1: the pseudo-element
 * inherits from its element like a child would). The run used to take the ELEMENT's
 * declared values, so a ::before was neither its own colour nor the heading's weight. */
void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold,
                              int ctx_italic, int *color, int *bold, int *italic) {
    *color = ps->color >= 0 ? ps->color : ctx_color;
    *bold = ps->bold >= 0 ? (ps->bold > 0) : (ctx_bold > 0);
    *italic = ps->italic >= 0 ? (ps->italic > 0) : (ctx_italic > 0);
}

void pseudo_text_ext(pv_text_ext *e, const css_style *ps) {
    if (ps->font_family != CSS_FF_UNSET || ps->fontface != 0u || ps->font_list[0] != '\0') {
        e->font_family = ps->font_family != CSS_FF_UNSET ? ps->font_family : 0;
        e->fontface = ps->fontface;
        memcpy(e->font_list, ps->font_list, sizeof e->font_list);
        e->family_locked = 1;
    }
    if (ps->bold != -1) e->weight = ps->weight > 0 ? ps->weight : CSS_WEIGHT_NORMAL;
}

int pseudo_is_block(const css_style *ps) {
    return ps->display == CSS_DISP_BLOCK || ps->display == CSS_DISP_FLEX
        || ps->display == CSS_DISP_GRID || ps->display == CSS_DISP_LIST_ITEM;
}

/* The tagged registry key of el's generated box (see pseudo_box_reg). */
const void *pseudo_key(const lxb_dom_node_t *el, int which) {
    return (const void *)((uintptr_t)el | (uintptr_t)which);
}

static size_t pv_ptr_hash(const void *p) {
    uintptr_t x = (uintptr_t)p;
    x ^= x >> 17;
    x *= (uintptr_t)0x9E3779B97F4A7C15ull;
    x ^= x >> 29;
    return (size_t)x;
}

static void pv_cache_reindex(pv_style_cache *c) {
    if (c->hidx == NULL) return;
    memset(c->hidx, 0, c->hcap * sizeof *c->hidx);
    for (size_t k = 0; k < c->count; ++k) {
        size_t h = pv_ptr_hash(c->node[k]) & (c->hcap - 1);
        while (c->hidx[h] != 0) h = (h + 1) & (c->hcap - 1);
        c->hidx[h] = k + 1;
    }
}

int pv_style_cache_init(pv_style_cache *c) {
    memset(c, 0, sizeof *c);
    c->cap = 64;
    c->hcap = 128;
    c->node = (const lxb_dom_node_t **)calloc(c->cap, sizeof *c->node);
    c->style = (css_style *)calloc(c->cap, sizeof *c->style);
    c->font_size = (double *)calloc(c->cap, sizeof *c->font_size);
    c->vars = (const cvr_chain **)calloc(c->cap, sizeof *c->vars);
    c->def_h = (pv_def_h *)calloc(c->cap, sizeof *c->def_h);
    c->hidx = (size_t *)calloc(c->hcap, sizeof *c->hidx);
    c->path = cch_path_new();   /* NULL on OOM: every resolution takes the uncached route */
    if (c->node == NULL || c->style == NULL || c->font_size == NULL || c->vars == NULL ||
        c->def_h == NULL || c->hidx == NULL) {
        free(c->node); free(c->style); free(c->font_size); free(c->vars); free(c->def_h);
        free(c->hidx);
        cch_path_free(c->path);
        memset(c, 0, sizeof *c);
        return -1;
    }
    return 0;
}

void pv_style_cache_free(pv_style_cache *c) {
    for (size_t k = 0; k < c->nretired; ++k) free(c->retired[k]);
    free(c->node); free(c->style); free(c->font_size); free(c->vars); free(c->def_h);
    free(c->hidx);
    cch_path_free(c->path);
    for (size_t k = 0; k < c->nvn; ++k) {
        cvr_free(&c->vn[k]->own);
        free(c->vn[k]);
    }
    free(c->vn);
    pv_ptrmap_free(&c->flowcol);
    pv_ptrmap_free(&c->hidden);
    for (size_t k = 0; k < c->ncqn; ++k) free(c->cqn[k]);
    free(c->cqn);
    memset(c, 0, sizeof *c);
}

/* Sizes an EMPTY cache for n elements up front. Growing it one doubling at a time copied the
 * whole 7 KB-per-element style array each time and kept every old block alive (the pointers
 * handed out stay valid); the document's element count is known before the first resolution.
 * The arrays are calloc'd, so untouched capacity costs address space, not memory. On any
 * failure the cache is left as it was and simply grows on demand. */
void pv_style_cache_reserve(pv_style_cache *c, size_t n) {
    if (c->hidx == NULL || c->count != 0 || n <= c->cap) return;
    if (n > PV_STYLE_RESERVE_MAX) n = PV_STYLE_RESERVE_MAX;
    size_t hc = 128;
    while (hc < n * 2) hc *= 2;
    const lxb_dom_node_t **nn = (const lxb_dom_node_t **)calloc(n, sizeof *nn);
    css_style *ns = (css_style *)calloc(n, sizeof *ns);
    double *nf = (double *)calloc(n, sizeof *nf);
    const cvr_chain **nv = (const cvr_chain **)calloc(n, sizeof *nv);
    pv_def_h *nd = (pv_def_h *)calloc(n, sizeof *nd);
    size_t *nh = (size_t *)calloc(hc, sizeof *nh);
    if (nn == NULL || ns == NULL || nf == NULL || nv == NULL || nd == NULL || nh == NULL) {
        free(nn); free(ns); free(nf); free(nv); free(nd); free(nh);
        return;
    }
    free(c->node); free(c->style); free(c->font_size); free(c->vars); free(c->def_h); free(c->hidx);
    c->node = nn; c->style = ns; c->font_size = nf; c->vars = nv; c->def_h = nd; c->hidx = nh;
    c->cap = n;
    c->hcap = hc;
}

/* cch_element_style(el, sheet), memoized in *cache. A NULL cache (OOM at init,
 * or a caller that opts out) simply calls through uncached -- never a hard
 * failure, matching every other degrade-on-OOM path in this module. */
/* Index of `node` in the cache, or -1. */
static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node) {
    if (cache == NULL || cache->hidx == NULL || cache->count == 0) return -1;
    size_t h = pv_ptr_hash(node) & (cache->hcap - 1);
    while (cache->hidx[h] != 0) {
        size_t k = cache->hidx[h] - 1;
        if (cache->node[k] == node) return (long)k;
        h = (h + 1) & (cache->hcap - 1);
    }
    return -1;
}

css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node) {
    long h = pv_cache_find(cache, node);
    return (h >= 0) ? &cache->style[h] : NULL;
}

/* The COMPUTED font-size memoized for `node`, or 0 when it is not in the cache
 * (no cache, or the element's style was never resolved). Every caller that needs
 * it has already gone through cached_element_style for the same node, so this is
 * a lookup, never a second cascade. */
double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node) {
    long h = pv_cache_find(cache, node);
    return (h >= 0) ? cache->font_size[h] : 0.0;
}

int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node) {
    long h = pv_cache_find(cache, node);
    return (h >= 0) ? cache->def_h[h].line_scale : 0;
}

static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                         const css_style *cs, double font_size, const cvr_chain *vars,
                         pv_def_h def_h) {
    if (cache == NULL || cache->hidx == NULL) return;
    if (cache->count == cache->cap) {
        size_t ncap = cache->cap * 2;
        const lxb_dom_node_t **nn =
            (const lxb_dom_node_t **)realloc(cache->node, ncap * sizeof *nn);
        if (nn != NULL) cache->node = nn;
        css_style *ns = NULL;
        if (cache->nretired < PV_STYLE_RETIRE_MAX)
            ns = (css_style *)malloc(ncap * sizeof *ns);
        if (ns != NULL) {
            memcpy(ns, cache->style, cache->count * sizeof *ns);
            cache->retired[cache->nretired++] = cache->style;   /* old pointers stay valid */
            cache->style = ns;
        }
        double *nf = (double *)realloc(cache->font_size, ncap * sizeof *nf);
        if (nf != NULL) cache->font_size = nf;
        const cvr_chain **nv = (const cvr_chain **)realloc(cache->vars, ncap * sizeof *nv);
        if (nv != NULL) cache->vars = nv;
        pv_def_h *nd = (pv_def_h *)realloc(cache->def_h, ncap * sizeof *nd);
        if (nd != NULL) cache->def_h = nd;
        if (nn != NULL && ns != NULL && nf != NULL && nv != NULL && nd != NULL)
            cache->cap = ncap;
    }
    if (cache->count >= cache->cap) return;
    /* Keep the index at most half full. */
    if ((cache->count + 1) * 2 > cache->hcap) {
        size_t nh = cache->hcap * 2;
        size_t *g = (size_t *)calloc(nh, sizeof *g);
        if (g == NULL) return;
        free(cache->hidx);
        cache->hidx = g;
        cache->hcap = nh;
        pv_cache_reindex(cache);
    }
    size_t k = cache->count++;
    cache->node[k] = node;
    cache->style[k] = *cs;
    cache->font_size[k] = font_size;
    cache->vars[k] = vars;
    cache->def_h[k] = def_h;
    size_t h = pv_ptr_hash(node) & (cache->hcap - 1);
    while (cache->hidx[h] != 0) h = (h + 1) & (cache->hcap - 1);
    cache->hidx[h] = k + 1;
}

/* Takes ownership of *own (left zeroed) as a new chain node over `parent`.
 * Returns the node's chain, or `parent` when there is nothing to add or on OOM. */
static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                                    const cvr_chain *parent) {
    if (cache == NULL || cvr_count(own) == 0) { cvr_free(own); return parent; }
    if (cache->nvn == cache->vncap) {
        size_t nc = cache->vncap ? cache->vncap * 2 : 64;
        pv_var_node **g = (pv_var_node **)realloc(cache->vn, nc * sizeof *g);
        if (g == NULL) { cvr_free(own); return parent; }
        cache->vn = g;
        cache->vncap = nc;
    }
    pv_var_node *n = (pv_var_node *)calloc(1, sizeof *n);
    if (n == NULL) { cvr_free(own); return parent; }
    n->own = *own;
    memset(own, 0, sizeof *own);
    n->chain.own = &n->own;
    n->chain.parent = parent;
    cache->vn[cache->nvn++] = n;
    return &n->chain;
}

/* The scope an element's children see: `parent` unless the element is itself a query
 * container, in which case a new chain node carrying its names, type and content width
 * (the laid-out border box minus its horizontal padding and border; -1 = unknown). */
static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
                                       const css_style *cs, const cmq_container *parent) {
    if (cache == NULL || !cache->cq_on || cs->container_type == CMQ_CT_NORMAL) return parent;
    if (cache->ncqn >= PV_CQ_NODES_MAX) return parent;
    if (cache->ncqn == cache->cqncap) {
        size_t nc = cache->cqncap ? cache->cqncap * 2 : 16;
        cmq_container **g = (cmq_container **)realloc(cache->cqn, nc * sizeof *g);
        if (g == NULL) return parent;
        cache->cqn = g;
        cache->cqncap = nc;
    }
    cmq_container *n = (cmq_container *)calloc(1, sizeof *n);
    if (n == NULL) return parent;
    for (int k = 0; k < CMQ_CONTAINER_NAMES; ++k) n->names[k] = cs->container_names[k];
    n->type = cs->container_type;
    n->width_px = -1;
    n->parent = parent;
    pv_cq_src *src = cache->cq_src;
    if (src != NULL && src->width != NULL && cache->cq_nodes != NULL) {
        dom_node_id id = pv_node_map_id(cache->cq_nodes, node);
        int edges = 0;
        if (cs->pad_left > 0) edges += cs->pad_left;
        if (cs->pad_right > 0) edges += cs->pad_right;
        if (cs->border_left_width > 0) edges += cs->border_left_width;
        if (cs->border_right_width > 0) edges += cs->border_right_width;
        int bw = (id != DOM_NODE_NONE) ? src->width(src->ctx, id) : -1;
        if (bw >= 0) n->width_px = (bw > edges) ? bw - edges : 0;
        if (id != DOM_NODE_NONE && src->n < PV_CQ_MAX) {
            src->node[src->n] = id;
            src->edges[src->n] = edges;
            src->used[src->n] = n->width_px;
            ++src->n;
        }
    }
    cache->cqn[cache->ncqn++] = n;
    return n;
}

/* The nearest ancestor that is an element, or NULL at the root. */
lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el) {
    lxb_dom_node_t *p = ((lxb_dom_node_t *)el)->parent;
    if (p == NULL || p->type != LXB_DOM_NODE_TYPE_ELEMENT) return NULL;
    return lxb_dom_interface_element(p);
}

/* Attribute getter for pres_hints over a Lexbor element. */
static const char *pv_hint_attr(void *ctx, const char *name, size_t *len) {
    const lxb_char_t *v = lxb_dom_element_get_attribute((lxb_dom_element_t *)ctx,
                                                       (const lxb_char_t *)name, strlen(name), len);
    if (v == NULL && lxb_dom_element_has_attribute((lxb_dom_element_t *)ctx, (const lxb_char_t *)name,
                                                   strlen(name))) {
        *len = 0;
        return "";      /* `<td nowrap>`: present, with no value */
    }
    return (const char *)v;
}

/* Whether an ancestor of el centres its block children: <center>, or align=center on a
 * block (HTML 15.3.3). Only asked for tables. Bounded walk. */
static int pv_centered_by_ancestor(lxb_dom_element_t *el) {
    lxb_dom_element_t *p = pv_parent_element(el);
    for (int hop = 0; p != NULL && hop < PV_FONT_CHAIN_MAX; ++hop, p = pv_parent_element(p)) {
        lxb_tag_id_t t = lxb_dom_element_tag_id(p);
        if (t == LXB_TAG_CENTER) return 1;
        size_t al = 0;
        const lxb_char_t *av = lxb_dom_element_get_attribute(p, (const lxb_char_t *)"align", 5, &al);
        if (av != NULL)
            return al == 6 && (av[0] == 'c' || av[0] == 'C') && t != LXB_TAG_TABLE;
    }
    return 0;
}

/* The <table> a cell belongs to: the nearest table ancestor (bounded walk), or NULL. */
static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el) {
    lxb_dom_element_t *p = pv_parent_element(el);
    for (int hop = 0; p != NULL && hop < PV_FONT_CHAIN_MAX; ++hop, p = pv_parent_element(p))
        if (lxb_dom_element_tag_id(p) == LXB_TAG_TABLE) return p;
    return NULL;
}

static bx_table_role table_role(const lxb_dom_node_t *n, const css_style *cs) {
    size_t tl = 0;
    const lxb_char_t *tn = lxb_dom_element_local_name(lxb_dom_interface_element((lxb_dom_node_t *)n), &tl);
    char tag[8];
    if (tn == NULL || tl >= sizeof tag) tl = 0;
    if (tl > 0) memcpy(tag, tn, tl);
    tag[tl] = '\0';
    return bx_table_role_of(tag, cs->display);
}

/* The colour top at at% over the colour under at au%; *a is what the two cover together. */
static int color_over(int top, int at, int under, int au, int *a) {
    int below = au * (100 - at), sum = at * 100 + below, rgb = 0;
    *a = (sum + 50) / 100;
    if (sum <= 0) return under;
    for (int sh = 16; sh >= 0; sh -= 8)
        rgb |= ((((top >> sh) & 0xFF) * at * 100 + ((under >> sh) & 0xFF) * below + sum / 2) / sum) << sh;
    return rgb;
}

/* The backgrounds of a cell's row and row group are painted under it, inside its edges and not between
 * the cells (CSS 2.1 17.5.1), whether it holds something or not. */
static void settle_cell_bg(const lxb_dom_node_t *cell, css_style *cs, const pv_style_cache *cache) {
    if (cache == NULL || cs->background == CC_COLOR_CURRENT || table_role(cell, cs) != BX_TROLE_CELL) return;
    const lxb_dom_node_t *p = ft_logical_parent((lxb_dom_node_t *)cell);
    for (int hop = 0; hop < 2 && p != NULL && p->type == LXB_DOM_NODE_TYPE_ELEMENT;
         ++hop, p = ft_logical_parent((lxb_dom_node_t *)p)) {
        long h = pv_cache_find(cache, p);
        if (h < 0) return;
        const css_style *up = &cache->style[h];
        bx_table_role role = table_role(p, up);
        if (role != BX_TROLE_ROW && role != BX_TROLE_ROW_GROUP) return;
        int au = up->background < 0 ? 0 : up->bg_alpha == CSS_LEN_UNSET ? 100 : up->bg_alpha;
        int at = cs->background < 0 ? 0 : cs->bg_alpha == CSS_LEN_UNSET ? 100 : cs->bg_alpha;
        int same = at >= 100 && au >= 100 && cs->background == up->background;
        if (au <= 0 || (at >= 100 && !same)) continue;
        /* The row shows square behind the cell's rounded corners. */
        if ((at == 0 || same) && cs->bg_grad_n < 2 && cs->bg_image_url[0] == '\0' &&
            cs->border_top_style < CSS_BST_SOLID && cs->border_right_style < CSS_BST_SOLID &&
            cs->border_bottom_style < CSS_BST_SOLID && cs->border_left_style < CSS_BST_SOLID) {
            cs->border_radius = cs->border_radius_tr = cs->border_radius_br = cs->border_radius_bl = CSS_LEN_UNSET;
            for (int k = CSS_PCT_RADIUS_TL; k <= CSS_PCT_RADIUS_BL; ++k) cs->pct[k] = 0;
        }
        if (same) continue;
        if (!cs->bg_over_row) {
            cs->bg_over_row = 1;
            cs->own_bg = cs->background;
            cs->own_bg_alpha = cs->bg_alpha;
        }
        int a = 0;
        cs->background = color_over(cs->background, at, up->background, au, &a);
        cs->bg_alpha = a >= 100 ? CSS_LEN_UNSET : a;
    }
}

/* border-spacing as the table grid's gap (spec/pres_hints.md): never negative, and
 * none at all in the collapsing border model (CSS 2.1 17.6.2). */
int pv_table_spacing(const css_style *cs) {
    if (cs == NULL || cs->border_collapse == CSS_BCOL_COLLAPSE) return 0;
    return (cs->border_spacing != CSS_LEN_UNSET && cs->border_spacing > 0)
           ? cs->border_spacing : 0;
}

static int align_declared_above(lxb_dom_element_t *el, const pv_style_cache *cache) {
    for (el = pv_parent_element(el); el != NULL; el = pv_parent_element(el)) {
        long h = pv_cache_find(cache, (const lxb_dom_node_t *)el);
        if (h >= 0 && cache->style[h].text_align != CSS_ALIGN_UNSET) return !cache->style[h].align_reset;
    }
    return 0;
}

/* Which UA box of the top layer *el takes: an open popover, a modal or a plain open dialog. */
static ph_top pv_top_of(lxb_dom_element_t *el) {
    size_t n = 0;
    const lxb_char_t *v = lxb_dom_element_get_attribute(el, (const lxb_char_t *)CSEL_TOP_ATTR, sizeof CSEL_TOP_ATTR - 1, &n);
    if (v != NULL && n == 1 && v[0] == 'f') {
        const lxb_dom_node_t *up = lxb_dom_interface_node(el)->parent;     /* the root only answers :fullscreen */
        return up != NULL && up->type == LXB_DOM_NODE_TYPE_DOCUMENT ? PH_TOP_NONE : PH_TOP_FULLSCREEN;
    }
    if (v != NULL && n == 1) return v[0] == 'm' ? PH_TOP_MODAL : PH_TOP_POPOVER;
    return lxb_dom_element_tag_id(el) == LXB_TAG_DIALOG ? PH_TOP_DIALOG : PH_TOP_NONE;
}

/* HTML Rendering 15.3.1: the elements the UA sheet hides, unless the author displays them.
 * <rp> stays: without ruby layout its parentheses are what keeps the annotation readable. */
static int ua_hidden_tag(lxb_tag_id_t t) {
    static const lxb_tag_id_t hidden[] = {
        LXB_TAG_TEMPLATE, LXB_TAG_DATALIST, LXB_TAG_SCRIPT, LXB_TAG_STYLE, LXB_TAG_LINK, LXB_TAG_META,
        LXB_TAG_AREA, LXB_TAG_PARAM, LXB_TAG_NOEMBED, LXB_TAG_NOFRAMES,
    };
    for (size_t i = 0; i < sizeof hidden / sizeof hidden[0]; ++i)
        if (hidden[i] == t) return 1;
    return 0;
}

/* An element the UA style sheet gives vertical margins (HTML 15.3.10). */
static int ua_margin_tag(lxb_tag_id_t t) {
    static const lxb_tag_id_t with[] = {
        LXB_TAG_P, LXB_TAG_H1, LXB_TAG_H2, LXB_TAG_H3, LXB_TAG_H4, LXB_TAG_H5, LXB_TAG_H6, LXB_TAG_UL, LXB_TAG_OL,
        LXB_TAG_DL, LXB_TAG_PRE, LXB_TAG_BLOCKQUOTE, LXB_TAG_MENU, LXB_TAG_DIR, LXB_TAG_LISTING, LXB_TAG_XMP, LXB_TAG_PLAINTEXT
    };
    for (size_t i = 0; i < sizeof with / sizeof with[0]; ++i)
        if (with[i] == t) return 1;
    return 0;
}

/* Nothing but blank text and comments beside n on that side. */
static int edge_child(const lxb_dom_node_t *n, int last) {
    for (const lxb_dom_node_t *s = last ? n->next : n->prev; s != NULL; s = last ? s->next : s->prev) {
        if (s->type == LXB_DOM_NODE_TYPE_ELEMENT) return 0;
        if (s->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        const lexbor_str_t *t = &((const lxb_dom_character_data_t *)s)->data;
        for (size_t i = 0; i < t->length; ++i)
            if (strchr(" \t\n\r\f", t->data[i]) == NULL || t->data[i] == '\0') return 0;
    }
    return 1;
}

/* Quirks mode (HTML 15.3.10): the UA margin that opens <body> or a cell, or closes a cell, is not there. */
static void ph_quirk_margins(const lxb_dom_element_t *el, lxb_tag_id_t t, css_style *cs) {
    const lxb_dom_node_t *n = (const lxb_dom_node_t *)el, *p = n->parent;
    if (p == NULL || !ua_margin_tag(t) || p->type != LXB_DOM_NODE_TYPE_ELEMENT) return;
    if (n->owner_document == NULL || n->owner_document->compat_mode != LXB_DOM_DOCUMENT_CMODE_QUIRKS) return;
    lxb_tag_id_t pt = node_tag(p);
    int cell = pt == LXB_TAG_TD || pt == LXB_TAG_TH;
    if (!cell && pt != LXB_TAG_BODY) return;
    if (cs->margin_top == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_TOP] == 0 && edge_child(n, 0)) cs->margin_top = 0;
    if (cell && cs->margin_bottom == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_BOTTOM] == 0 && edge_child(n, 1)) cs->margin_bottom = 0;
}

/* HTML presentational attributes, as zero-specificity style (spec/pres_hints.md). */
static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs, const pv_style_cache *cache) {
    lxb_tag_id_t t = lxb_dom_element_tag_id(el);
    /* 15.4.1: `audio:not([controls]) { display: none !important }`, whatever size its page gives it. */
    if ((cs->display == CSS_DISP_UNSET && ua_hidden_tag(t)) ||
        (t == LXB_TAG_AUDIO && !lxb_dom_element_has_attribute(el, (const lxb_char_t *)"controls", 8))) {
        cs->display = CSS_DISP_NONE;
        return;
    }
    ph_quirk_margins(el, t, cs);
    size_t tl = 0;
    const lxb_char_t *tn = lxb_dom_element_local_name(el, &tl);
    char tag[8];
    if (tn == NULL || tl == 0 || tl >= sizeof tag) return;
    memcpy(tag, tn, tl);
    tag[tl] = '\0';
    unsigned flags = 0;
    if (lxb_dom_element_tag_id(el) == LXB_TAG_TABLE) {
        if (pv_centered_by_ancestor(el)) flags |= PH_CENTERED;
        const lxb_dom_document_t *od = ((lxb_dom_node_t *)el)->owner_document;
        if (od != NULL && od->compat_mode == LXB_DOM_DOCUMENT_CMODE_QUIRKS) flags |= PH_QUIRKS;
    }
    int said = cs->text_align != CSS_ALIGN_UNSET;
    ph_apply(tag, pv_hint_attr, el, flags, cs);
    cs->align_reset = (flags & PH_QUIRKS) != 0 && !said;
    lxb_tag_id_t tid = lxb_dom_element_tag_id(el);
    if (tid == LXB_TAG_TD || tid == LXB_TAG_TH) {
        lxb_dom_element_t *tbl = pv_cell_table(el);
        ph_cell_padding((tbl != NULL) ? ph_table_cellpadding(pv_hint_attr, tbl) : -1, cs);
        int color = -1;
        if (tbl != NULL && ph_table_border(pv_hint_attr, tbl, &color) > 0) ph_frame(1, CSS_BST_INSET, color, cs);
    }
    /* th { text-align: -internal-center }: centred until the cell or something above it says otherwise. */
    if (tid == LXB_TAG_TH && cs->text_align == CSS_ALIGN_UNSET && !align_declared_above(el, cache))
        cs->text_align = CSS_ALIGN_CENTER;
    int role = bx_table_role_of(tag, cs->display);
    if ((role == BX_TROLE_ROW || role == BX_TROLE_ROW_GROUP) && !is_out_of_flow(cs)) ph_row_box(cs);
}

/*
 * cch_element_style(el, sheet), memoized in *cache, resolving font-relative
 * lengths against the element's real computed font-size.
 *
 * An element's `em` depends on its font-size, which depends on its parent's, so
 * the chain has to be resolved from the ROOT DOWN. It is walked iteratively into
 * a bounded stack buffer rather than by recursion: the depth is attacker-chosen
 * (a page of ten thousand nested <div>s is a few hundred KB of HTML), and
 * recursion there is a stack overflow, not a slow render. Past the bound the
 * walk simply starts from the CSS initial size -- a wrong `em` deep inside a
 * pathological document, never a crash.
 *
 * A NULL cache (OOM at init) still resolves correctly, just without memoising.
 */
/* Rewrites the percentage halves of height/min-height/max-height of *cs into
 * px against cb_h, the containing block's definite height (< 0 = indefinite),
 * and returns the element's own definite content height (-1 = indefinite).
 * spec/box_style.md 4z. An absolutely positioned box's containing block is its
 * positioned ancestor, not its parent: with an indefinite parent its
 * percentages are left as they were (fixed boxes resolve against the viewport). */
/* Nonzero iff both vertical insets are declared (CSS 2.1 10.6.4): they, not the content, give an
 * absolute box with height:auto its height. */
static int pv_held_by_insets(const css_style *cs) {
    int t = cs->inset_top, b = cs->inset_bottom;
    return t != CSS_LEN_AUTO && b != CSS_LEN_AUTO &&
           (t != CSS_LEN_UNSET || cs->pct[CSS_PCT_INSET_TOP] != 0) &&
           (b != CSS_LEN_UNSET || cs->pct[CSS_PCT_INSET_BOTTOM] != 0);
}

/* The definite border-box height of an element whose `height` is auto, or -1: a
 * stretched item of a single-line flex row (Flexbox 9.8), or an absolute box held by
 * both vertical insets (CSS 2.1 10.6.4). Only the percentage basis of its children:
 * the box itself stays auto, its layout sizes it the same way. */
static double pv_auto_definite_h(const css_style *cs, pv_def_h in) {
    if (cs->height != CSS_LEN_UNSET && cs->height != CSS_LEN_AUTO) return -1.0;
    if (cs->pct[CSS_PCT_HEIGHT] != 0 || cs->pct[CSS_PCT_MARGIN_TOP] != 0 ||
        cs->pct[CSS_PCT_MARGIN_BOTTOM] != 0 ||
        cs->margin_top == CSS_LEN_AUTO || cs->margin_bottom == CSS_LEN_AUTO) return -1.0;
    double h;
    if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED) {
        double cb = (cs->position == CSS_POS_FIXED) ? in.viewport
                                                    : in.padbox;
        int t = cs->inset_top, b = cs->inset_bottom;
        int tp = cs->pct[CSS_PCT_INSET_TOP], bp = cs->pct[CSS_PCT_INSET_BOTTOM];
        if (cb < 0.0 || !pv_held_by_insets(cs)) return -1.0;
        h = cb - (t == CSS_LEN_UNSET ? 0.0 : (double)t) - cb * (double)tp / 1000.0
               - (b == CSS_LEN_UNSET ? 0.0 : (double)b) - cb * (double)bp / 1000.0;
    } else {
        int a = cs->align_self;
        int fills = (a == CSS_AK_UNSET || a == CSS_AK_AUTO) ? in.line_stretch
                                                            : (a == CSS_AK_STRETCH);
        if (in.line < 0.0 || !fills) return -1.0;
        h = in.line;
    }
    if (cs->margin_top != CSS_LEN_UNSET) h -= (double)cs->margin_top;
    if (cs->margin_bottom != CSS_LEN_UNSET) h -= (double)cs->margin_bottom;
    return (h > 0.0) ? h : 0.0;
}

static int css_width_declared(const css_style *cs) {
    return (cs->width != CSS_LEN_UNSET && cs->width != CSS_LEN_AUTO)
        || cs->pct[CSS_PCT_WIDTH] > 0;
}

static int attr_type_is(const char *type, size_t tl, const char *want) {
    return type != NULL && tl == strlen(want) && csel_ci_eq(want, type);
}

/* The box the UA sheet gives a form control. */
typedef enum ua_face { UA_FACE_NONE = 0, UA_FACE_FIELD, UA_FACE_AREA, UA_FACE_BUTTON, UA_FACE_SELECT,
               UA_FACE_COLOR } ua_face;

static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t) {
    static const char *const none[] = { "checkbox", "radio", "hidden", "image", "range", "file" };
    if (t == LXB_TAG_TEXTAREA) return UA_FACE_AREA;
    if (t == LXB_TAG_SELECT) return UA_FACE_SELECT;
    if (t == LXB_TAG_BUTTON) return UA_FACE_BUTTON;
    if (t != LXB_TAG_INPUT) return UA_FACE_NONE;
    size_t tl = 0;
    const char *type = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"type", 4, &tl);
    for (size_t i = 0; i < sizeof none / sizeof *none; ++i)
        if (attr_type_is(type, tl, none[i])) return UA_FACE_NONE;
    if (attr_type_is(type, tl, "color")) return UA_FACE_COLOR;
    return (attr_type_is(type, tl, "submit") || attr_type_is(type, tl, "button") ||
            attr_type_is(type, tl, "reset")) ? UA_FACE_BUTTON : UA_FACE_FIELD;
}

/* Firefox's forms.css, filled into whatever the author left undeclared. With no border, background
 * or radius of the author's the control keeps its native look: the same 2px frame drawn as a 1px
 * ring, its inner pixel added to the padding. Once the author touches one, the frame is the sheet's
 * `2px inset` (a button's, `2px outset`). */
static void ua_control_box(css_style *cs, ua_face face) {
    static const int pad[][2] = {   /* block, inline */
        [UA_FACE_FIELD] = { 1, 2 }, [UA_FACE_AREA] = { 2, 2 },
        [UA_FACE_BUTTON] = { 1, 4 }, [UA_FACE_SELECT] = { 1, 4 },
        [UA_FACE_COLOR] = { 4, 4 },
    };
    const int button = face == UA_FACE_BUTTON, text = face == UA_FACE_FIELD || face == UA_FACE_AREA;
    int *bw[4] = { &cs->border_top_width, &cs->border_right_width,
                   &cs->border_bottom_width, &cs->border_left_width };
    int *bs[4] = { &cs->border_top_style, &cs->border_right_style,
                                &cs->border_bottom_style, &cs->border_left_style };
    int *bc[4] = { &cs->border_top_color, &cs->border_right_color,
                   &cs->border_bottom_color, &cs->border_left_color };
    int *pd[4] = { &cs->pad_top, &cs->pad_right, &cs->pad_bottom, &cs->pad_left };
    static const int pc[4] = { CSS_PCT_PAD_TOP, CSS_PCT_PAD_RIGHT, CSS_PCT_PAD_BOTTOM, CSS_PCT_PAD_LEFT };
    if (face == UA_FACE_COLOR) {
        if (cs->width == CSS_LEN_UNSET && cs->pct[CSS_PCT_WIDTH] == 0) cs->width = PV_UA_COLOR_W;
        if (cs->height == CSS_LEN_UNSET && cs->pct[CSS_PCT_HEIGHT] == 0) cs->height = PV_UA_COLOR_H;
    }
    int native = cs->background == -1 && cs->bg_grad_n < 2 && cs->bg_image_url[0] == '\0' &&
                 cs->border_radius == CSS_LEN_UNSET;
    for (int i = 0; i < 4; ++i)
        if (*bw[i] != CSS_LEN_UNSET || *bs[i] != CSS_BST_UNSET || *bc[i] != -1) native = 0;
    for (int i = 0; i < 4; ++i) {
        if (*pd[i] == CSS_LEN_UNSET && cs->pct[pc[i]] == 0) *pd[i] = pad[face][i & 1];
        if (native && *pd[i] != CSS_LEN_UNSET) *pd[i] += 1;
        if (*bs[i] == CSS_BST_UNSET && *bw[i] != 0)
            *bs[i] = native ? CSS_BST_SOLID : button ? CSS_BST_OUTSET : CSS_BST_INSET;
        if (*bw[i] == CSS_LEN_UNSET && *bs[i] != CSS_BST_NONE) *bw[i] = native ? 1 : 2;
        if (*bc[i] == -1) *bc[i] = PV_UA_BUTTON_EDGE;
    }
    if (cs->background == -1 && cs->bg_grad_n < 2 && cs->bg_image_url[0] == '\0')
        cs->background = cs->color_scheme == CSS_CSH_DARK ? PV_DARK_FACE
                       : text ? PV_UA_FIELD_BG : PV_UA_BUTTON_FACE;
    if (!text && cs->box_sizing == CSS_BOXS_UNSET) cs->box_sizing = CSS_BOXS_BORDER;
    if (native)
        cs->border_radius = cs->border_radius_tr = cs->border_radius_br = cs->border_radius_bl =
            text ? PV_UA_FIELD_RADIUS : PV_UA_BUTTON_RADIUS;
}

void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out) {
    static const char tick[] = "display:inline-block;margin:3px 3px 3px 4px", dot[] = "display:inline-block;margin:3px 3px 0 5px",
                      plain[] = "display:inline-block", bare[] = "display:block";
    ua_face face = UA_FACE_NONE;
    switch (type) {
        case PV_IN_TEXT: case PV_IN_PASSWORD: face = UA_FACE_FIELD; break;
        case PV_IN_TEXTAREA: face = UA_FACE_AREA; break;
        case PV_IN_SELECT: face = UA_FACE_SELECT; break;
        case PV_IN_SUBMIT: case PV_IN_BUTTON: case PV_IN_SUBMIT_BOX: face = UA_FACE_BUTTON; break;
        case PV_IN_COLOR: face = UA_FACE_COLOR; break;
        default: break;
    }
    css_style cs = type == PV_IN_CHECKBOX ? css_parse_inline(tick, sizeof tick - 1)
                 : type == PV_IN_RADIO ? css_parse_inline(dot, sizeof dot - 1)
                 : type == PV_IN_HIDDEN ? css_parse_inline(bare, sizeof bare - 1)
                 : css_parse_inline(plain, sizeof plain - 1);
    if (face != UA_FACE_NONE) ua_control_box(&cs, face);
    memset(out, 0, sizeof *out);
    boxdef_from_style(out, &cs);
    out->node_id = node;
    out->vcenter = type == PV_IN_SUBMIT_BOX;
}

void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out) {
    char txt[128];
    int em = (flow & PV_UA_FLOW_EM) ? (int)CL_INITIAL_FONT_SIZE : 0;
    int n = snprintf(txt, sizeof txt, "display:block;margin:%dpx %dpx %dpx %dpx;padding-left:%dpx", em, (flow & PV_UA_FLOW_RIGHT) ? 40 : 0, em,
                     (flow & PV_UA_FLOW_LEFT) ? 40 : 0, (flow & PV_UA_FLOW_PAD) ? 40 : 0);
    css_style cs = css_parse_inline(txt, n > 0 ? (size_t)n : 0);
    memset(out, 0, sizeof *out);
    boxdef_from_style(out, &cs);
    out->node_id = node;
    out->ua_flow = flow;
}

void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark) {
    cache->prefers_dark = prefers_dark != 0;
    cache->page_scheme = CSS_CSH_UNSET;
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (node_tag(n) == LXB_TAG_BODY) return;   /* a metadata element: the head's */
        if (node_tag(n) != LXB_TAG_META) continue;
        lxb_dom_element_t *el = lxb_dom_interface_element(n);
        size_t nl = 0, cl = 0;
        const char *name = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"name", 4, &nl);
        const char *val = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"content", 7, &cl);
        if (!attr_type_is(name, nl, "color-scheme") || val == NULL) continue;
        int s = interp_color_scheme(val);
        if (s < 0) continue;
        cache->page_scheme = s;
        return;
    }
}

/* The used colour scheme of an element (it inherits; the root's is the page's) and the system
 * colours the UA sheet left to it. */
static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root) {
    int s = cs->color_scheme != CSS_CSH_UNSET ? (int)cs->color_scheme : parent;
    if (s == CSS_CSH_UNSET || s == CSS_CSH_NORMAL) s = cache != NULL ? cache->page_scheme : CSS_CSH_LIGHT;
    int dark = s == CSS_CSH_DARK || (s == CSS_CSH_BOTH && cache != NULL && cache->prefers_dark);
    cs->color_scheme = dark ? CSS_CSH_DARK : CSS_CSH_LIGHT;
    if (cs->color == PV_UA_TEXT_MARK) cs->color = dark ? PV_DARK_TEXT : 0;
    else if (cs->color == PV_UA_LINK_MARK) cs->color = dark ? PV_DARK_LINK : 0x0000ee;
    else if (is_root && dark && cs->color == -1) cs->color = PV_DARK_TEXT;
}

/* An element that draws itself, or a control: the run it makes already carries its size. */
static int is_replaced_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_IMG || t == LXB_TAG_SVG || t == LXB_TAG_VIDEO || t == LXB_TAG_CANVAS || t == LXB_TAG_IFRAME || t == LXB_TAG_INPUT ||
           t == LXB_TAG_BUTTON || t == LXB_TAG_SELECT || t == LXB_TAG_TEXTAREA || t == LXB_TAG_EMBED || t == LXB_TAG_OBJECT || t == LXB_TAG_AUDIO;
}

/* A flex column that stretches its items across its width. */
static int column_stretches(const css_style *cs) {
    return cs->display == CSS_DISP_FLEX && cs->flex_direction == CSS_FD_COLUMN &&
           (cs->align_items == CSS_AK_UNSET || cs->align_items == CSS_AK_STRETCH);
}

/* An item of such a column is blockified (Display 3 2.7) and, with an auto width and no auto
 * margin, as wide as the column (Flexbox 8.3): an inline-block or a native field shrank to its
 * text instead. */
static void blockify_column_item(lxb_dom_element_t *el, css_style *cs) {
    if (is_out_of_flow(cs) ||
        (cs->align_self != CSS_AK_UNSET && cs->align_self != CSS_AK_AUTO && cs->align_self != CSS_AK_STRETCH))
        return;
    lxb_tag_id_t t = lxb_dom_element_tag_id(el);
    if (t != LXB_TAG_BUTTON && input_face(el, t) != UA_FACE_NONE) {
        if (cs->width != CSS_LEN_UNSET || cs->pct[CSS_PCT_WIDTH] != 0 ||
            cs->margin_left == CSS_LEN_AUTO || cs->margin_right == CSS_LEN_AUTO) return;
        cs->width = -((cs->margin_left != CSS_LEN_UNSET ? cs->margin_left : 0) +
                      (cs->margin_right != CSS_LEN_UNSET ? cs->margin_right : 0));
        cs->pct[CSS_PCT_WIDTH] = 1000;
        cs->box_sizing = CSS_BOXS_BORDER;
    } else if (cs->display == CSS_DISP_INLINE_BLOCK) {
        cs->display = CSS_DISP_BLOCK;
    }
}

/* Text and nothing else, not all of it blank. */
static int holds_plain_text(const lxb_dom_node_t *n) {
    int text = 0;
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_COMMENT) continue;
        if (c->type != LXB_DOM_NODE_TYPE_TEXT) return 0;
        const lexbor_str_t *s = &lxb_dom_interface_text((lxb_dom_node_t *)c)->char_data.data;
        for (size_t i = 0; i < s->length && !text; ++i) text = strchr(" \t\n\r\f", s->data[i]) == NULL;
    }
    return text;
}

/* An `inline-flex` that holds only text has one anonymous item (Flexbox 4): it is the inline-block of
 * that text, and shares its line as one. What it does with room to spare becomes text-align and vcenter. */
static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp) {
    if (cs->display != CSS_DISP_FLEX || !cs->display_inline || is_out_of_flow(cs) ||
        cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT ||
        cs->content_before_on || cs->content_after_on ||
        parent_disp == CSS_DISP_FLEX || parent_disp == CSS_DISP_GRID ||
        !holds_plain_text((const lxb_dom_node_t *)el)) return;
    int column = cs->flex_direction == CSS_FD_COLUMN || cs->flex_direction == CSS_FD_COLUMN_REVERSE;
    int across = column ? cs->align_items == CSS_AK_CENTER : cs->justify == CSS_JUSTIFY_CENTER;
    int down = column ? cs->justify == CSS_JUSTIFY_CENTER : cs->align_items == CSS_AK_CENTER;
    int sized = cs->width > 0 || cs->min_width > 0 || cs->pct[CSS_PCT_WIDTH] > 0 || cs->pct[CSS_PCT_MIN_WIDTH] > 0;
    cs->display = CSS_DISP_INLINE_BLOCK;
    cs->display_inline = 0;
    if (across && sized) cs->text_align = CSS_ALIGN_CENTER;
    if (down) cs->vcenter = 1;
}

/* The rendered legend of a fieldset (HTML 15.3.13): its first in-flow <legend> child. */
static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs) {
    for (const lxb_dom_node_t *c = fs->first_child; c != NULL; c = c->next)
        if (c->type == LXB_DOM_NODE_TYPE_ELEMENT && c->local_name == LXB_TAG_LEGEND) return c;
    return NULL;
}

/* UA sheet of a rendered legend: `padding: 0 2px`, as wide as its text, at the top of the fieldset's
 * border box; the painter lowers the border to its middle (pv_box_def.legend). */
static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind) {
    enum { UA_LEGEND_PAD = 2, UA_CANVAS_RGB = 0xFFFFFF };
    const lxb_dom_node_t *n = (const lxb_dom_node_t *)el;
    if (fs == NULL || n->parent == NULL || legend_child(n->parent) != n) return;
    if (cs->pad_left == CSS_LEN_UNSET && cs->pct[CSS_PCT_PAD_LEFT] == 0) cs->pad_left = UA_LEGEND_PAD;
    if (cs->pad_right == CSS_LEN_UNSET && cs->pct[CSS_PCT_PAD_RIGHT] == 0) cs->pad_right = UA_LEGEND_PAD;
    if (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT || pseudo_is_oof(cs)) return;
    if (cs->width == CSS_LEN_UNSET && cs->pct[CSS_PCT_WIDTH] == 0) cs->width = CSS_LEN_FIT_CONTENT;
    int pt = fs->pad_top > 0 ? fs->pad_top : 0;
    int bt = fs->border_top_style > CSS_BST_NONE && fs->border_top_width > 0 ? fs->border_top_width : 0;
    if (cs->margin_top == CSS_LEN_UNSET) cs->margin_top = 0;
    if (cs->margin_bottom == CSS_LEN_UNSET) cs->margin_bottom = 0;
    if (cs->margin_top == CSS_LEN_AUTO || cs->margin_bottom == CSS_LEN_AUTO) return;
    cs->margin_top -= pt + bt;
    cs->margin_bottom += pt;
    cs->legend = 1;
    /* The border is not drawn behind the legend. */
    if (bt > 0 && cs->background < 0) cs->background = behind >= 0 ? behind : UA_CANVAS_RGB;
}

/* UA sheet of a table's caption (HTML 15.3.8), and the side of the table it goes to: caption-side
 * inherits, so the table may be the one that says it. */
static void ua_caption(css_style *cs, const css_style *table) {
    if (cs->display == CSS_DISP_UNSET) cs->display = CSS_DISP_TABLE_CAPTION;
    if (cs->text_align == CSS_ALIGN_UNSET) cs->text_align = CSS_ALIGN_CENTER;
    if (cs->display != CSS_DISP_TABLE_CAPTION || table == NULL || is_out_of_flow(cs)) return;
    int side = cs->caption_side != CSS_CS_UNSET ? cs->caption_side : table->caption_side;
    cs->legend = (side == CSS_CS_BOTTOM) ? PV_CAPTION_BOTTOM : PV_CAPTION_TOP;
}

static int is_list_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_UL || t == LXB_TAG_OL || t == LXB_TAG_MENU || t == LXB_TAG_DIR || t == LXB_TAG_DL;
}

/* A paragraph that opens with an element: the line of atoms that may start there is a container of its own,
 * and the margins have to be the paragraph's box, not the first atom's. */
static int opens_with_element(const lxb_dom_node_t *n) {
    for (n = n->first_child; n != NULL; n = n->next) {
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT) return 1;
        if (n->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        const lexbor_str_t *t = &lxb_dom_interface_text((lxb_dom_node_t *)n)->char_data.data;
        for (size_t i = 0; i < t->length; ++i) if (!lexbor_utils_whitespace(t->data[i], ==, ||)) return 0;
    }
    return 0;
}

/* UA sheet of the blocks that hold other blocks (HTML 15.3.3, 15.3.7): lists take 1em above and below, none
 * inside another list, and 40px of padding for their markers; blockquote and figure 1em 40px; dd 40px on the
 * left. Declared on the element's own box, only where the author said nothing. */
static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font) {
    enum { UA_FLOW_INSET = 40 };
    const lxb_dom_node_t *n = (const lxb_dom_node_t *)el;
    lxb_tag_id_t t = n->local_name;
    int list = is_list_tag(t), para = t == LXB_TAG_P && opens_with_element(n), quote = t == LXB_TAG_BLOCKQUOTE || t == LXB_TAG_FIGURE;
    if (!list && !quote && !para && t != LXB_TAG_DD) return;
    if (t != LXB_TAG_DD) {
        int em = (int)(((font > 0.0) ? font : CL_INITIAL_FONT_SIZE) + 0.5);
        for (const lxb_dom_node_t *p = n->parent; list && p != NULL; p = p->parent)
            if (is_list_tag(p->local_name)) { em = 0; break; }
        if (cs->margin_top == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_TOP] == 0) { cs->margin_top = em; if (em > 0 && !para) cs->ua_flow |= PV_UA_FLOW_EM; }
        if (cs->margin_bottom == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_BOTTOM] == 0) cs->margin_bottom = em;
    }
    if (para) return;
    if (list && t != LXB_TAG_DL && cs->pad_left == CSS_LEN_UNSET && cs->pct[CSS_PCT_PAD_LEFT] == 0)
        { cs->pad_left = UA_FLOW_INSET; cs->ua_flow |= PV_UA_FLOW_PAD; }
    if (!list && cs->margin_left == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_LEFT] == 0)
        { cs->margin_left = UA_FLOW_INSET; cs->ua_flow |= PV_UA_FLOW_LEFT; }
    if (quote && cs->margin_right == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_RIGHT] == 0)
        { cs->margin_right = UA_FLOW_INSET; cs->ua_flow |= PV_UA_FLOW_RIGHT; }
}

/* UA sheet: fieldset { margin: 0 2px; border: 2px groove; padding: .35em .75em .625em } (HTML 15.3.13), side by side
 * and only where the author said nothing: `border:0` removes the frame. */
static void ua_fieldset(css_style *cs, double font) {
    enum { UA_FIELDSET_BORDER = 2, UA_FIELDSET_MARGIN = 2,
           UA_FIELDSET_RGB = 0xE9E9ED };
    double em = (font > 0.0) ? font : CL_INITIAL_FONT_SIZE;
    int *bw[4] = { &cs->border_top_width, &cs->border_right_width,
                   &cs->border_bottom_width, &cs->border_left_width };
    int *bs[4] = { &cs->border_top_style, &cs->border_right_style,
                   &cs->border_bottom_style, &cs->border_left_style };
    int *bc[4] = { &cs->border_top_color, &cs->border_right_color,
                   &cs->border_bottom_color, &cs->border_left_color };
    int *pd[4] = { &cs->pad_top, &cs->pad_right, &cs->pad_bottom, &cs->pad_left };
    const int pc[4] = { CSS_PCT_PAD_TOP, CSS_PCT_PAD_RIGHT, CSS_PCT_PAD_BOTTOM, CSS_PCT_PAD_LEFT };
    static const double pad_em[4] = { 0.35, 0.75, 0.625, 0.75 };
    for (int i = 0; i < 4; ++i) {
        if (*bw[i] == CSS_LEN_UNSET && *bs[i] == CSS_BST_UNSET) {
            *bw[i] = UA_FIELDSET_BORDER;
            *bs[i] = CSS_BST_GROOVE;
            *bc[i] = UA_FIELDSET_RGB;
        }
        if (*pd[i] == CSS_LEN_UNSET && cs->pct[pc[i]] == 0) *pd[i] = (int)(pad_em[i] * em + 0.5);
    }
    if (cs->margin_left == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_LEFT] == 0) cs->margin_left = UA_FIELDSET_MARGIN;
    if (cs->margin_right == CSS_LEN_UNSET && cs->pct[CSS_PCT_MARGIN_RIGHT] == 0) cs->margin_right = UA_FIELDSET_MARGIN;
}

/* An auto width with a preferred aspect ratio and a definite height is the height through the ratio
 * (CSS Sizing 4 5.1), measured on the box that box-sizing names; so are its content sizes. A column
 * item that stretches across its container has that width instead (Flexbox 9.8). */
static void pv_width_from_ratio(css_style *cs, pv_def_h in, double content_h, double edges) {
    int own = cs->align_self != CSS_AK_UNSET && cs->align_self != CSS_AK_AUTO;
    if ((own ? in.column && cs->align_self == CSS_AK_STRETCH : in.column && in.line_stretch) &&
        cs->margin_left != CSS_LEN_AUTO && cs->margin_right != CSS_LEN_AUTO &&
        cs->position != CSS_POS_ABSOLUTE && cs->position != CSS_POS_FIXED) return;
    if (cs->aspect_num <= 0 || cs->aspect_den <= 0 || content_h <= 0.0 || cs->pct[CSS_PCT_WIDTH] != 0) return;
    if (cs->width != CSS_LEN_UNSET && cs->width != CSS_LEN_AUTO && !CSS_LEN_IS_INTRINSIC(cs->width)) return;
    double h = content_h + (cs->box_sizing == CSS_BOXS_BORDER ? edges : 0.0);
    cs->width = css_round_clamp(h * (double)cs->aspect_num / (double)cs->aspect_den, 0, CSS_LEN_MAX);
}

static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in) {
    /* No box of its own: its children's containing block is its parent's. */
    if (cs->display == CSS_DISP_CONTENTS) return in;
    double cb_h = in.content;
    if (cs->position == CSS_POS_FIXED) cb_h = in.viewport;
    else if (cs->position == CSS_POS_ABSOLUTE) cb_h = in.padbox;
    int keep = (cs->position == CSS_POS_ABSOLUTE && cb_h < 0.0);
    if (in.late && cb_h < 0.0 && cs->position != CSS_POS_ABSOLUTE &&
        cs->position != CSS_POS_FIXED && cs->pct[CSS_PCT_HEIGHT] != 0 &&
        !CSS_LEN_IS_INTRINSIC(cs->height))
        keep = 1;
    if (!keep && cs->pct[CSS_PCT_HEIGHT] != 0 && !CSS_LEN_IS_INTRINSIC(cs->height)) {
        int px = (cs->height == CSS_LEN_UNSET || cs->height == CSS_LEN_AUTO) ? 0 : cs->height;
        double v = bx_pct_block_size(px, cs->pct[CSS_PCT_HEIGHT], cb_h);
        /* Against an indefinite block it computes to auto: undeclared here
         * (the cascade is done), so no height box is armed at zero. */
        cs->height = (v < 0.0) ? CSS_LEN_UNSET : css_round_clamp(v, 0, CSS_LEN_MAX);
        if (v < 0.0) cs->height_auto = 1;   /* declared, so the height attribute stays out of it */
        cs->pct[CSS_PCT_HEIGHT] = 0;
    }
    if (!keep && cs->pct[CSS_PCT_MIN_HEIGHT] != 0) {
        int px = (cs->min_height > 0) ? cs->min_height : 0;
        double v = bx_pct_block_size(px, cs->pct[CSS_PCT_MIN_HEIGHT], cb_h);
        cs->min_height = (v < 0.0) ? 0 : css_round_clamp(v, 0, CSS_LEN_MAX);
        cs->pct[CSS_PCT_MIN_HEIGHT] = 0;
    }
    if (!keep && cs->pct[CSS_PCT_MAX_HEIGHT] != 0) {
        int px = (cs->max_height > 0) ? cs->max_height : 0;
        double v = bx_pct_block_size(px, cs->pct[CSS_PCT_MAX_HEIGHT], cb_h);
        cs->max_height = (v < 0.0) ? CSS_LEN_UNSET : css_round_clamp(v, 0, CSS_LEN_MAX);
        cs->pct[CSS_PCT_MAX_HEIGHT] = 0;
    }
    double h = (cs->height >= 0 && cs->pct[CSS_PCT_HEIGHT] == 0) ? (double)cs->height : -1.0;
    double edges = 0.0;
    if (cs->pad_top > 0) edges += cs->pad_top;
    if (cs->pad_bottom > 0) edges += cs->pad_bottom;
    if (cs->border_top_width > 0) edges += cs->border_top_width;
    if (cs->border_bottom_width > 0) edges += cs->border_bottom_width;
    pv_def_h out;
    out.content = bx_definite_content_h(h, cs->min_height > 0 ? (double)cs->min_height : -1.0,
                                        cs->max_height > 0 ? (double)cs->max_height : -1.0,
                                        cs->box_sizing == CSS_BOXS_BORDER, edges);
    if (out.content < 0.0)
        out.content = bx_definite_content_h(pv_auto_definite_h(cs, in),
                                            cs->min_height > 0 ? (double)cs->min_height : -1.0,
                                            cs->max_height > 0 ? (double)cs->max_height : -1.0,
                                            1, edges);
    pv_width_from_ratio(cs, in, out.content, edges);
    int row = (cs->display == CSS_DISP_FLEX &&
               cs->flex_direction != CSS_FD_COLUMN &&
               cs->flex_direction != CSS_FD_COLUMN_REVERSE &&
               cs->flex_wrap != CSS_FW_WRAP && cs->flex_wrap != CSS_FW_WRAP_REVERSE);
    out.line = row ? out.content : -1.0;
    out.column = (cs->display == CSS_DISP_FLEX && (cs->flex_direction == CSS_FD_COLUMN ||
                                                   cs->flex_direction == CSS_FD_COLUMN_REVERSE));
    out.line_stretch = (cs->align_items == CSS_AK_UNSET || cs->align_items == CSS_AK_AUTO ||
                        cs->align_items == CSS_AK_STRETCH);
    /* A positioned element is the containing block of the absolutes below it;
     * a static one passes its ancestor's through. */
    out.padbox = in.padbox;
    out.viewport = in.viewport;
    out.cq = in.cq;
    out.line_scale = in.line_scale;   /* inherited; the caller sets the element's own */
    /* Definite, but only the layout knows it: the aspect-ratio of a laid-out width, an absolute
     * box between its insets, or a percentage of either. The children's percentages stay. */
    int auto_h = (cs->pct[CSS_PCT_HEIGHT] == 0 &&
                  (cs->height == CSS_LEN_UNSET || cs->height == CSS_LEN_AUTO));
    out.late = (out.content < 0.0 &&
                ((auto_h && cs->aspect_num > 0 && cs->aspect_den > 0) ||
                 (auto_h && cs->position == CSS_POS_ABSOLUTE && pv_held_by_insets(cs)) ||
                 (keep && cs->pct[CSS_PCT_HEIGHT] != 0)));
    if (cs->position != CSS_POS_UNSET && cs->position != CSS_POS_STATIC) {
        double pe = 0.0;
        if (cs->pad_top > 0) pe += cs->pad_top;
        if (cs->pad_bottom > 0) pe += cs->pad_bottom;
        /* A percentage padding (the `height:0;padding-top:56.25%` picture frame) is a share of a
         * width only the layout knows: what hangs from this box resolves there. */
        int pct_pad = cs->pct[CSS_PCT_PAD_TOP] != 0 || cs->pct[CSS_PCT_PAD_BOTTOM] != 0;
        out.padbox = (out.content < 0.0 || pct_pad) ? -1.0 : out.content + pe;
    }
    return out;
}

/* The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and
 * the ancestor/subtree walks below call this ~100 times per element (2.6 M calls on Wikipedia, each
 * one a 7 KB memcpy). The pointer is valid until the cache is freed (retired blocks, see
 * pv_style_cache); the caller must not write through it. */
const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
                                                 pv_style_cache *cache) {
    /* Uncached degenerate paths only (no cache, OOM, bound hit). A ring, so a function holding a
     * few references at once (an element and its parent) never sees one overwritten by the next. */
    static css_style scratch_ring[8];
    static unsigned scratch_next;
    css_style *scratch = &scratch_ring[scratch_next++ & 7u];
    const lxb_dom_node_t *node = (const lxb_dom_node_t *)el;
    long hit = pv_cache_find(cache, node);
    if (hit >= 0) return &cache->style[hit];

    /* Collect the uncached ancestors, nearest first, stopping at the first one
     * already resolved (its font-size is the inherited value from there down). */
    lxb_dom_element_t *stack[PV_FONT_CHAIN_MAX];
    size_t n = 0;
    double inherited = CL_INITIAL_FONT_SIZE;
    const cvr_chain *vars = NULL;   /* the inherited custom-property chain */
    pv_def_h cb_h = { .content = -1.0, .padbox = -1.0, 
                      .viewport = css_sheet_viewport_h(sheet), .line = -1.0 }; /* what the parent hands its children */
    lxb_dom_element_t *cur = el;
    while (cur != NULL && n < PV_FONT_CHAIN_MAX) {
        long h = pv_cache_find(cache, (const lxb_dom_node_t *)cur);
        if (h >= 0) {
            inherited = cache->font_size[h]; vars = cache->vars[h]; cb_h = cache->def_h[h];
            break;
        }
        stack[n++] = cur;
        cur = pv_parent_element(cur);
    }
    /* Reached the root element: its containing block is the initial one, whose
     * height is the normalized viewport -- the same one `vh` resolves against. */
    if (cur == NULL) {
        cb_h.content = cb_h.viewport;
        cb_h.padbox = cb_h.viewport;
    }

    /* n is at least 1 (el itself was not cached, so it was pushed) unless the
     * bound was already exhausted; resolve directly in that degenerate case. */
    if (n == 0) {
        *scratch = cch_element_style_vars(el, sheet, inherited, vars, NULL);
        if (scratch->display == CSS_DISP_INHERIT) scratch->display = CSS_DISP_UNSET;
        settle_scheme(scratch, cache, CSS_CSH_UNSET, 0);
        return scratch;
    }
    /* The computed display of the nearest resolved ancestor, for `display:inherit`. */
    int parent_disp = CSS_DISP_UNSET, parent_disp_inline = 0, parent_stretches = 0;
    int parent_scheme = CSS_CSH_UNSET;
    if (cur != NULL) {
        long h = pv_cache_find(cache, (const lxb_dom_node_t *)cur);
        if (h >= 0) {
            parent_disp = cache->style[h].display;
            parent_scheme = cache->style[h].color_scheme;
            parent_disp_inline = cache->style[h].display_inline;
            parent_stretches = column_stretches(&cache->style[h]);
        }
    }

    /* Resolve top-down so each level sees its parent's computed size and custom
     * properties (spec/css_vars.md, "Alcance por elemento"). */
    css_style cs = { 0 };
    for (size_t k = n; k-- > 0; ) {
        cvr_table own = { 0 };
        const int inh_ls = cb_h.line_scale;
        cs = cch_element_style_path(cache != NULL ? cache->path : NULL, stack[k], sheet, inherited, vars, cb_h.cq, &own,
                                    inh_ls);
        if (cs.inherit != 0) {
            const lxb_dom_element_t *up = (k + 1 < n) ? stack[k + 1] : cur;
            long ph = (up != NULL) ? pv_cache_find(cache, (const lxb_dom_node_t *)up) : -1;
            css_inherit_from(&cs, ph >= 0 ? &cache->style[ph] : NULL);
        }
        settle_scheme(&cs, cache, parent_scheme, cur == NULL && k == n - 1);
        parent_scheme = cs.color_scheme;
        pv_apply_pres_hints(stack[k], &cs, cache);
        ph_top top = pv_top_of(stack[k]);
        if (top != PH_TOP_NONE) {
            css_style bd;
            int em = css_computed_font_size_for_tag(&cs, inherited, NULL) + 0.5;
            if (top != PH_TOP_DIALOG) bd = cch_pseudo_style(stack[k], sheet, CSS_PSEUDO_BACKDROP, em, vars, cs.line_scale);
            ph_top_layer(&cs, top, em, top != PH_TOP_DIALOG ? &bd : NULL);
            /* A replaced element has no box around it to hang the black backdrop on: it is its own ground. */
            if (top == PH_TOP_FULLSCREEN && cs.background == -1 && is_replaced_tag(lxb_dom_element_tag_id(stack[k]))) cs.background = 0;
        }
        /* UA sheet: `slot { display: contents }` (HTML 15.3.10) -- what it holds is laid out as its
         * parent's own children. */
        if (cs.display == CSS_DISP_UNSET && lxb_dom_element_tag_id(stack[k]) == LXB_TAG_SLOT)
            cs.display = CSS_DISP_CONTENTS;
        /* The inner display of a replaced element does not apply (Display 3 2.4): it holds no items. */
        if (pv_generates_items(&cs) && lxb_dom_element_tag_id(stack[k]) != LXB_TAG_BUTTON
            && is_replaced_tag(lxb_dom_element_tag_id(stack[k]))) {
            cs.replaced_items = cs.display == CSS_DISP_GRID ? 2 : 1;
            cs.display = cs.display_inline ? CSS_DISP_INLINE_BLOCK : CSS_DISP_BLOCK;
            if (cs.display_inline) cs.replaced_items += 2;
            cs.display_inline = 0;
        }
        ua_flow_box(stack[k], &cs, css_computed_font_size_for_tag(&cs, inherited, NULL));
        /* A flex/grid item is blockified (Display 3 2.7). */
        if (cs.display == CSS_DISP_TABLE_CELL && (parent_disp == CSS_DISP_FLEX || parent_disp == CSS_DISP_GRID))
            cs.display = CSS_DISP_BLOCK;
        cs.item_box = (parent_disp == CSS_DISP_FLEX || parent_disp == CSS_DISP_GRID) && !is_out_of_flow(&cs)
                   && cs.display != CSS_DISP_CONTENTS && cs.display != CSS_DISP_NONE && !is_replaced_tag(lxb_dom_element_tag_id(stack[k]));
        /* Margins do not apply to a table cell (CSS 2.1 17.5); a float is none. */
        if (cs.display == CSS_DISP_TABLE_CELL && !is_out_of_flow(&cs) && cs.float_side != CSS_FLOAT_LEFT && cs.float_side != CSS_FLOAT_RIGHT) {
            cs.margin_top = cs.margin_right = cs.margin_bottom = cs.margin_left = 0;
            cs.pct[CSS_PCT_MARGIN_TOP] = cs.pct[CSS_PCT_MARGIN_RIGHT] = 0;
            cs.pct[CSS_PCT_MARGIN_BOTTOM] = cs.pct[CSS_PCT_MARGIN_LEFT] = 0;
            const lxb_dom_node_t *row = ((const lxb_dom_node_t *)stack[k])->parent;
            if (cs.valign == CSS_VA_MIDDLE && parent_disp != CSS_DISP_TABLE_ROW &&
                (row == NULL || row->local_name != LXB_TAG_TR))
                cs.vcenter = 1;             /* a real row aligns its cells itself */
        }
        if (lxb_dom_element_tag_id(stack[k]) == LXB_TAG_FIELDSET)
            ua_fieldset(&cs, css_computed_font_size_for_tag(&cs, inherited, NULL));
        else if (lxb_dom_element_tag_id(stack[k]) == LXB_TAG_LEGEND) {
            const lxb_dom_node_t *up = ((const lxb_dom_node_t *)stack[k])->parent;
            long ph = (up != NULL && up->local_name == LXB_TAG_FIELDSET) ? pv_cache_find(cache, up) : -1;
            int behind = -1;
            for (const lxb_dom_node_t *a = up; ph >= 0 && a != NULL && behind < 0; a = a->parent) {
                long ah = pv_cache_find(cache, a);
                if (ah >= 0) behind = cache->style[ah].background;
            }
            ua_legend(stack[k], &cs, ph >= 0 ? &cache->style[ph] : NULL, behind);
        }
        if (lxb_dom_element_tag_id(stack[k]) == LXB_TAG_CAPTION) {
            const lxb_dom_node_t *up = ((const lxb_dom_node_t *)stack[k])->parent;
            long th = (up != NULL && up->local_name == LXB_TAG_TABLE) ? pv_cache_find(cache, up) : -1;
            ua_caption(&cs, th >= 0 ? &cache->style[th] : NULL);
        }
        if (cs.display == CSS_DISP_INHERIT) {
            cs.display = (css_display)parent_disp;
            cs.display_inline = parent_disp_inline;
        }
        settle_cell_bg((const lxb_dom_node_t *)stack[k], &cs, cache);
        flatten_text_flex(stack[k], &cs, parent_disp);
        if (parent_stretches) blockify_column_item(stack[k], &cs);
        ua_face face = input_face(stack[k], lxb_dom_element_tag_id(stack[k]));
        if (face != UA_FACE_NONE) ua_control_box(&cs, face);
        /* `width: auto` on a control is its own size (HTML 15.5), unless a container stretches it. */
        if (face != UA_FACE_NONE && parent_disp != CSS_DISP_FLEX && parent_disp != CSS_DISP_GRID &&
            (cs.display == CSS_DISP_BLOCK || (pv_generates_items(&cs) && !cs.display_inline)) &&
            cs.width == CSS_LEN_UNSET && cs.pct[CSS_PCT_WIDTH] == 0 && !pseudo_is_oof(&cs))
            cs.width = CSS_LEN_FIT_CONTENT;
        parent_stretches = column_stretches(&cs);
        parent_disp = cs.display;
        parent_disp_inline = cs.display_inline;
        {
            size_t tl = 0;
            const lxb_char_t *tn = lxb_dom_element_local_name(stack[k], &tl);
            char tg[8];
            const char *tagp = NULL;
            if (tn != NULL && tl == 2 && (tn[0] == 'h' || tn[0] == 'H')) {
                tg[0] = 'h'; tg[1] = (char)tn[1]; tg[2] = '\0';
                tagp = tg;
            }
            inherited = css_computed_font_size_for_tag(&cs, inherited, tagp);
        }
        cb_h = pv_resolve_block_sizes(&cs, cb_h);
        cb_h.line_scale = cs.line_scale != 0 ? cs.line_scale : inh_ls;
        cb_h.cq = pv_cq_push(cache, (const lxb_dom_node_t *)stack[k], &cs, cb_h.cq);
        vars = pv_var_push(cache, &own, vars);
        pv_cache_put(cache, (const lxb_dom_node_t *)stack[k], &cs, inherited, vars, cb_h);
    }
    long put = pv_cache_find(cache, node);
    if (put >= 0) return &cache->style[put];
    *scratch = cs;              /* the cache could not take it (OOM): hand back this call's value */
    return scratch;
}

/* The colour an element's generated content paints with: the nearest author `color` on the
 * element or an ancestor (CSS 2.1 12.1: generated content inherits from its element). -1 when
 * none is declared, which leaves the painter's default exactly as before. Bounded walk. */
int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet,
                              pv_style_cache *cache) {
    for (int hop = 0; el != NULL && hop < 4096; ++hop, el = el->parent) {
        if (el->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *cs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)el), sheet, cache);
        if (cs != NULL && cs->color >= 0) return cs->color;
    }
    return -1;
}

css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                                      pv_style_cache *cache) {
    return *cached_element_style_ref(el, sheet, cache);
}

/* The SVG paint the CSS resolved for an inline <svg>, from the element or its
 * nearest declaring ancestor (fill and stroke inherit, SVG 2 13.2), written as
 * root attributes. Empty when nothing is declared, so a plain icon's markup is
 * byte-identical. */
void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet,
                                pv_style_cache *cache, char *out, size_t cap) {
    int fill = -1, stroke = -1, stroke_w = -1;
    int got_fill = 0, got_stroke = 0, got_w = 0;
    lxb_dom_element_t *p = el;
    for (int k = 0; p != NULL && k < PV_FONT_CHAIN_MAX; ++k, p = pv_parent_element(p)) {
        const css_style *cs = cached_element_style_ref(p, sheet, cache);
        if (!got_fill && cs->svg_fill != -1) { fill = cs->svg_fill; got_fill = 1; }
        if (!got_stroke && cs->svg_stroke != -1) { stroke = cs->svg_stroke; got_stroke = 1; }
        if (!got_w && cs->svg_stroke_w >= 0) { stroke_w = cs->svg_stroke_w; got_w = 1; }
        if (got_fill && got_stroke && got_w) break;
    }
    out[0] = '\0';
    size_t n = 0;
    int r;
    if (got_fill) {
        if (fill == CSS_SVG_PAINT_NONE) r = snprintf(out + n, cap - n, " fill=\"none\"");
        else if (fill == CC_COLOR_CURRENT) r = snprintf(out + n, cap - n, " fill=\"currentColor\"");
        else if (fill >= 0) r = snprintf(out + n, cap - n, " fill=\"#%06x\"", (unsigned)fill);
        else r = 0;
        if (r < 0 || (size_t)r >= cap - n) { out[0] = '\0'; return; }
        n += (size_t)r;
    }
    if (got_stroke) {
        if (stroke == CSS_SVG_PAINT_NONE) r = snprintf(out + n, cap - n, " stroke=\"none\"");
        else if (stroke == CC_COLOR_CURRENT) r = snprintf(out + n, cap - n, " stroke=\"currentColor\"");
        else if (stroke >= 0) r = snprintf(out + n, cap - n, " stroke=\"#%06x\"", (unsigned)stroke);
        else r = 0;
        if (r < 0 || (size_t)r >= cap - n) { out[0] = '\0'; return; }
        n += (size_t)r;
    }
    if (got_w) {
        r = snprintf(out + n, cap - n, " stroke-width=\"%g\"", stroke_w / 100.0);
        if (r < 0 || (size_t)r >= cap - n) { out[0] = '\0'; return; }
        n += (size_t)r;
    }
}


/* The text-align of the line an inline-level element sits on: its nearest
 * ancestor that declares one (text-align inherits), 0 (start) at the root.
 * Bounded by the DOM depth and by PV_FONT_CHAIN_MAX. */
static int inherited_line_align(const lxb_dom_node_t *node, const css_sheet *sheet,
                                pv_style_cache *cache) {
    lxb_dom_element_t *p = (node != NULL && node->type == LXB_DOM_NODE_TYPE_ELEMENT)
        ? pv_parent_element(lxb_dom_interface_element((lxb_dom_node_t *)node)) : NULL;
    for (int k = 0; p != NULL && k < PV_FONT_CHAIN_MAX; ++k, p = pv_parent_element(p)) {
        const css_style *ps = cached_element_style_ref(p, sheet, cache);
        if (ps->text_align != CSS_ALIGN_UNSET) return (int)ps->text_align;
    }
    return 0;
}

/* The computed `color` of an element: its own declaration, else its nearest
 * ancestor's (`color` inherits). -1 when no ancestor declares one, which leaves
 * the theme's text colour to the painter. Bounded by PV_FONT_CHAIN_MAX. */
int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                                pv_style_cache *cache) {
    lxb_dom_element_t *p = (node != NULL && node->type == LXB_DOM_NODE_TYPE_ELEMENT)
        ? lxb_dom_interface_element((lxb_dom_node_t *)node) : NULL;
    for (int k = 0; p != NULL && k < PV_FONT_CHAIN_MAX; ++k, p = pv_parent_element(p)) {
        const css_style *ps = cached_element_style_ref(p, sheet, cache);
        if (ps->color >= 0) return ps->color;
    }
    return -1;
}

/* An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3
 * section 2): an atom of its line outside, a flex/grid formatting context inside. */
int pv_generates_items(const css_style *cs) {
    return cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID;
}

int is_inline_container_style(const css_style *cs) {
    /* A float is blockified (CSS 2.1 9.7): it leaves the line it would sit in. */
    if (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) return 0;
    return cs->display_inline
        && (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID);
}

/* A width the author declared: a length, a percentage or an intrinsic keyword. */

/* The parent element's own display is flex or grid (an AUTHOR container, as opposed
 * to the anonymous row synthesised around inline-level siblings). */
int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
                                      pv_style_cache *cache) {
    const lxb_dom_node_t *par = node->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(
        lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
    return pcs->display == CSS_DISP_FLEX || pcs->display == CSS_DISP_GRID;
}

/* What <body> hands over to the canvas and the viewport unless <html> has its own: its
 * background (Backgrounds 3 2.11.2: the painter lays it behind everything) and its overflow
 * (Overflow 3 3.3: the element itself then uses `visible`). Clipping at the body box cut
 * every absolutely positioned part of the page below the in-flow content. */
static void settle_canvas_box(pv_box_def *d, const lxb_dom_node_t *node, const css_style *cs,
                              const css_sheet *sheet, pv_style_cache *cache) {
    if (node == NULL || node->type != LXB_DOM_NODE_TYPE_ELEMENT) return;
    lxb_tag_id_t tag = node_tag(node);
    if (tag != LXB_TAG_BODY && tag != LXB_TAG_HTML) return;
    const css_style *hs = NULL;
    const lxb_dom_node_t *par = node->parent;
    if (tag == LXB_TAG_BODY && par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT)
        hs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
    if (hs == NULL || (hs->overflow_x <= CSS_OF_VISIBLE && hs->overflow_y <= CSS_OF_VISIBLE))
        d->overflow_x = d->overflow_y = CSS_OF_UNSET;
    if (tag == LXB_TAG_BODY && cs->background >= 0)
        d->canvas_bg = !(hs != NULL && (hs->background >= 0 || hs->bg_grad_n >= 2));
}

/* A border, outline or shadow whose colour is undeclared or `currentColor` takes the element's
 * computed `color` (Backgrounds 3 3.1, 7.1), which inherits: the box's own style cannot say it.
 * A box nobody gave a colour keeps -1, the painter's text colour. */
static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                                 const css_sheet *sheet, pv_style_cache *cache) {
    int *const col[5] = { &d->bord_tc, &d->bord_rc, &d->bord_bc, &d->bord_lc, &d->outline_color };
    const int width[5] = { d->bord_tw, d->bord_rw, d->bord_bw, d->bord_lw, d->outline_w };
    int known = 0, cur = -1;
    for (int k = 0; k < 5; ++k) {
        if (width[k] <= 0 || (*col[k] != -1 && *col[k] != CC_COLOR_CURRENT)) continue;
        if (!known) { cur = inherited_text_color(node, sheet, cache); known = 1; }
        *col[k] = cur;
    }
}

int clears_floats(const css_style *cs) {
    return cs->clear == CSS_CLEAR_LEFT || cs->clear == CSS_CLEAR_RIGHT || cs->clear == CSS_CLEAR_BOTH;
}

int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache) {
    const css_style *cs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, cache);
    if (!clears_floats(cs) || cs->display == CSS_DISP_NONE || is_out_of_flow(cs) ||
        cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) return 0;
    return cs->clear;
}

/* pv_box_def.holds_floats of node. */
static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                           const css_sheet *sheet, pv_style_cache *cache) {
    if (node->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    if (cs->display == CSS_DISP_FLEX && flex_column_flows_as_block(node, cs, sheet, cache)) return 3;
    /* A float's own height comes from its band: its box must not push the flow below it. */
    if (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) return 0;
    if (cs->overflow_x > CSS_OF_VISIBLE || cs->overflow_y > CSS_OF_VISIBLE ||
        cs->display == CSS_DISP_INLINE_BLOCK || cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID ||
        cs->display == CSS_DISP_TABLE || (cs->display == CSS_DISP_UNSET && node_tag(node) == LXB_TAG_TABLE) ||
        is_out_of_flow(cs) ||
        parent_is_author_container(node, sheet, cache)) return 2;
    if (cs->content_after_on || cs->content_after_str[0] != '\0') {
        css_style ps = cached_pseudo_style(lxb_dom_interface_element((lxb_dom_node_t *)node), sheet,
                                           cache, CSS_PSEUDO_AFTER);
        return clears_floats(&ps) && !pseudo_is_oof(&ps) && ps.display != CSS_DISP_UNSET &&
               ps.display != CSS_DISP_NONE && ps.display != CSS_DISP_INLINE && ps.display != CSS_DISP_INLINE_BLOCK;
    }
    for (const lxb_dom_node_t *c = node->last_child; c != NULL; c = c->prev) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT && !text_node_is_blank(c)) return 0;
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        return clears_floats(cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache));
    }
    return 0;
}

int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                         double font_px, const css_sheet *sheet, pv_style_cache *cache) {
    size_t before = r->count;
    int id = box_reg_id(r, node, cs, font_px);
    /* `background-color: currentColor` is the element's own computed colour --
     * inherited when it declares none (every hamburger bar and divider drawn as
     * a coloured empty box). A box cannot know it from its style alone. */
    if (id >= 0 && r->count > before && cs->background == CC_COLOR_CURRENT) {
        int cur = inherited_text_color(node, sheet, cache);
        r->def[id].bg_rgb = cur >= 0 ? cur : 0x000000;      /* nobody declared one: the initial colour */
    }
    if (id >= 0 && r->count > before) settle_current_color(&r->def[id], node, sheet, cache);
    if (id >= 0 && r->count > before && cs->display == CSS_DISP_INLINE_BLOCK)
        r->def[id].line_align = inherited_line_align(node, sheet, cache);
    if (id >= 0 && r->count > before && node->type == LXB_DOM_NODE_TYPE_ELEMENT &&
        (node_tag(node) == LXB_TAG_BUTTON || node_tag(node) == LXB_TAG_INPUT ||
         node_tag(node) == LXB_TAG_SELECT) &&
        cs->display != CSS_DISP_FLEX && cs->display != CSS_DISP_GRID)
        r->def[id].vcenter = 1;
    if (id >= 0 && r->count > before && cs->vcenter) r->def[id].vcenter = 1;
    /* A styled control is an inline-block (HTML Rendering 15.5): it shrinks to its content
     * instead of filling the line like a block. */
    if (id >= 0 && r->count > before && node->type == LXB_DOM_NODE_TYPE_ELEMENT &&
        (node_tag(node) == LXB_TAG_INPUT || node_tag(node) == LXB_TAG_SELECT ||
         node_tag(node) == LXB_TAG_TEXTAREA) &&
        (cs->display == CSS_DISP_UNSET || cs->display == CSS_DISP_INLINE)) {
        r->def[id].display = CSS_DISP_INLINE_BLOCK;
        r->def[id].line_align = inherited_line_align(node, sheet, cache);
    }
    /* The hypothetical box that decides an out-of-flow box's static position keeps the
     * element's own display (CSS 2.1 10.3.7): inline-level stays on the line. */
    if (id >= 0 && r->count > before && is_out_of_flow(cs))
        r->def[id].oof_inline = cs->display == CSS_DISP_INLINE ||
                                cs->display == CSS_DISP_INLINE_BLOCK ||
                                is_inline_container_style(cs) ||
                                (cs->display == CSS_DISP_UNSET && !is_block_tag(node_tag(node)));
    /* An inline-level flex/grid container with `width:auto` shrinks to fit like an
     * inline-block (CSS 2.1 10.3.9) -- unless it is a flex/grid ITEM, which is
     * blockified (Display 3 2.7) and sized by its container. */
    if (id >= 0 && r->count > before && is_inline_container_style(cs)
        && !is_out_of_flow(cs) && !css_width_declared(cs)
        && !parent_is_author_container(node, sheet, cache)) {
        r->def[id].box_w_intrinsic = 1;
        r->def[id].line_align = inherited_line_align(node, sheet, cache);
    }
    /* A FLOATED flex/grid container with `width:auto` shrinks to fit as well (CSS 2.1
     * 10.3.5) and sits at the edge of its side. The container path lays it out as a
     * block, so the float's side travels as the box's line alignment. */
    if (id >= 0 && r->count > before
        && (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID)
        && (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT)
        && cs->position != CSS_POS_ABSOLUTE && cs->position != CSS_POS_FIXED
        && !css_width_declared(cs)
        && !parent_is_author_container(node, sheet, cache)) {
        r->def[id].box_w_intrinsic = 1;
        r->def[id].line_align = (cs->float_side == CSS_FLOAT_RIGHT) ? CSS_ALIGN_RIGHT
                                                                    : CSS_ALIGN_LEFT;
    }
    /* A float is a block whatever its display says (CSS 2.1 9.7): never an atom of a line. */
    if (id >= 0 && r->count > before && cs->display == CSS_DISP_INLINE_BLOCK
        && cs->position != CSS_POS_ABSOLUTE && cs->position != CSS_POS_FIXED
        && (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT))
        r->def[id].display = CSS_DISP_BLOCK;
    if (id >= 0 && r->count > before) r->def[id].holds_floats = contains_floats(node, cs, sheet, cache);
    if (id >= 0 && r->count > before) settle_canvas_box(&r->def[id], node, cs, sheet, cache);
    if (id >= 0 && r->count > before) {
        int grow = 0;
        r->def[id].col_mauto = col_free_share(node, cs, sheet, cache, &grow);
        r->def[id].col_grow = grow;
    }
    return id;
}


/* The ::before/::after generated box's style of el (spec/page_view.md "Cajas
 * generadas"): resolved against el's computed font-size and custom properties,
 * which the generated box inherits. Not memoized -- only elements whose cascade
 * already said `content` generates a box ask. */
css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                                     pv_style_cache *cache, int which) {
    (void)cached_element_style_ref(el, sheet, cache);
    long h = pv_cache_find(cache, (const lxb_dom_node_t *)el);
    double fs = (h >= 0) ? cache->font_size[h] : CL_INITIAL_FONT_SIZE;
    const cvr_chain *vars = (h >= 0) ? cache->vars[h] : NULL;
    css_style ps = cch_pseudo_style(el, sheet, which, fs, vars, pv_cached_line_scale(cache, (const lxb_dom_node_t *)el));
    css_inherit_from(&ps, h >= 0 ? &cache->style[h] : NULL);
    /* currentColor of the generated box, resolved here for every caller: read as "no background" it
     * hid the masked icons that buttons are drawn with. */
    if (ps.background == CC_COLOR_CURRENT) {
        int cur = ps.color >= 0 ? ps.color : inherited_text_color((const lxb_dom_node_t *)el, sheet, cache);
        ps.background = cur >= 0 ? cur : 0x000000;
    }
    return ps;
}

/* True iff the element itself is out of flow (position:absolute/fixed) or
 * descends from one. Such a subtree is removed from normal flow (CSS 2.1
 * 9.7): its runs carry no block_break and no container membership effects,
 * or every flex item holding one (a corner badge, an overlay title) splits
 * its row band into one line per item. Boxes cannot answer this: an
 * undecorated abspos element registers no box, so a box-chain walk misses
 * the whole subtree -- hence an explicit element-derived flag (pv_run.
 * oof_subtree). Walks to the document root; each level is style-cached, so
 * repeated queries over one page stay linear. */
int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv_style_cache *cache) {
    for (const lxb_dom_node_t *p = el; p != NULL; p = p->parent) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element(
            (lxb_dom_node_t *)p), sheet, cache);
        if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED)
            return 1;
    }
    return 0;
}

static int px_or_0(int v) { return (v > 0 && v <= CSS_LEN_MAX) ? v : 0; }

/* Overrides the intrinsic dimensions of a replaced element (iw, ih) with the
 * element's OWN resolved CSS width/height when each is a positive px. auto,
 * percent and unset are left untouched: percent has no containing block in this
 * flat model, and auto keeps the intrinsic/attribute size (so the common
 * `img{max-width:100%;height:auto}` rule does not disturb it). This is layout,
 * not author colour, so it applies unconditionally (CLAUDE.md: layout != style).
 * An author rule therefore wins over the width/height presentation attribute,
 * matching the browser cascade. Regression it fixes: inline icons drawn at their
 * viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet,
                                    pv_style_cache *cache, int *iw, int *ih) {
    const css_style *own = cached_element_style_ref(el, sheet, cache);
    int aw = *iw, ah = *ih;                       /* the attributes (or -1) */
    int ex = 0, ey = 0;                           /* what a border-box size holds besides the content */
    if (own->box_sizing == CSS_BOXS_BORDER) {
        ex = px_or_0(own->pad_left) + px_or_0(own->pad_right)
           + px_or_0(own->border_left_width) + px_or_0(own->border_right_width);
        ey = px_or_0(own->pad_top) + px_or_0(own->pad_bottom)
           + px_or_0(own->border_top_width) + px_or_0(own->border_bottom_width);
    }
    if (own->width  > 0 && own->width  <= CSS_LEN_MAX) *iw = own->width  > ex ? own->width  - ex : 1;
    if (own->height > 0 && own->height <= CSS_LEN_MAX) *ih = own->height > ey ? own->height - ey : 1;
    /* An author `auto` outranks the width/height attributes (zero-specificity hints,
     * HTML 15.4.3). What the attributes still give is the aspect-ratio hint: one axis
     * declared and the other auto keeps their ratio (`img{height:auto}` beside
     * width=640 height=480 stays 480); both auto is the image's natural size. */
    if (own->width_auto && own->height_auto) {
        *iw = -1;
        *ih = -1;
    } else if (own->height_auto) {
        *ih = (aw > 0 && ah > 0 && *iw > 0) ? (int)((long)*iw * ah / aw) : -1;
    } else if (own->width_auto) {
        *iw = (aw > 0 && ah > 0 && *ih > 0) ? (int)((long)*ih * aw / ah) : -1;
    }
}

void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih) {
    const css_style *own = cached_element_style_ref(el, sheet, cache);
    if (*iw == 0 || (own->width == 0 && own->pct[CSS_PCT_WIDTH] == 0 && !own->width_auto)) *iw = 1;
    if (*ih == 0 || (own->height == 0 && own->pct[CSS_PCT_HEIGHT] == 0 && !own->height_auto)) *ih = 1;
}

/* 1 when the element's height is a CSS px length (apply_css_replaced_size took it). */
int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                                pv_style_cache *cache) {
    const css_style *own = cached_element_style_ref(el, sheet, cache);
    return own->height > 0 && own->height <= CSS_LEN_MAX;
}

/* Content width (px) of the containing block for a replaced element that has NO
 * intrinsic pixel size -- specifically a viewBox-only <svg>: the CONTENT width of its
 * nearest ancestor (up to base) that sets a definite px `width`. Returns 0 when none
 * does, so an unconstrained element keeps size 0 and fills the available content width
 * at render, exactly as before.
 *
 * Why: per CSS 2.1 an <svg> with only a viewBox has no intrinsic width/height, so its
 * used width is 100% of its containing block and its height follows the viewBox ratio
 * (Firefox does exactly this). Freedom previously treated the viewBox extent as
 * intrinsic px, so an icon in `a{width:1.25rem}` (viewBox 0 260 1792 1260) ballooned to
 * hundreds of px instead of 20 -- the dominant break on slashdot's social bar. Only
 * definite px widths qualify: `auto`/unset carry no constraint, and a `%` width is
 * unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the near-universal reset) is honoured so the child fills the true content box. */
int nearest_ancestor_content_width(const lxb_dom_node_t *n,
                                          const lxb_dom_node_t *base,
                                          const css_sheet *sheet,
                                          pv_style_cache *cache) {
    const lxb_dom_node_t *stop = (base != NULL) ? base->parent : NULL;
    for (const lxb_dom_node_t *p = (n != NULL) ? n->parent : NULL;
         p != NULL && p != stop; p = p->parent) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
        const css_style *st = cached_element_style_ref(el, sheet, cache);
        if (st->width > 0 && st->width <= CSS_LEN_MAX) {
            int w = st->width;
            if (st->box_sizing == CSS_BOXS_BORDER) {
                int pl = (st->pad_left  > 0) ? st->pad_left  : 0;
                int pr = (st->pad_right > 0) ? st->pad_right : 0;
                int bl = (st->border_left_width  > 0) ? st->border_left_width  : 0;
                int br = (st->border_right_width > 0) ? st->border_right_width : 0;
                w -= pl + pr + bl + br;
            }
            return (w > 0) ? w : 0;
        }
    }
    return 0;
}

/* The height a percentage of n's containing block resolves against, in px, or 0 when it is not
 * definite (CSS 2.1 10.5: against an auto height a percentage computes to auto). An ancestor with a
 * px height answers (its content box; under border-box minus padding and borders); one with a
 * percentage height scales its own reference, which for an absolutely positioned one is the padding
 * box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefinite. */
static int definite_height_from(const lxb_dom_node_t *p, const lxb_dom_node_t *stop, int padding_box,
                                const css_sheet *sheet, pv_style_cache *cache) {
    double f = 1.0;
    for (int guard = 0; p != NULL && p != stop && guard < 256; ++guard) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) { p = p->parent; continue; }
        lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
        const css_style *st = cached_element_style_ref(el, sheet, cache);
        int pt = st->pad_top > 0 ? st->pad_top : 0, pb = st->pad_bottom > 0 ? st->pad_bottom : 0;
        int bt = st->border_top_width > 0 ? st->border_top_width : 0;
        int bb = st->border_bottom_width > 0 ? st->border_bottom_width : 0;
        if (st->pct[CSS_PCT_HEIGHT] == 0 && st->height > 0 && st->height <= CSS_LEN_MAX) {
            double h = (double)st->height;
            if (st->box_sizing == CSS_BOXS_BORDER) h -= pt + pb + bt + bb;
            if (padding_box) h += pt + pb;
            return h > 0.0 ? (int)lround(f * h) : 0;
        }
        if (st->pct[CSS_PCT_HEIGHT] <= 0 || st->height > 0) return 0;   /* auto, or a calc() mix */
        f *= (double)st->pct[CSS_PCT_HEIGHT] / 1000.0;
        if (st->position == CSS_POS_FIXED) return 0;
        padding_box = (st->position == CSS_POS_ABSOLUTE);
        p = p->parent;
        if (padding_box) {   /* its containing block: the nearest positioned ancestor */
            while (p != NULL && p != stop) {
                if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
                    const css_style *a = cached_element_style_ref(
                        lxb_dom_interface_element((lxb_dom_node_t *)p), sheet, cache);
                    if (a->position == CSS_POS_RELATIVE || a->position == CSS_POS_ABSOLUTE
                        || a->position == CSS_POS_FIXED || a->position == CSS_POS_STICKY) break;
                }
                p = p->parent;
            }
        }
    }
    return 0;
}

int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                                     const css_sheet *sheet, pv_style_cache *cache) {
    if (n == NULL) return 0;
    return definite_height_from(n->parent, (base != NULL) ? base->parent : NULL, 0, sheet, cache);
}

/* A percentage attribute value (`100%`, `50.5%`) in per-mille, or 0 when it is not one. */
int parse_pct_attr(const lxb_char_t *s, size_t len) {
    if (s == NULL || len == 0) return 0;
    size_t i = 0;
    while (i < len && (s[i] == ' ' || s[i] == '\t')) ++i;
    double v = 0.0, frac = 0.0, scale = 1.0;
    int digits = 0;
    for (; i < len && s[i] >= '0' && s[i] <= '9' && v < 1e6; ++i, ++digits) v = v * 10.0 + (s[i] - '0');
    if (i < len && s[i] == '.') {
        for (++i; i < len && s[i] >= '0' && s[i] <= '9'; ++i, ++digits) { scale /= 10.0; frac += (s[i] - '0') * scale; }
    }
    if (digits == 0 || i >= len || s[i] != '%') return 0;
    double pm = (v + frac) * 10.0;
    return pm >= 1.0 && pm <= 1e7 ? (int)lround(pm) : 0;
}

/* Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify.
 * Unset / start / unknown all fall to FX_JUSTIFY_START (the default). */
int css_to_fx_justify(css_justify j) {
    switch (j) {
        case CSS_JUSTIFY_END:           return FX_JUSTIFY_END;
        case CSS_JUSTIFY_CENTER:        return FX_JUSTIFY_CENTER;
        case CSS_JUSTIFY_SPACE_BETWEEN: return FX_JUSTIFY_SPACE_BETWEEN;
        case CSS_JUSTIFY_SPACE_AROUND:  return FX_JUSTIFY_SPACE_AROUND;
        case CSS_JUSTIFY_SPACE_EVENLY:  return FX_JUSTIFY_SPACE_EVENLY;
        case CSS_JUSTIFY_START:
        case CSS_JUSTIFY_UNSET:
        default:                        return FX_JUSTIFY_START;
    }
}

const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n) {
    long h = pv_cache_find(c, n);
    return (h >= 0) ? c->vars[h] : NULL;
}
