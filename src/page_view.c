/*
 * page_view — the page view model and its builders (include/page_view.h,
 * spec/page_view.md): the pv_view setters, UTF-8 sanitising, the public build
 * entry points, the CSS counters pre-pass and the computed-style bridge.
 */

#define _POSIX_C_SOURCE 200809L

#include "page_view_internal.h"
#include "flat_tree.h"
#include "webfont.h"
#include "css_import.h"
#include "style_set.h"

pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                        int prefers_dark, pv_view **out);
pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                          int prefers_dark, const char *extern_css, size_t extern_len,
                          int viewport_w, pv_view **out);
pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                          int prefers_dark, const char *extern_css, size_t extern_len,
                          int viewport_w, shc_cache *sheets, pv_view **out);
pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      int prefers_dark, const char *extern_css, size_t extern_len,
                      int viewport_w, shc_cache *sheets, pv_cq_src *cq, pv_view **out);
pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                                    const char *extern_css, size_t extern_len,
                                    int viewport_w, shc_cache *sheets);


/* Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one declaration
 * gets. Clamping BEFORE the cast keeps the conversion defined for any input
 * (a double past INT_MAX is undefined behaviour when cast directly). */
int round_font(double units) {
    if (!(units > (double)CSS_FONT_SCALE_MIN)) return CSS_FONT_SCALE_MIN;
    if (units > (double)CSS_FONT_SCALE_MAX) return CSS_FONT_SCALE_MAX;
    return (int)(units + 0.5);
}

/* --- UTF-8 sanitisation (cairo rejects invalid UTF-8; legacy-encoded pages
 * carry bytes that are invalid UTF-8). Mirrors browser.c's sanitiser; kept local
 * so page_view stays self-contained. Valid UTF-8 passes through; a byte that is
 * not part of a valid sequence is reinterpreted as Windows-1252 (a superset of
 * Latin-1) and re-emitted as UTF-8, recovering accents instead of dropping to '?'.
 * Output may be longer than the input (a single byte >=0x80 -> up to 3 UTF-8
 * bytes), so the caller sizes for 3x. --- */


/* Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80). 0xA0..
 * 0xFF map identically to Latin-1 (code point == byte). 0x80..0x9F carry the
 * Windows-1252 printable glyphs; the five undefined positions return 0 (the caller
 * emits '?'). */
static unsigned int cp1252_to_ucs(unsigned char c) {
    static const unsigned short hi[32] = {
        0x20AC, 0x0000, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021,
        0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0x0000, 0x017D, 0x0000,
        0x0000, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014,
        0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0x0000, 0x017E, 0x0178
    };
    if (c < 0x80) return c;
    if (c < 0xA0) return hi[c - 0x80];
    return c; /* 0xA0..0xFF: Latin-1 == Unicode code point */
}

/* Encodes a BMP scalar (<= 0xFFFF, which covers all Windows-1252 targets) as
 * UTF-8 into out (up to 3 bytes); returns the byte count written. */
static size_t utf8_encode(unsigned int cp, char *out) {
    if (cp < 0x80) { out[0] = (char)cp; return 1; }
    if (cp < 0x800) {
        out[0] = (char)(0xC0 | (cp >> 6));
        out[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    }
    out[0] = (char)(0xE0 | (cp >> 12));
    out[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
    out[2] = (char)(0x80 | (cp & 0x3F));
    return 3;
}

static char *utf8_sanitized_dup(const char *s) {
    if (s == NULL) return NULL;
    size_t n = strlen(s);
    if (n == (size_t)-1 || n > (size_t)-1 / 3) return NULL;
    char *d = (char *)malloc(3 * n + 1); /* worst case: every byte -> 3-byte UTF-8 */
    if (d == NULL) return NULL;
    size_t i = 0, o = 0;
    while (i < n) {
        unsigned char c = (unsigned char)s[i];
        size_t L = utf8_seq_len(c);
        int ok = (L >= 1 && i + L <= n);
        for (size_t k = 1; ok && k < L; ++k) {
            if (((unsigned char)s[i + k] & 0xC0) != 0x80) ok = 0;
        }
        if (ok && L == 3 && c == 0xE0 && (unsigned char)s[i + 1] < 0xA0) ok = 0;
        if (ok && L == 3 && c == 0xED && (unsigned char)s[i + 1] > 0x9F) ok = 0;
        if (ok && L == 4 && c == 0xF0 && (unsigned char)s[i + 1] < 0x90) ok = 0;
        if (ok && L == 4 && c == 0xF4 && (unsigned char)s[i + 1] > 0x8F) ok = 0;
        if (ok) {
            for (size_t k = 0; k < L; ++k) d[o++] = s[i + k];
            i += L;
        } else {
            /* Not valid UTF-8: treat the lone byte as Windows-1252. Undefined
             * positions (cp == 0) keep the legacy '?' fallback. */
            unsigned int cp = cp1252_to_ucs(c);
            if (cp == 0) d[o++] = '?';
            else o += utf8_encode(cp, d + o);
            i += 1;
        }
    }
    d[o] = '\0';
    return d;
}

char *dup_n(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL; /* guard: n+1 would overflow to 0 */
    char *d = (char *)malloc(n + 1);
    if (d == NULL) return NULL;
    if (n != 0 && s != NULL) memcpy(d, s, n);
    d[n] = '\0';
    return d;
}

/* --- public: model --- */

/* Common field initialization shared by all append helpers. Keeps the three
 * constructors DRY and guarantees every run starts from the same sentinel state
 * (including the Stage 0 node_id and the Step D block_id). */
static void run_init_common(pv_run *r) {
    r->kind = PV_TEXT;
    r->heading = 0;
    r->block_break = 0;
    r->text = NULL;
    r->href = NULL;
    r->src = NULL;
    r->poster_src = NULL;
    r->img_w = -1;
    r->img_h = -1;
    r->img_h_css = 0;
    r->img_strut = 0;
    r->img_inline = 0;
    r->img_lazy = 0;
    r->bold = 0;
    r->italic = 0;
    r->indent = 0;
    r->fg_rgb = -1;
    r->bg_rgb = -1;
    r->text_align = 0;
    r->font_scale = 0;
    r->text_underline_offset = CSS_LEN_UNSET;
    r->font_abs = 0;
    r->line_scale = 0;
    r->text_decoration = -1;
    r->font_family = 0;
    r->fontface = 0u;
    r->weight = 0;
    r->text_transform = 0;
    r->letter_spacing = PV_LEN_UNSET;
    r->word_spacing = PV_LEN_UNSET;
    r->rel_dx = 0; r->rel_dy = 0;
    r->shadow_dx = 0;
    r->shadow_dy = 0;
    r->shadow_color = -1;
    r->opacity = -1;
    r->valign = 0;
    r->text_indent = PV_LEN_UNSET;
    r->white_space = 0;
    r->text_balance = 0;
    r->unselectable = 0;
    r->tab_size = 0;
    r->direction = 0;
    r->font_variant = 0;
    r->list_style_pos = 0;
    r->marker_len = 0;
    r->marker_rgb = -1;
    r->text_overflow = 0;
    r->word_break = 0;
    r->visibility = 0;
    r->image_rendering = 0;
    r->caret_color = -1;
    r->object_fit = 0;
    r->object_pos = 0;
    r->grad_text_n = 0;
    r->grad_text_angle = 0;
    for (int gt = 0; gt < 4; ++gt) r->grad_text_c[gt] = -1;
    r->cont_id = -1;
    r->cont_display = 0;
    r->cont_gap = 0;
    r->cont_justify = 0;
    r->cont_cols = 0;
    r->cont_box_id = -1;
    for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) r->cont_col_w[gk] = 0;
    r->grid_span = 0;
    r->row_span = 0;
    r->grid_row_start = -1;
    r->grid_col_start = -1;
    r->flex_grow = -1;
    r->flex_shrink = -1;
    r->flex_basis = CSS_LEN_UNSET;
    r->flex_order = CSS_LEN_UNSET;
    r->flex_direction = 0;
    r->cont_item = -1;
    r->cont_wrap = 0;
    r->cont_row_gap = -1;
    r->cont_align_items = 0;
    r->flex_align_self = 0;
    r->flex_mauto = 0;
    r->float_side = 0;
    r->float_id = -1;
    r->float_clear = 0;
    r->clear_before = 0;
    r->strut_fs = 0; r->strut_lh = 0; r->strut_family = PV_STRUT_OWN_FONT; r->strut_face = 0u;
    r->float_ml = 0;
    r->float_ml_pct = 0;
    r->float_box = -1;
    r->float_ow = 0;
    r->float_ow_pct = 0;
    r->float_obox = -1;
    r->float_mr = 0;
    r->float_mr_pct = 0;
    r->float_oid = -1;
    r->float_oside = 0;
    r->float_oml = 0;
    r->float_oml_pct = 0;
    r->float_omr = 0;
    r->float_omr_pct = 0;
    r->box_l = 0;
    r->box_r = 0;
    r->box_w = 0;
    r->box_center = 0;
    r->box_mt = PV_LEN_UNSET;
    r->box_mb = PV_LEN_UNSET;
    r->box_w_pct = 0;
    r->box_l_pct = 0;
    r->box_r_pct = 0;
    r->box_mt_pct = 0;
    r->box_mb_pct = 0;
    r->ua_tag = BX_UA_NONE;
    r->node_id = DOM_NODE_NONE;
    r->oof_subtree = 0;
    r->br_line = 0;
    r->block_node = DOM_NODE_NONE;
    r->justify_self = CSS_AK_UNSET;
    r->block_id = -1;
    r->own_box_id = -1;
    r->ph_color = PV_PH_THEME;
    r->ctl_cols = 0; r->ctl_rows = 0;
    r->ctl_bare = 0;
    r->ctl_dark = 0;
    r->ctl_lock = 0;
    r->bg_inline = 0;
    r->input_type = 0;
    r->name = NULL;
    r->value = NULL;
    r->form_id = -1;
    r->form_method = PV_METHOD_GET;
    r->checked = -1;
    r->select_opts = NULL;
    r->font_list = NULL;
}

static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k) {
    uintptr_t x = (uintptr_t)k;
    x ^= x >> 17;
    x *= (uintptr_t)0x9E3779B97F4A7C15ull;
    x ^= x >> 29;
    size_t i = (size_t)x & (m->cap - 1);
    while (m->key[i] != NULL && m->key[i] != k) i = (i + 1) & (m->cap - 1);
    return i;
}

int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out) {
    if (m->cap == 0) return 0;
    size_t i = pv_ptrmap_slot(m, k);
    if (m->key[i] == NULL) return 0;
    *out = m->val[i];
    return 1;
}

void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v) {
    if ((m->n + 1) * 2 > m->cap) {
        size_t nc = m->cap ? m->cap * 2 : 64;
        pv_ptrmap g = { (const void **)calloc(nc, sizeof(void *)),
                        (int *)calloc(nc, sizeof(int)), nc, 0 };
        if (g.key == NULL || g.val == NULL) { free(g.key); free(g.val); return; }
        for (size_t i = 0; i < m->cap; ++i) {
            if (m->key[i] == NULL) continue;
            size_t j = pv_ptrmap_slot(&g, m->key[i]);
            g.key[j] = m->key[i];
            g.val[j] = m->val[i];
            ++g.n;
        }
        free(m->key);
        free(m->val);
        *m = g;
    }
    size_t i = pv_ptrmap_slot(m, k);
    if (m->key[i] == NULL) { m->key[i] = k; ++m->n; }
    m->val[i] = v;
}

void pv_ptrmap_free(pv_ptrmap *m) {
    free(m->key);
    free(m->val);
    m->key = NULL; m->val = NULL; m->cap = 0; m->n = 0;
}

static int pv_node_map_init(pv_node_map *m) {
    m->nodes = (const lxb_dom_node_t **)calloc(PV_NODE_MAP_INIT_CAP, sizeof *m->nodes);
    if (m->nodes == NULL) return -1;
    m->count = 0;
    m->cap = PV_NODE_MAP_INIT_CAP;
    m->index = (pv_ptrmap){ NULL, NULL, 0, 0 };
    m->explicit_ids = 0;
    return 0;
}

void pv_node_map_free(pv_node_map *m) {
    if (m == NULL) return;
    free(m->nodes);
    m->nodes = NULL;
    m->count = m->cap = 0;
    pv_ptrmap_free(&m->index);
}

/* Records an element node in document order. Returns its id, or DOM_NODE_NONE on
 * overflow (anti-DoS: a hostile document with too many elements still renders, but
 * without stable ids for the overflow nodes). */
static dom_node_id pv_node_map_add(pv_node_map *m, const lxb_dom_node_t *node,
                                   const pv_node_ids *ids) {
    if (m->count >= m->cap) {
        size_t ncap = m->cap * 2;
        const lxb_dom_node_t **grown =
            (const lxb_dom_node_t **)realloc(m->nodes, ncap * sizeof *grown);
        if (grown == NULL) return DOM_NODE_NONE;
        m->nodes = grown;
        m->cap = ncap;
    }
    dom_node_id id = (dom_node_id)m->count;
    m->nodes[m->count++] = node;
    if (ids != NULL && ids->id_of != NULL) {
        /* The live handle; an element the resolver does not know stays unmapped, so
         * it never answers to another element's id. */
        id = ids->id_of(ids->ctx, node);
        if (id != DOM_NODE_NONE && id <= (dom_node_id)INT_MAX)
            pv_ptrmap_put(&m->index, node, (int)id);
        return id;
    }
    if (m->count <= (size_t)INT_MAX) pv_ptrmap_put(&m->index, node, (int)id);
    return id;
}

/* Looks up the document-order id of an element node. Returns DOM_NODE_NONE if the
 * node was not recorded (e.g. overflow or a node from outside the indexed tree). */
dom_node_id pv_node_map_id(const pv_node_map *m, const lxb_dom_node_t *node) {
    if (m == NULL || node == NULL) return DOM_NODE_NONE;
    int id = -1;
    if (pv_ptrmap_get(&m->index, node, &id)) return (dom_node_id)id;
    /* The index is complete unless an insert hit OOM; only then scan. With resolver
     * ids the scan's ordinal would be a foreign id: unmapped stays unmapped. */
    if (m->explicit_ids || m->index.n == m->count) return DOM_NODE_NONE;
    for (size_t i = 0; i < m->count; ++i) {
        if (m->nodes[i] == node) return (dom_node_id)i;
    }
    return DOM_NODE_NONE;
}

/* Builds a document-order map of all element nodes under root. Returns 0, or -1 on
 * allocation failure. */
int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             const pv_node_ids *ids) {
    if (pv_node_map_init(m) != 0) return -1;
    m->explicit_ids = (ids != NULL && ids->id_of != NULL);
    for (const lxb_dom_node_t *n = root; n != NULL; n = node_next((lxb_dom_node_t *)n, root)) {
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT)
            (void)pv_node_map_add(m, n, ids);
    }
    return 0;
}

pv_view *pv_new(void) {
    return (pv_view *)calloc(1, sizeof(pv_view));
}

pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    const char *text, const char *href) {
    if (v == NULL || text == NULL) return PV_ERR_NULL_ARG;

    if (v->count == v->cap) {
        size_t ncap = v->cap ? v->cap * 2 : 32;
        pv_run *grown = (pv_run *)realloc(v->runs, ncap * sizeof *grown);
        if (grown == NULL) return PV_ERR_OOM;
        v->runs = grown;
        v->cap = ncap;
    }

    char *t = utf8_sanitized_dup(text);
    if (t == NULL) return PV_ERR_OOM;
    char *h = NULL;
    if (href != NULL) {
        h = dup_n(href, strlen(href));
        if (h == NULL) { free(t); return PV_ERR_OOM; }
    }

    pv_run *r = &v->runs[v->count++];
    run_init_common(r);
    r->kind = kind;
    r->heading = heading;
    r->block_break = block_break;
    r->text = t;
    r->href = h;
    r->src = NULL;
    r->poster_src = NULL;
    r->img_w = -1;
    r->img_h = -1;
    r->img_h_css = 0;
    r->img_strut = 0;
    return PV_OK;
}

pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          const char *alt, const char *src, int w, int h) {
    if (v == NULL || src == NULL) return PV_ERR_NULL_ARG;

    if (v->count == v->cap) {
        size_t ncap = v->cap ? v->cap * 2 : 32;
        pv_run *grown = (pv_run *)realloc(v->runs, ncap * sizeof *grown);
        if (grown == NULL) return PV_ERR_OOM;
        v->runs = grown;
        v->cap = ncap;
    }

    char *t = utf8_sanitized_dup(alt != NULL ? alt : "");
    if (t == NULL) return PV_ERR_OOM;
    char *s = utf8_sanitized_dup(src);
    if (s == NULL) { free(t); return PV_ERR_OOM; }

    pv_run *r = &v->runs[v->count++];
    run_init_common(r);
    r->kind = PV_IMAGE;
    r->heading = heading;
    r->block_break = block_break;
    r->text = t;
    r->src = s;
    r->poster_src = NULL;
    r->img_w = w;
    r->img_h = h;
    return PV_OK;
}

pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_input_type input_type, const char *text,
                          const char *name, const char *value,
                          const char *action, int form_id, int method) {
    if (v == NULL) return PV_ERR_NULL_ARG;

    if (v->count == v->cap) {
        size_t ncap = v->cap ? v->cap * 2 : 32;
        pv_run *grown = (pv_run *)realloc(v->runs, ncap * sizeof *grown);
        if (grown == NULL) return PV_ERR_OOM;
        v->runs = grown;
        v->cap = ncap;
    }

    /* text is display (placeholder/label) -> UTF-8 sanitised; name/value/action are
     * submitted/resolved bytes -> copied verbatim. */
    char *t = utf8_sanitized_dup(text != NULL ? text : "");
    if (t == NULL) return PV_ERR_OOM;
    char *nm = (name != NULL) ? dup_n(name, strlen(name)) : NULL;
    if (name != NULL && nm == NULL) { free(t); return PV_ERR_OOM; }
    char *vl = (value != NULL) ? dup_n(value, strlen(value)) : NULL;
    if (value != NULL && vl == NULL) { free(t); free(nm); return PV_ERR_OOM; }
    char *ac = (action != NULL) ? dup_n(action, strlen(action)) : NULL;
    if (action != NULL && ac == NULL) { free(t); free(nm); free(vl); return PV_ERR_OOM; }

    pv_run *r = &v->runs[v->count++];
    run_init_common(r);
    r->kind = PV_INPUT;
    r->heading = heading;
    r->block_break = block_break;
    r->text = t;
    r->href = ac;
    r->input_type = (int)input_type;
    r->name = nm;
    r->value = vl;
    r->form_id = form_id;
    r->form_method = method;
    return PV_OK;
}

pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          const char *alt, const char *src,
                          const char *poster, int w, int h) {
    if (v == NULL || src == NULL) return PV_ERR_NULL_ARG;

    if (v->count == v->cap) {
        size_t ncap = v->cap ? v->cap * 2 : 32;
        pv_run *grown = (pv_run *)realloc(v->runs, ncap * sizeof *grown);
        if (grown == NULL) return PV_ERR_OOM;
        v->runs = grown;
        v->cap = ncap;
    }

    char *t = utf8_sanitized_dup(alt != NULL ? alt : "");
    if (t == NULL) return PV_ERR_OOM;
    char *s = utf8_sanitized_dup(src);
    if (s == NULL) { free(t); return PV_ERR_OOM; }
    char *p = NULL;
    if (poster != NULL) {
        p = utf8_sanitized_dup(poster);
        if (p == NULL) { free(t); free(s); return PV_ERR_OOM; }
    }

    pv_run *r = &v->runs[v->count++];
    run_init_common(r);
    r->kind = PV_VIDEO;
    r->heading = heading;
    r->block_break = block_break;
    r->text = t;
    r->src = s;
    r->poster_src = p;
    r->img_w = w;
    r->img_h = h;
    return PV_OK;
}

pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const char *markup, int w, int h) {
    if (v == NULL || markup == NULL) return PV_ERR_NULL_ARG;

    if (v->count == v->cap) {
        size_t ncap = v->cap ? v->cap * 2 : 32;
        pv_run *grown = (pv_run *)realloc(v->runs, ncap * sizeof *grown);
        if (grown == NULL) return PV_ERR_OOM;
        v->runs = grown;
        v->cap = ncap;
    }

    /* The markup rides the run's text field, sanitised to well-formed UTF-8 like
     * every other run string. It is DATA: svg_render parses it under fixed bounds
     * at paint time, and its grammar cannot express a URL. */
    char *t = utf8_sanitized_dup(markup);
    if (t == NULL) return PV_ERR_OOM;

    pv_run *r = &v->runs[v->count++];
    run_init_common(r);
    r->kind = PV_SVG;
    r->heading = heading;
    r->block_break = block_break;
    r->text = t;
    r->img_w = w;
    r->img_h = h;
    return PV_OK;
}

void pv_set_emphasis(pv_view *v, int bold, int italic) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->bold = bold ? 1 : 0;
    r->italic = italic ? 1 : 0;
}

void pv_set_indent(pv_view *v, int indent) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].indent = (indent > 0) ? indent : 0;
}

void pv_set_color(pv_view *v, int fg_rgb) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].fg_rgb = fg_rgb;
}

void pv_set_bgcolor(pv_view *v, int bg_rgb) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].bg_rgb = bg_rgb;
}

void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                       int line_scale, int text_decoration) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->text_align = text_align;
    r->font_scale = font_scale;
    r->font_abs = font_abs;
    r->line_scale = line_scale;
    r->text_decoration = text_decoration;
}

void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4) {
    if (v == NULL || v->count == 0 || c4 == NULL || n < 2) return;
    pv_run *r = &v->runs[v->count - 1];
    r->grad_text_n = (n > 4) ? 4 : n;
    r->grad_text_angle = angle;
    for (int gt = 0; gt < 4; ++gt) r->grad_text_c[gt] = c4[gt];
}

void pv_settle_weights(pv_view *v) {
    for (size_t i = 0; v != NULL && i < v->count; ++i) {
        pv_run *r = &v->runs[i];
        /* A nearer <b> decided the run's boldness: the declared weight above it is not the run's. */
        if (r->fontface != 0u && r->weight > 0 && (r->weight >= CSS_WEIGHT_BOLD_MIN) == (r->bold != 0))
            r->fontface = wf_weight_face(r->fontface, r->weight);
        r->weight = 0;
    }
}

void pv_set_text_ext(pv_view *v, const pv_text_ext *e) {
    if (v == NULL || v->count == 0 || e == NULL) return;
    pv_run *r = &v->runs[v->count - 1];
    r->font_family = e->font_family;
    r->fontface = e->fontface;
    r->weight = e->weight;
    free(r->font_list);
    r->font_list = NULL;
    if (e->font_list[0] != '\0') {
        size_t fl = 0;
        while (fl + 1 < sizeof e->font_list && e->font_list[fl] != '\0') ++fl;
        r->font_list = dup_n(e->font_list, fl);
    }
    r->text_transform = e->text_transform;
    r->letter_spacing = e->letter_spacing;
    r->word_spacing = e->word_spacing;
    r->rel_dx = e->rel_dx; r->rel_dy = e->rel_dy;
    r->shadow_dx = e->shadow_dx;
    r->shadow_dy = e->shadow_dy;
    r->shadow_color = e->shadow_color;
    r->opacity = e->opacity;
    r->valign = e->valign;
    r->text_indent = e->text_indent;
    r->white_space = e->white_space;
    r->text_balance = (e->text_balance == 1);
    r->unselectable = (e->user_select == CSS_US_NONE);
    r->text_overflow = e->text_overflow;
    r->word_break = e->word_break;
    r->visibility = e->visibility;
    r->text_decoration_color = e->text_decoration_color;
    r->text_decoration_style = e->text_decoration_style;
    r->text_decoration_thickness = e->text_decoration_thickness;
    r->text_underline_offset = e->text_underline_offset;
    r->tab_size = e->tab_size;
    r->direction = e->direction;
    r->font_variant = e->font_variant;
    r->list_style_pos = e->list_style_pos;
    r->image_rendering = e->image_rendering;
    /* CSS_LEN_AUTO is an explicit caret-color:auto -- resolved, but the theme
     * caret is the effect, so the run carries the same -1 as unset. */
    r->caret_color = (e->caret_color == CSS_LEN_AUTO) ? -1 : e->caret_color;
    r->object_fit = e->object_fit;
    r->object_pos = e->object_pos;
    /* Gradient text (2026-07-19). Engaged only by the full pattern:
     * -webkit-text-fill-color:transparent WITH a background-clip:text source
     * (gradient -> grad_text_*, solid -> fg override). transparent without a
     * source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-fill color simply overrides the glyph color. */
    if (e->text_fill == CC_COLOR_TRANSPARENT) {
        if (e->grad_text_n >= 2) {
            r->grad_text_n = e->grad_text_n;
            r->grad_text_angle = e->grad_text_angle;
            for (int gt = 0; gt < 4; ++gt) r->grad_text_c[gt] = e->grad_text_c[gt];
        } else if (e->bgclip_src_bg >= 0) {
            r->fg_rgb = e->bgclip_src_bg;
        }
    } else if (e->text_fill >= 0) {
        r->fg_rgb = e->text_fill;
    }
}

void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_gap, int cont_justify, int cont_cols,
                      int cont_wrap, int cont_row_gap, int cont_align_items) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->cont_id = cont_id;
    r->cont_display = cont_display;
    r->cont_gap = cont_gap;
    r->cont_justify = cont_justify;
    r->cont_cols = cont_cols;
    r->cont_wrap = cont_wrap;
    r->cont_row_gap = cont_row_gap;
    r->cont_align_items = cont_align_items;
}

void pv_set_row_span(pv_view *v, int row_span) {
    if (v != NULL && v->count > 0) v->runs[v->count - 1].row_span = row_span;
}

void pv_set_grid_area(pv_view *v, int row_start, int col_start) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->grid_row_start = row_start;
    r->grid_col_start = col_start;
}

void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    if (col_w != NULL) {
        int lim = (n < PV_GRID_TRACKS) ? n : PV_GRID_TRACKS;
        for (int k = 0; k < lim; ++k) r->cont_col_w[k] = col_w[k];
    }
    r->grid_span = (col_span > 0) ? col_span : 0;
}

void pv_set_grid_rows(pv_view *v, int grid_rows) {
    if (v != NULL && v->count > 0) v->runs[v->count - 1].cont_rows = grid_rows;
}

void pv_set_cont_box(pv_view *v, int cont_box_id) {
    if (v != NULL && v->count > 0) v->runs[v->count - 1].cont_box_id = cont_box_id;
}

void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int flex_order, int flex_direction, int flex_align_self) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->flex_grow = flex_grow;
    r->flex_shrink = flex_shrink;
    r->flex_basis = flex_basis;
    r->flex_order = flex_order;
    r->flex_direction = flex_direction;
    r->flex_align_self = flex_align_self;
}

void pv_set_flex_mauto(pv_view *v, int mauto) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].flex_mauto =
        mauto & (PV_MAUTO_LEFT | PV_MAUTO_RIGHT | PV_MAUTO_TOP | PV_MAUTO_BOTTOM);
}

void pv_set_cont_item(pv_view *v, int cont_item) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].cont_item = cont_item;
}

void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    int float_ow, int float_ow_pct, int float_obox) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].float_w = float_w;
    v->runs[v->count - 1].float_w_pct = float_w_pct;
    v->runs[v->count - 1].float_box = float_box;
    v->runs[v->count - 1].float_ow = float_ow;
    v->runs[v->count - 1].float_ow_pct = float_ow_pct;
    v->runs[v->count - 1].float_obox = float_obox;
}

void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int float_ml, int float_ml_pct, int float_mr, int float_mr_pct,
                int float_oid, int float_oside,
                int float_oml, int float_oml_pct,
                int float_omr, int float_omr_pct) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->float_side = float_side;
    r->float_id = float_id;
    r->float_clear = float_clear;
    r->float_ml = float_ml;
    r->float_ml_pct = float_ml_pct;
    r->float_mr = float_mr;
    r->float_mr_pct = float_mr_pct;
    r->float_oid = float_oid;
    r->float_oside = float_oside;
    r->float_oml = float_oml;
    r->float_oml_pct = float_oml_pct;
    r->float_omr = float_omr;
    r->float_omr_pct = float_omr_pct;
}

void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int box_mt, int box_mb) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->box_l = box_l;
    r->box_r = box_r;
    r->box_w = box_w;
    r->box_center = box_center;
    r->box_mt = box_mt;
    r->box_mb = box_mb;
}

void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    int box_mt_pct, int box_mb_pct) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->box_w_pct  = box_w_pct;
    r->box_l_pct  = box_l_pct;
    r->box_r_pct  = box_r_pct;
    r->box_mt_pct = box_mt_pct;
    r->box_mb_pct = box_mb_pct;
}

void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->box_mw = box_mw;
    r->box_mw_pct = box_mw_pct;
}

void pv_set_ua_tag(pv_view *v, int ua_tag) {
    if (v == NULL || v->count == 0) return;
    if (ua_tag < BX_UA_NONE || ua_tag >= BX_UA_COUNT) ua_tag = BX_UA_NONE;
    v->runs[v->count - 1].ua_tag = ua_tag;
}

void pv_set_node_id(pv_view *v, dom_node_id node_id) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].node_id = node_id;
}

void pv_set_block_id(pv_view *v, int block_id) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].block_id = block_id;
}

void pv_set_own_box(pv_view *v, int box_id) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].own_box_id = box_id;
}

void pv_set_replaced_valign(pv_view *v, const css_style *cs) {
    if (v == NULL || v->count == 0 || cs == NULL) return;
    int va = cs->valign;
    if (cs->valign_shift != CSS_LEN_UNSET && cs->valign_shift >= -PV_VALIGN_LEN_MAX
        && cs->valign_shift <= PV_VALIGN_LEN_MAX)
        va = PV_VALIGN_LEN(cs->valign_shift);
    v->runs[v->count - 1].valign = va;
}

void pv_set_oof(pv_view *v, int oof) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].oof_subtree = (oof != 0);
}

void pv_set_justify_self(pv_view *v, int justify_self) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].justify_self = justify_self;
}

void pv_set_block_node(pv_view *v, dom_node_id id) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].block_node = id;
}

void pv_set_br_line(pv_view *v, int br_line) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].br_line = br_line & (PV_BR_EMPTY | PV_BR_CONT | PV_BR_ATOM_SPACE);
}

void pv_set_input_checked(pv_view *v, int checked) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].checked = checked;
}

void pv_set_input_extent(pv_view *v, int cols, int rows) {
    if (v == NULL || v->count == 0) return;
    pv_run *r = &v->runs[v->count - 1];
    r->ctl_cols = (cols > 0 && cols <= PV_CTL_MAX) ? cols : 0;
    r->ctl_rows = (rows > 0 && rows <= PV_CTL_MAX) ? rows : 0;
}

void pv_set_input_placeholder(pv_view *v, int ph_color) {
    if (v == NULL || v->count == 0) return;
    v->runs[v->count - 1].ph_color = ph_color;
}

char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
                               size_t *out_len) {
    if (markup == NULL || attrs == NULL || out_len == NULL) return NULL;
    size_t i = 0;
    while (i < len && markup[i] != '<') ++i;
    if (i >= len) return NULL;
    /* The end of the root start tag: the first '>' outside a quoted value. */
    char q = 0;
    size_t gt = len;
    for (size_t k = i + 1; k < len; ++k) {
        char c = markup[k];
        if (q != 0) { if (c == q) q = 0; continue; }
        if (c == '"' || c == '\'') { q = c; continue; }
        if (c == '>') { gt = k; break; }
    }
    if (gt >= len) return NULL;
    size_t at = (gt > i && markup[gt - 1] == '/') ? gt - 1 : gt;
    size_t al = strlen(attrs);
    if (len > SIZE_MAX - al - 1) return NULL;
    char *out = (char *)malloc(len + al + 1);
    if (out == NULL) return NULL;
    memcpy(out, markup, at);
    memcpy(out + at, attrs, al);
    memcpy(out + at + al, markup + at, len - at);
    out[len + al] = '\0';
    *out_len = len + al;
    return out;
}

int pv_placeholder_color(const css_style *ph) {
    if (ph == NULL) return PV_PH_THEME;
    if (ph->opacity == 0) return PV_PH_HIDDEN;
    if (ph->color == CC_COLOR_TRANSPARENT) return PV_PH_HIDDEN;
    if (ph->color >= 0 && ph->color <= 0xffffff) return ph->color;
    return PV_PH_THEME;
}

void pv_set_input_select_opts(pv_view *v, const char *select_opts) {
    if (v == NULL || v->count == 0 || select_opts == NULL) return;
    char *cp = dup_n(select_opts, strlen(select_opts));
    if (cp == NULL) return;
    free(v->runs[v->count - 1].select_opts);
    v->runs[v->count - 1].select_opts = cp;
}

pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d) {
    if (v == NULL || d == NULL) return PV_ERR_NULL_ARG;
    if (v->ncont == v->contcap) {
        size_t nc = v->contcap ? v->contcap * 2 : 8;
        pv_cont_def *g = (pv_cont_def *)realloc(v->conts, nc * sizeof *g);
        if (g == NULL) return PV_ERR_OOM;
        v->conts = g;
        v->contcap = nc;
    }
    v->conts[v->ncont++] = *d;
    return PV_OK;
}

size_t pv_cont_count(const pv_view *v) {
    return (v != NULL) ? v->ncont : 0;
}

const pv_cont_def *pv_cont_at(const pv_view *v, size_t i) {
    if (v == NULL || i >= v->ncont) return NULL;
    return &v->conts[i];
}

pv_status pv_add_box_def(pv_view *v, const pv_box_def *d) {
    if (v == NULL || d == NULL) return PV_ERR_NULL_ARG;
    if (v->nbox == v->boxcap) {
        size_t nc = v->boxcap ? v->boxcap * 2 : 8;
        pv_box_def *g = (pv_box_def *)realloc(v->boxes, nc * sizeof *g);
        if (g == NULL) return PV_ERR_OOM;
        v->boxes = g;
        v->boxcap = nc;
    }
    v->boxes[v->nbox++] = *d;
    return PV_OK;
}

void pv_free(pv_view *v) {
    if (v == NULL) return;
    for (size_t i = 0; i < v->count; ++i) {
        free(v->runs[i].text);
        free(v->runs[i].href);
        free(v->runs[i].src);
        free(v->runs[i].poster_src);
        free(v->runs[i].name);
        free(v->runs[i].value);
        free(v->runs[i].select_opts);
        free(v->runs[i].font_list);
    }
    free(v->runs);
    free(v->boxes);
    free(v->conts);
    pv_canvas_clear(v);
    dr_clear(&v->data);
    pv_links_clear(&v->links);
    cmo_table_free(&v->motion);
    free(v);
}

size_t pv_count(const pv_view *v) {
    return (v != NULL) ? v->count : 0;
}

const pv_run *pv_at(const pv_view *v, size_t i) {
    if (v == NULL || i >= v->count) return NULL;
    return &v->runs[i];
}

size_t pv_box_count(const pv_view *v) {
    return (v != NULL) ? v->nbox : 0;
}

const pv_box_def *pv_box_at(const pv_view *v, size_t i) {
    if (v == NULL || i >= v->nbox) return NULL;
    return &v->boxes[i];
}

/* --- public: builder --- */

/* 1-based position of an <li> among its <li> siblings (an <ol> counter, basic: the
 * `start`/`value` attributes are out of scope). Counts preceding element siblings
 * that are <li>. */
static int li_ordinal(const lxb_dom_node_t *li) {
    int n = 1;
    for (const lxb_dom_node_t *p = li->prev; p != NULL; p = p->prev) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(p) == LXB_TAG_LI) ++n;
    }
    return n;
}

/* Spreadsheet-style alphabetic ordinal (1->a, 26->z, 27->aa), written as "a. " into
 * out (size cap). upper selects A..Z. */
static void alpha_marker(int n, int upper, char *out, size_t cap) {
    char buf[8];
    int k = 0;
    if (n < 1) n = 1;
    while (n > 0 && k < (int)sizeof buf) {
        int r = (n - 1) % 26;
        buf[k++] = (char)((upper ? 'A' : 'a') + r);
        n = (n - 1) / 26;
    }
    size_t o = 0;
    while (k > 0 && o + 1 < cap) out[o++] = buf[--k];     /* reverse */
    if (o + 2 < cap) { out[o++] = '.'; out[o++] = ' '; }
    if (o < cap) out[o] = '\0';
}

/* Roman-numeral ordinal (1->i, 4->iv, clamped to [1,3999]) as "iv. " into out. */
static void roman_marker(int n, int upper, char *out, size_t cap) {
    static const int vals[] = { 1000,900,500,400,100,90,50,40,10,9,5,4,1 };
    static const char *const up[] = { "M","CM","D","CD","C","XC","L","XL","X","IX","V","IV","I" };
    static const char *const lo[] = { "m","cm","d","cd","c","xc","l","xl","x","ix","v","iv","i" };
    if (cap == 0) return;
    if (n < 1) n = 1;
    if (n > 3999) n = 3999;
    size_t o = 0;
    for (int i = 0; i < 13; ++i) {
        const char *s = upper ? up[i] : lo[i];
        while (n >= vals[i]) {
            for (const char *p = s; *p != '\0' && o + 1 < cap; ++p) out[o++] = *p;
            n -= vals[i];
        }
    }
    if (o + 2 < cap) { out[o++] = '.'; out[o++] = ' '; }
    out[o < cap ? o : cap - 1] = '\0';
}

/* Builds the list marker for the first run of an <li>. With no author list-style
 * (CSS_LS_UNSET) it is the UA default: "N. " for an ordered list, "* " (bullet)
 * otherwise. An author list-style-type selects the glyph/numbering (disc/circle/
 * square or decimal/alpha/roman). Written into out (size cap); ASCII or short UTF-8,
 * so it is valid UTF-8 and safe to paint. CSS_LS_NONE is handled by the caller (no
 * marker emitted at all). */
void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        char *out, size_t cap) {
    if (cap == 0) return;
    int ord = (li != NULL) ? li_ordinal(li) : 1;
    switch (list_style) {
        case CSS_LS_DISC:        snprintf(out, cap, "\xE2\x80\xA2 "); return; /* U+2022 bullet */
        case CSS_LS_CIRCLE:      snprintf(out, cap, "\xE2\x97\xA6 "); return; /* U+25E6 white bullet */
        case CSS_LS_SQUARE:      snprintf(out, cap, "\xE2\x96\xAA "); return; /* U+25AA small square */
        case CSS_LS_DECIMAL:     snprintf(out, cap, "%d. ", ord); return;
        case CSS_LS_LOWER_ALPHA: alpha_marker(ord, 0, out, cap); return;
        case CSS_LS_UPPER_ALPHA: alpha_marker(ord, 1, out, cap); return;
        case CSS_LS_LOWER_ROMAN: roman_marker(ord, 0, out, cap); return;
        case CSS_LS_UPPER_ROMAN: roman_marker(ord, 1, out, cap); return;
        default: break;  /* unset: UA default below */
    }
    if (ordered && li != NULL) { snprintf(out, cap, "%d. ", ord); return; }
    /* UA sheet (HTML 15.3.7): disc, circle inside one more list, square from there on. */
    int depth = 0;
    for (const lxb_dom_node_t *p = li; p != NULL && depth < 3; p = p->parent)
        if (p->local_name == LXB_TAG_UL || p->local_name == LXB_TAG_OL || p->local_name == LXB_TAG_MENU) ++depth;
    snprintf(out, cap, "%s ", depth <= 1 ? "\xE2\x80\xA2" : depth == 2 ? "\xE2\x97\xA6" : "\xE2\x96\xAA");
}

/* The table role of an element: its computed `display` when that names one, else the
 * role the HTML user-agent sheet gives its tag. Both halves live in box_style, so
 * the user-agent sheet is not restated here -- this only supplies the two inputs.
 *
 * With fr == NULL (or no sheet) the author display is unknown and the tag alone
 * answers, which is exactly the pre-CSS behaviour: <table>/<tr>/<td> still work. */
bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr) {
    if (n == NULL || n->type != LXB_DOM_NODE_TYPE_ELEMENT) return BX_TROLE_NONE;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    size_t nl = 0;
    const lxb_char_t *nm = lxb_dom_element_local_name(el, &nl);
    char tag[BX_TAG_NAME_MAX];
    const char *tagp = NULL;
    if (nm != NULL && nl > 0 && nl < sizeof tag) {
        memcpy(tag, nm, nl);
        tag[nl] = '\0';
        tagp = tag;
    }
    css_display d = CSS_DISP_UNSET;
    if (fr != NULL && fr->sheet != NULL) d = cached_element_style_ref(el, fr->sheet, fr->cache)->display;
    return bx_table_role_of(tagp, d);
}

/* The table box around n (up to base), or NULL. A cell inside another cell with no table between them is
 * not of the outer table: it makes an anonymous one of its own (CSS 2.1 17.2.1). */
const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                                           const pv_flow_reg *fr) {
    int is_cell = node_table_role(n, fr) == BX_TROLE_CELL;
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        int role = node_table_role(p, fr);
        if (role == BX_TROLE_TABLE) return p;
        if (is_cell && role == BX_TROLE_CELL) return NULL;
        /* `table{display:block}` blockifies the element, but its rows and cells still
         * form an anonymous table (CSS 2.1 17.2.1): the element is the table's identity. */
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT &&
            lxb_dom_element_tag_id(lxb_dom_interface_element((lxb_dom_node_t *)p)) == LXB_TAG_TABLE)
            return p;
        if (p == base) break;
    }
    return NULL;
}

/* Nearest table-row ancestor of n up to base, or NULL. Used so each table ROW is its
 * own block: the first cell of a row breaks to a new line, the rest share it, so a
 * table that overflows the grid engine still degrades to one row per line (not one
 * blob). */
const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                                         const pv_flow_reg *fr) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (node_table_role(p, fr) == BX_TROLE_ROW) return p;
        if (p == base) break;
    }
    return NULL;
}

/* Nonzero when n's DIRECT parent is table structure that is not a cell -- a table, a
 * row group, a row or a column group. Text there is "between cells/rows" rather than
 * inside a cell. Per CSS 2.1 §17.2.1 (anonymous table objects) a whitespace-only such
 * node generates no box -- UNLESS it flanks anonymous-cell material: an element with
 * no table role (span/a/..., which will share one anonymous cell with the space) or
 * text carrying non-whitespace (css-tables-3 fixup; WPT anonymous-table-ws-001
 * renders "a b", not "ab"). The flank walk looks through whitespace-only text
 * (bounded: hostile sibling runs cannot spin it) and stops at anything else;
 * an absent flank is structural. So `</td> <td>` still drops (cells both sides)
 * while `<span>a</span> <span>b</span>` keeps its space. The caller drops the run
 * so it does not split a data table's grid-container item run (which the layout
 * engine gathers contiguously -- a stray run drops every cell onto its own line). */
int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr) {
    switch (node_table_role(n->parent, fr)) {
        case BX_TROLE_TABLE: case BX_TROLE_ROW_GROUP:
        case BX_TROLE_ROW:   case BX_TROLE_COLUMN:
            break;
        default:
            return 0;
    }
    const lxb_dom_node_t *flanks[2] = { n->prev, n->next };
    for (int f = 0; f < 2; ++f) {
        int steps = 0;
        for (const lxb_dom_node_t *s = flanks[f]; s != NULL && steps < 16;
             s = (f == 0) ? s->prev : s->next, ++steps) {
            if (s->type == LXB_DOM_NODE_TYPE_TEXT && text_node_is_blank(s))
                continue;
            if (s->type == LXB_DOM_NODE_TYPE_ELEMENT &&
                node_table_role(s, fr) == BX_TROLE_NONE)
                return 0;
            if (s->type == LXB_DOM_NODE_TYPE_TEXT && !text_node_is_blank(s))
                return 0;
            break;
        }
    }
    return 1;
}

/* Nonzero if cell has a descendant table box: it is then a structural CONTAINER, not
 * a leaf cell. Only leaf cells (no nested table) are collected as one text run; a
 * container cell is walked so the inner table's cells are collected separately. This
 * is what stops a legacy table-in-table layout (e.g. Hacker News: the story list is a
 * <table> nested inside a <td> of the outer table) from flattening its whole subtree
 * into one giant run. Early-exit on the first nested table (bounded by the subtree). */
int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr) {
    for (lxb_dom_node_t *k = cell->first_child; k != NULL; k = node_next(k, cell)) {
        if (node_table_role(k, fr) != BX_TROLE_TABLE) continue;
        /* A table box with no cell in it grids nothing: `display:table` on a plain
         * wrapper (MediaWiki's centred <figure>) is a shrink-wrapped block, and the
         * cell holding it is still a leaf of its own table. */
        for (lxb_dom_node_t *c = k->first_child; c != NULL; c = node_next(c, k))
            if (node_table_role(c, fr) == BX_TROLE_CELL) return 1;
    }
    return 0;
}

/* Pre-order successor that does NOT descend into n's children (used to skip an
 * already-decided subtree during the table scan). */
static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root) {
    while (n != root && n->next == NULL) {
        if (n->parent == NULL) return NULL;
        n = n->parent;
    }
    if (n == root) return NULL;
    return n->next;
}

/* A colspan/rowspan attribute of a cell as an int in [2, max] (a larger one is max), or 0. */
int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max) {
    size_t len = 0;
    const lxb_char_t *val = lxb_dom_element_get_attribute(
        lxb_dom_interface_element((lxb_dom_node_t *)cell),
        (const lxb_char_t *)name, name_len, &len);
    if (val == NULL || len == 0) return 0;
    long sv = strtol((const char *)val, NULL, 10);
    return sv <= 1 ? 0 : sv > max ? max : (int)sv;
}

/* The row after `from` among the rows of `table` in document order (from == NULL: the
 * first), skipping nested tables: their rows belong to them. */
static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                                            const lxb_dom_node_t *from, const pv_flow_reg *fr) {
    lxb_dom_node_t *n = (from == NULL) ? table->first_child
                                       : next_skip((lxb_dom_node_t *)from, table);
    while (n != NULL) {
        bx_table_role role = node_table_role(n, fr);
        if (role == BX_TROLE_ROW) return n;
        n = (role == BX_TROLE_TABLE || role == BX_TROLE_CELL) ? next_skip(n, table)
                                                             : node_next(n, table);
    }
    return NULL;
}

/* Cells written straight inside a table that has no row at all share ONE anonymous row (CSS 2.1
 * 17.2.1), which the table itself then stands for. */
static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr) {
    return node_table_role(table, fr) == BX_TROLE_TABLE && table_next_row(table, NULL, fr) == NULL;
}

/* `rowspan="0"`: down to the end of the row group (HTML 4.9.11). */
static int spans_whole_group(const lxb_dom_node_t *cell) {
    size_t len = 0;
    const char *v = (const char *)lxb_dom_element_get_attribute(
        lxb_dom_interface_element((lxb_dom_node_t *)cell), (const lxb_char_t *)"rowspan", 7, &len);
    char *end = NULL;
    return v != NULL && len > 0 && strtol(v, &end, 10) == 0 && end != v;
}

/* The slots of a table's cells (HTML 4.9.12): each takes the first column free in its row, past the
 * cells beside it and those an earlier row's rowspan still holds; a rowspan ends with its row group.
 * One walk of the table, remembered in fr->pos: cell -> row * PV_MAX_GRID_COLS + column, the byte after
 * the cell -> its rows when over 1. `want` (may be NULL) is reported directly. Returns the columns: the
 * ones past the last cell's first have nothing to size them and do not exist, unless a <col> may. */
static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,
                      const lxb_dom_node_t *want, pv_slot *out) {
    int held[PV_MAX_GRID_COLS] = { 0 };   /* rows, this one included, a cell from above still covers */
    int cols = 1, begun = 1, row = 0, left = 0, anon = table_is_its_row(table, fr);
    const lxb_dom_node_t *group = NULL;
    for (const lxb_dom_node_t *r = anon ? table : table_next_row(table, NULL, fr); r != NULL;
         r = anon ? NULL : table_next_row(table, r, fr), ++row, --left) {
        if (r->parent != group || left <= 0) {
            group = r->parent;
            left = 0;
            for (const lxb_dom_node_t *k = r; k != NULL && k->parent == group; ++left)
                k = anon ? NULL : table_next_row(table, k, fr);
            memset(held, 0, sizeof held);
        }
        int c = 0;
        for (const lxb_dom_node_t *k = r->first_child; k != NULL; k = k->next) {
            if (node_table_role(k, fr) != BX_TROLE_CELL) continue;
            while (c < PV_MAX_GRID_COLS && held[c] > 0) ++c;
            int at = c < PV_MAX_GRID_COLS ? c : PV_MAX_GRID_COLS - 1;
            int wide = cell_span_attr(k, "colspan", 7, PV_MAX_GRID_COLS);
            int down = cell_span_attr(k, "rowspan", 7, PV_MAX_ROW_SPAN);
            if (down > left || (down == 0 && spans_whole_group(k))) down = left;
            if (at >= begun) begun = at + 1;
            for (c = at; c < PV_MAX_GRID_COLS && c < at + (wide > 1 ? wide : 1); ++c) held[c] = down > 1 ? down : 1;
            if (pos != NULL && row < INT_MAX / PV_MAX_GRID_COLS) {
                pv_ptrmap_put(pos, k, row * PV_MAX_GRID_COLS + at);
                if (down > 1) pv_ptrmap_put(pos, (const char *)k + 1, down);
            }
            if (k == want) *out = (pv_slot){ row, at, down > 1 ? down : 1, 1 };
        }
        for (int i = 0; i < PV_MAX_GRID_COLS; ++i)
            if (held[i] > 0) { --held[i]; if (i >= cols) cols = i + 1; }
    }
    for (const lxb_dom_node_t *k = table->first_child; k != NULL; k = k->next)
        if (k->local_name == LXB_TAG_COL || k->local_name == LXB_TAG_COLGROUP) return cols;
    return begun;
}

/* The slot a cell occupies in its table. 0, with *out untouched, when it has no row of this table. */
int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out) {
    if (fr == NULL || table == NULL || cell == NULL) return 0;
    int v = 0;
    pv_slot s = { -1, -1, 1, 1 };
    int cols;
    if (fr->pos != NULL) {
        cols = table_columns(table, fr);
        if (!pv_ptrmap_get(fr->pos, cell, &v) || v < 0) return 0;
        s.row = v / PV_MAX_GRID_COLS;
        s.col = v % PV_MAX_GRID_COLS;
        if (pv_ptrmap_get(fr->pos, (const char *)cell + 1, &v)) s.rows = v;
    } else {
        cols = table_scan(table, NULL, fr, cell, &s);
        if (s.row < 0) return 0;
    }
    int wide = cell_span_attr(cell, "colspan", 7, PV_MAX_GRID_COLS);
    s.cols = wide > cols - s.col ? cols - s.col : wide;
    if (s.cols < 1) s.cols = 1;
    *out = s;
    return 1;
}

/* Nonzero when flattening the cell to one text run would lose something: any element in it may carry a
 * style of its own (a <b>, a coloured <span>), a link, a break, a box. Only bare text is collected. */
static int cell_is_rich(const lxb_dom_node_t *cell) {
    for (const lxb_dom_node_t *k = cell->first_child; k != NULL; k = k->next)
        if (k->type == LXB_DOM_NODE_TYPE_ELEMENT) return 1;
    return 0;
}

/* What kind of cell this is, scanned once per cell rather than once per text node. */
static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell) {
    if (fr->kind_cell == cell) return fr->kind;
    unsigned k = cell_has_nested_table(cell, fr) ? PV_CELL_NESTED : 0u;
    /* A lone `display: table-cell` has no grid to be collected into: it flows like any block, so its
     * text stays in the flex/grid item, and keeps the inherited context, of what encloses it. */
    if (k == 0u && (cell_is_rich(cell) || nearest_table(cell, NULL, fr) == NULL)) k = PV_CELL_RICH;
    fr->kind_cell = cell;
    fr->kind = (unsigned char)k;
    return k;
}

/* The vertical-align a table element settles for the cells inside it: its author style, else its
 * `valign` attribute (a presentational hint). CSS_AK_UNSET when it says nothing. */
static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache) {
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    switch (cached_element_style_ref(el, sheet, cache)->valign) {
        case CSS_VA_UNSET:  break;
        case CSS_VA_MIDDLE: return CSS_AK_CENTER;
        case CSS_VA_BOTTOM: return CSS_AK_END;
        default:            return CSS_AK_START;
    }
    size_t len = 0;
    const char *v = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"valign", 6, &len);
    return ph_parse_valign(v, len);
}

/* Where a cell's content sits when its row is taller (CSS 2.1 17.5.3), as a css_align_kw. An HTML cell
 * inherits from its row and its row group, which the UA sheet makes `middle`; a cell made by `display`
 * alone starts at `baseline`, laid out here as the top. spec/table_layout.md 7. */
int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache) {
    int a = own_cell_align(cell, sheet, cache);
    lxb_tag_id_t t = node_tag(cell);
    if (a != CSS_AK_UNSET) return a;
    if (t != LXB_TAG_TD && t != LXB_TAG_TH) return CSS_AK_START;
    for (const lxb_dom_node_t *p = cell->parent; p != NULL && p->type == LXB_DOM_NODE_TYPE_ELEMENT; p = p->parent) {
        lxb_tag_id_t pt = node_tag(p);
        if (pt != LXB_TAG_TR && pt != LXB_TAG_TBODY && pt != LXB_TAG_THEAD && pt != LXB_TAG_TFOOT) break;
        a = own_cell_align(p, sheet, cache);
        if (a != CSS_AK_UNSET) return a;
    }
    return CSS_AK_CENTER;
}

/* A cell whose content is walked (rich or holding a nested table) rather than collected into one run:
 * in_collected_cell suppresses nothing under it, so it must never be collected too, table or not. */
int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr) {
    return fr != NULL && cell != NULL && cell_kind(fr, cell) != 0u;
}

int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                             pv_flow_reg *fr) {
    if (fr == NULL || cell == NULL || cell_kind(fr, cell) == 0u) return 0;
    return nearest_table(cell, base, fr) != NULL;
}

/* Nonzero if n's NEAREST <td>/<th> ancestor (up to base) is a COLLECTED leaf cell:
 * its text was already emitted as one collected cell run, so the normal walk must
 * not re-emit it. A container cell (one wrapping a nested table) and a rich cell (links,
 * controls, blocks: walked as a grid item) do NOT suppress their content. */
int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                             pv_flow_reg *fr) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (node_table_role(p, fr) == BX_TROLE_CELL) {
            /* A container cell, or a rich one walked as a grid item. */
            if (cell_kind(fr, p) != 0u) return 0;
            return 1;
        }
        if (p == base) break;
    }
    return 0;
}

/* Memoised per table: every run of every rich cell asks, and the scan is the whole table. */
int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr) {
    int v = 0;
    pv_ptrmap *pos = fr != NULL ? fr->pos : NULL;
    if (pos != NULL && pv_ptrmap_get(pos, (const char *)table + 2, &v) && v >= 1) return v;
    v = table_scan(table, pos, fr, NULL, NULL);
    if (pos != NULL) pv_ptrmap_put(pos, (const char *)table + 2, v);
    return v;
}

/* The single text child of <style> n (its whole sheet), or NULL when it has none or several:
 * only a one-piece sheet is compared for duplicates (spec/style_set.md). */
static const char *style_single_text(const lxb_dom_node_t *n, size_t *len) {
    const char *one = NULL;
    *len = 0;
    for (const lxb_dom_node_t *k = n->first_child; k != NULL; k = k->next) {
        if (k->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        if (one != NULL) { *len = 0; return NULL; }
        const lxb_dom_text_t *txt = lxb_dom_interface_text((lxb_dom_node_t *)k);
        one = (const char *)txt->char_data.data.data;
        *len = txt->char_data.data.length;
    }
    return one;
}

/* Appends the text children of <style> n to buf, capped at PV_MAX_STYLE_BYTES. 0, or -1 on OOM. */
static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap) {
    for (lxb_dom_node_t *k = n->first_child; k != NULL; k = k->next) {
        if (k->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        lxb_dom_text_t *txt = lxb_dom_interface_text(k);
        const char *raw = (const char *)txt->char_data.data.data;
        size_t rl = txt->char_data.data.length;
        if (raw == NULL || rl == 0) continue;
        if (rl > PV_MAX_STYLE_BYTES - *len) rl = PV_MAX_STYLE_BYTES - *len;
        if (rl == 0) break;
        if (*len + rl + 1 > *cap) {
            size_t nc = *cap ? *cap * 2 : 1024;
            while (nc < *len + rl + 1) nc *= 2;
            char *g = (char *)realloc(*buf, nc);
            if (g == NULL) return -1;
            *buf = g;
            *cap = nc;
        }
        memcpy(*buf + *len, raw, rl);
        *len += rl;
    }
    return 0;
}

static const char *style_media(const lxb_dom_node_t *n, size_t *len) {
    return (const char *)lxb_dom_element_get_attribute(lxb_dom_interface_element((lxb_dom_node_t *)n),
                                                       (const lxb_char_t *)"media", 5, len);
}

/* append_style_text honouring <style media> (HTML 4.2.6): the sheet goes inside "@media <list> {}"
 * so the parser's own gate decides, as a <link media> does. One that cannot be wrapped without
 * changing its meaning is dropped, like the link. 0, or -1 on OOM. */
static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap) {
    size_t ml = 0;
    const char *media = style_media(n, &ml);
    ci_import cond;
    memset(&cond, 0, sizeof cond);
    int verdict = ci_link_media(media, ml, cond.media, sizeof cond.media);
    if (verdict == CI_LM_SKIP) return 0;
    if (verdict == CI_LM_ALL) return append_style_text(n, buf, len, cap);
    char open[3 * CI_COND_MAX + 64], close[8];
    if (ci_wrap(&cond, open, sizeof open, close, sizeof close) != 0) return 0;
    char *body = NULL;
    size_t bl = 0, bc = 0, missing = 0;
    if (append_style_text(n, &body, &bl, &bc) != 0) { free(body); return -1; }
    if (bl == 0 || ci_repair_braces(body, bl, &missing) != 0) { free(body); return 0; }
    size_t ol = strlen(open), cl = strlen(close), room = PV_MAX_STYLE_BYTES - *len;
    if (missing > room || bl > room || ol + bl + missing + cl + 1 > room) { free(body); return 0; }
    size_t need = ol + bl + missing + cl + 1;
    if (*len + need + 1 > *cap) {
        char *g = (char *)realloc(*buf, (*len + need + 1) * 2);
        if (g == NULL) { free(body); return -1; }
        *buf = g;
        *cap = (*len + need + 1) * 2;
    }
    char *o = *buf + *len;
    memcpy(o, open, ol); o += ol;
    memcpy(o, body, bl); o += bl;
    memset(o, '}', missing); o += missing;
    *o++ = '\n';
    memcpy(o, close, cl);
    *len += need;
    free(body);
    return 0;
}

/* Concatenates the text of every <style> element in the document (head included)
 * into one owned, NUL-terminated buffer, capped at PV_MAX_STYLE_BYTES. An earlier sheet
 * byte-identical to a later one is skipped (sts_keep_mask: the later copy dominates it).
 * Returns NULL when there is no <style> (or on OOM, treated by the caller as "no author
 * CSS"). *outlen receives the length. */
static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen) {
    *outlen = 0;
    size_t ns = 0;
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root))
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(n) == LXB_TAG_STYLE && !ft_sheet_off(n)) ++ns;
    if (ns == 0) return NULL;
    lxb_dom_node_t **nodes = (lxb_dom_node_t **)calloc(ns, sizeof *nodes);
    const char **txt = (const char **)calloc(ns, sizeof *txt);
    size_t *tl = (size_t *)calloc(ns, sizeof *tl);
    unsigned char *keep = (unsigned char *)calloc(ns, 1);
    char *buf = NULL;
    size_t cap = 0, len = 0;
    if (nodes == NULL || txt == NULL || tl == NULL || keep == NULL) goto done;
    size_t k = 0;
    for (lxb_dom_node_t *n = root; n != NULL && k < ns; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(n) != LXB_TAG_STYLE || ft_sheet_off(n)) continue;
        nodes[k] = n;
        size_t ml = 0;
        /* Equal texts under different media are different sheets: never compared. */
        txt[k] = (style_media(n, &ml) == NULL) ? style_single_text(n, &tl[k]) : NULL;
        ++k;
    }
    (void)sts_keep_mask(txt, tl, k, keep);
    for (size_t i = 0; i < k && len < PV_MAX_STYLE_BYTES; ++i) {
        if (!keep[i]) continue;
        if (append_style_sheet(nodes[i], &buf, &len, &cap) != 0) {
            free(buf);
            buf = NULL;
            len = 0;
            break;
        }
    }
done:
    free(nodes);
    free(txt);
    free(tl);
    free(keep);
    if (buf != NULL) buf[len] = '\0';
    *outlen = len;
    return buf;
}

/* Nonzero if n or any ancestor up to base has display:none (from the <style> sheet
 * or its inline style=). display:none is structural visibility, applied regardless
 * of caps.css (hidden content stays hidden, like the JS-off display:none caveat).
 *
 * When js_enabled == 0 (no JS execution), inline style="display:none" is treated
 * as a presentation hint rather than structural hiding: many sites use JS to
 * toggle tab containers between display:none and display:block, and without JS
 * the page would show no content at all. Stylesheet-level display:none is still
 * honored regardless of JS state — that is an author's structural choice.
 * js_enabled == 1 means full JS; the page is expected to toggle its own tabs. */
static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_cache) {
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
    int disp = cached_element_style_ref(el, sheet, style_cache)->display;
    if (disp == CSS_DISP_NONE) return 1;
    /* Engine mark (js_dom_ext __shSync): a shadow host's light child whose slot is absent or
     * hidden is not rendered. */
    if (lxb_dom_element_has_attribute(el, (const lxb_char_t *)"data-fzu", 8)) return 1;
    if (disp != CSS_DISP_UNSET) return 0;
    /* HTML Rendering 15.3.1: `[hidden]{display:none}` is a UA rule, so an author `display` on the
     * element wins over it -- and it is structure, so it holds with author CSS off too. */
    if (lxb_dom_element_has_attribute(el, (const lxb_char_t *)"hidden", 6)) return 1;
    /* `[popover]:not(:popover-open):not(dialog[open]){display:none}` (HTML 15.3.10). */
    if (lxb_dom_element_has_attribute(el, (const lxb_char_t *)"popover", 7) &&
        !lxb_dom_element_has_attribute(el, (const lxb_char_t *)CSEL_TOP_ATTR, sizeof CSEL_TOP_ATTR - 1) &&
        !(lxb_dom_element_tag_id(el) == LXB_TAG_DIALOG &&
          lxb_dom_element_has_attribute(el, (const lxb_char_t *)"open", 4)))
        return 1;
    /* Same section: `dialog:not([open]){display:none}`. */
    return lxb_dom_element_tag_id(el) == LXB_TAG_DIALOG &&
           !lxb_dom_element_has_attribute(el, (const lxb_char_t *)"open", 4);
}

/* The verdict is the element's own or its parent's, so it is kept per element: the walk stops at
 * the first ancestor already answered, and the elements below it take the same answer. */
int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                             const css_sheet *sheet, pv_style_cache *style_cache,
                             int js_enabled) {
    (void)js_enabled;
    pv_ptrmap *memo = style_cache != NULL ? &style_cache->hidden : NULL;
    if (memo != NULL && style_cache->hidden_base != base) {
        pv_ptrmap_free(memo);
        style_cache->hidden_base = base;
    }
    int hidden = 0;
    const lxb_dom_node_t *p = n;
    for (; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            if (memo != NULL && pv_ptrmap_get(memo, p, &hidden)) break;
            hidden = hides_itself(p, sheet, style_cache);
            if (hidden) break;
        }
        if (p == base) break;
    }
    if (memo == NULL) return hidden;
    for (const lxb_dom_node_t *q = n; q != NULL; q = q->parent) {
        if (q->type == LXB_DOM_NODE_TYPE_ELEMENT) pv_ptrmap_put(memo, q, hidden);
        if (q == p) break;
    }
    return hidden;
}

/* Nonzero if n or any ancestor up to base is page boilerplate (<nav>/<header>/
 * <footer>/<aside>). Used only in distraction-free (reader) mode to drop chrome and
 * keep the main content. Deterministic, not heuristic article extraction. */
int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base) {
    for (const lxb_dom_node_t *p = n; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_tag_id_t t = node_tag(p);
            if (t == LXB_TAG_NAV || t == LXB_TAG_HEADER ||
                t == LXB_TAG_FOOTER || t == LXB_TAG_ASIDE) return 1;
        }
        if (p == base) break;
    }
    return 0;
}

/* Nonzero if n or any ancestor up to base is inside a <details> without an `open`
 * attribute and n is NOT inside its <summary> (the summary is always visible).
 * Used to suppress content of collapsed disclosure widgets. */
int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base) {
    int passed_summary = 0;
    for (const lxb_dom_node_t *p = n; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_tag_id_t t = node_tag(p);
            if (t == LXB_TAG_SUMMARY) passed_summary = 1;
            if (t == LXB_TAG_DETAILS) {
                lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
                int has_open = lxb_dom_element_has_attribute(el,
                    (const lxb_char_t *)"open", 4);
                if (!has_open && !passed_summary) return 1; /* closed, hide */
                /* Open details or inside summary: keep walking up to catch outer closed details. */
                passed_summary = 0;
            }
        }
        if (p == base) break;
    }
    return 0;
}

pv_status pv_build(const hp_document *doc, pv_view **out) {
    return pv_build_full(doc, 0, 0, 0, out); /* JS off by default: <noscript> fallback shown */
}

pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out) {
    return pv_build_full(doc, js_enabled, 0, 0, out);
}

pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                        int prefers_dark, pv_view **out) {
    return pv_build_styled(doc, js_enabled, reader, prefers_dark, NULL, 0, 0, out);
}

/* The page's complete author CSS text, owned by the caller: the document's own
 * <style> blocks with any pre-fetched external sheets (Hito 27) PREPENDED, which is
 * a document-order approximation -- at equal specificity the page's inline sheet,
 * being later in the text, wins the cascade. The combined text stays capped at
 * PV_MAX_STYLE_BYTES; an allocation failure degrades to the document's own styles
 * rather than failing the build. Shared so the drop report (pv_css_drops) measures
 * exactly the bytes the renderer parses, not a second opinion about them. */
/* Attaches the layout membership a replaced run needs to take part in its
 * surroundings: flex/grid container identity and item slot, float side/clear, the
 * inherited text style, and the resolved text extensions.
 *
 * It exists as ONE function because the alternative has failed repeatedly: every
 * replaced kind emitted this block by hand, and a kind that forgot part of it lost
 * exactly that much layout, silently. A <video> inside Wikipedia's `float:right`
 * <figure> was annotated with nothing at all, so it took a full-width band of its
 * own and pushed underneath it every line Firefox flows beside the figure. Adding a
 * kind now means calling this, not copying twelve setters. */
void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  pv_item_track *items, pv_cont_info *cont,
                                  const pv_text_ext *ext,
                                  int align, int fscale, int fs_abs, int lscale,
                                  int deco, int bdeco) {
    /* The element's OWN box, for sizing. It is what lets the painter read the
     * declared width and aspect-ratio, which is how an unavailable image keeps the
     * box its author reserved instead of collapsing to a text-height bar. It is
     * deliberately NOT block_id: that drives box reconciliation, and pointing it at
     * a replaced element's own box reshuffles the box structure around every inline
     * icon on the page. */
    pv_set_own_box(v, bdeco);
    /* The inherited text-align rides a replaced run: it is placed by it exactly
     * like a line of text. */
    pv_set_text_style(v, align, fscale, fs_abs, lscale, deco);
    /* Container membership: without it a replaced run mid-column breaks the
     * container's maximal run in the top-level layout loop and splits the row. */
    pv_set_container(v, cont->id, cont->display, cont->gap,
                     cont->justify, cont->cols, cont->wrap,
                     cont->row_gap, cont->align_items);
    pv_set_grid(v, cont->col_w, PV_GRID_TRACKS, cont->col_span);
    pv_set_grid_rows(v, cont->grid_rows);
    pv_set_cont_box(v, cont->box_id);
    pv_set_row_span(v, cont->row_span);
    pv_set_grid_area(v, cont->grid_row_start, cont->grid_col_start);
    pv_set_flex(v, cont->grow, cont->shrink, cont->basis,
                cont->order, cont->direction, cont->align_self);
    pv_set_flex_mauto(v, cont->mauto);
    pv_set_justify_self(v, cont->justify_self);
    pv_set_cont_item(v, item_ordinal(items, cont->id, cont->item));
    link_cont_chain(reg, items, cont);
    pv_set_float(v, cont->float_side, cont->float_id, cont->float_clear,
                         cont->float_ml, cont->float_ml_pct,
                         cont->float_mr, cont->float_mr_pct,
                         cont->float_oid, cont->float_oside,
                         cont->float_oml, cont->float_oml_pct,
                         cont->float_omr, cont->float_omr_pct);
    pv_set_float_w(v, cont->float_w, cont->float_w_pct, cont->float_box, cont->float_ow, cont->float_ow_pct, cont->float_obox);
    if (ext != NULL) pv_set_text_ext(v, ext);
}

/* The presentational part of the UA stylesheet that the engine expresses as real
 * CSS (spec/page_view.md, tandas 40 and 44). It is a layer declared BEFORE every author
 * sheet, so by CSS Cascade 5 6.4 it loses to every later layer and to all unlayered
 * author rules -- the precedence of the UA origin for normal declarations. Values
 * are Firefox's for a non-native button face. Never !important (that would invert
 * the layer order). */
static const char PV_UA_CSS[] =
    "@layer " CSS_UA_LAYER "{"
    "button{display:inline-block;color:#000001;text-align:center}"
    /* HTML Rendering 15.5.1: a control starts from its own font, not the page's. */
    "button,input,select,textarea{font:400 13.3333px sans-serif;letter-spacing:normal;"
    "word-spacing:normal;text-transform:none}"
    "input,select,textarea{color:#000001;text-align:left}"
    "input[type=checkbox]{margin:3px 3px 3px 4px}input[type=radio]{margin:3px 3px 0 5px}"
    "textarea{font-family:monospace;font-size:12px}"
    /* HTML Rendering 15.3.4: the phrasing-content faces. */
    "b,strong,th,h1,h2,h3,h4,h5,h6{font-weight:700}"
    "i,em,var,cite,dfn,address{font-style:italic}"
    "u,ins{text-decoration:underline}"
    "s,strike,del{text-decoration:line-through}"
    "mark{background-color:#ff0;color:#000}"
    "small,sub,sup{font-size:smaller}"
    "sub{vertical-align:sub}sup{vertical-align:super}"
    "hr{display:block;border:1px inset;margin:0.5em auto;color:#808080}"
    /* Firefox's UA link colour. Only :link: with no history there is no :visited. */
    "a:link,area:link{color:#0000ef}"
    "abbr[title],acronym[title]{text-decoration:underline dotted}"
    "}\n";

/* HTML Rendering 15.3.4. Only for a document that has a <q>: a sheet with quote content makes the
 * generated-content pass walk the whole tree. */
static const char PV_UA_Q_CSS[] =
    "@layer " CSS_UA_LAYER "{q::before{content:open-quote}q::after{content:close-quote}}\n";

static int tree_has_q(const lxb_dom_node_t *root) {
    for (const lxb_dom_node_t *n = root; n != NULL;) {
        if (node_tag(n) == LXB_TAG_Q) return 1;
        if (n->first_child != NULL) { n = n->first_child; continue; }
        while (n != root && n->next == NULL) n = n->parent;
        if (n == root) break;
        n = n->next;
    }
    return 0;
}

/* Returns a fresh "UA + text" buffer (NUL-terminated) and updates *len, or NULL
 * on OOM (the caller keeps the author text alone: no UA face, never a failure). */
static char *prepend_ua_css(const char *text, size_t *len, int has_q) {
    size_t ul = sizeof PV_UA_CSS - 1, ql = has_q ? sizeof PV_UA_Q_CSS - 1 : 0;
    size_t tl = (text != NULL) ? *len : 0;
    if (tl > PV_MAX_STYLE_BYTES) tl = PV_MAX_STYLE_BYTES;
    char *out = (char *)malloc(ul + ql + tl + 1);
    if (out == NULL) return NULL;
    memcpy(out, PV_UA_CSS, ul);
    memcpy(out + ul, PV_UA_Q_CSS, ql);
    ul += ql;
    if (tl != 0) memcpy(out + ul, text, tl);
    out[ul + tl] = '\0';
    *len = ul + tl;
    return out;
}

void pv_root_insets(const css_style *body, int out[4]) {
    if (out == NULL) return;
    const int side[4] = { body->margin_top, body->margin_right,
                          body->margin_bottom, body->margin_left };
    const int pct[4] = { body->pct[CSS_PCT_MARGIN_TOP], body->pct[CSS_PCT_MARGIN_RIGHT],
                         body->pct[CSS_PCT_MARGIN_BOTTOM], body->pct[CSS_PCT_MARGIN_LEFT] };
    for (int k = 0; k < 4; ++k)
        out[k] = (side[k] == CSS_LEN_UNSET && pct[k] == 0) ? PV_UA_BODY_MARGIN : 0;
}

/* The adopted tail of extern_css: the text after its LAST PV_ADOPTED_MARK (only the page writes on
 * either side, so a forged mark merely reorders the page's own sheets). */
static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len) {
    static const char mark[] = PV_ADOPTED_MARK;
    const size_t ml = sizeof mark - 1;
    *head_len = len;
    *tail_len = 0;
    for (size_t i = len >= ml ? len - ml + 1 : 0; i-- > 0;) {
        if (memcmp(ext + i, mark, ml) != 0) continue;
        *head_len = i;
        *tail_len = len - i - ml;
        return ext + i + ml;
    }
    return NULL;
}

/* Appends tail after the document's text in *text (owned; realloc'd), capped. */
static void append_after(char **text, size_t *len, const char *tail, size_t tl) {
    if (tail == NULL || tl == 0 || *len >= PV_MAX_STYLE_BYTES) return;
    if (tl > PV_MAX_STYLE_BYTES - *len) return;          /* all or nothing (spec/js_adopt.md) */
    char *g = (char *)realloc(*text, *len + 1 + tl + 1);
    if (g == NULL) return;
    g[*len] = '\n';
    memcpy(g + *len + 1, tail, tl);
    *len += 1 + tl;
    g[*len] = '\0';
    *text = g;
}

/* text (owned) with its long data: images named by references kept in refs (spec/data_refs.md); refs ==
 * NULL drops them, for a caller that paints nothing but must parse the very same text. */
static char *lift_data(dr_table *refs, char *text, size_t *len) {
    dr_table none = { 0 };
    char *out = (text != NULL) ? dr_lift(refs != NULL ? refs : &none, text, *len, len) : NULL;
    dr_clear(&none);
    if (out == NULL) return text;
    free(text);
    return out;
}

/* The page's whole CSS text: the external sheets, the <style> ones, then the adopted. */
char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
                              size_t extern_len, size_t *outlen) {
    size_t style_len = 0;
    char *style_text = collect_style_text(root, &style_len);
    if (style_text != NULL) (void)css_defang_origin(style_text, style_len);   /* page text: no origin wrapper */
    size_t tail_len = 0;
    const char *tail = (extern_css != NULL) ? adopted_tail(extern_css, extern_len, &extern_len, &tail_len) : NULL;
    if (extern_css != NULL && extern_len != 0) {
        if (extern_len > PV_MAX_STYLE_BYTES) extern_len = PV_MAX_STYLE_BYTES;
        size_t dlen = style_len;
        if (dlen > PV_MAX_STYLE_BYTES - extern_len) dlen = PV_MAX_STYLE_BYTES - extern_len;
        if (extern_len != (size_t)-1 && dlen != (size_t)-1) {
            char *comb = (char *)malloc(extern_len + 1 + dlen + 1);
            if (comb != NULL) {
                memcpy(comb, extern_css, extern_len);
                comb[extern_len] = '\n';
                if (dlen != 0) memcpy(comb + extern_len + 1, style_text, dlen);
                comb[extern_len + 1 + dlen] = '\0';
                free(style_text);
                style_text = comb;
                style_len = extern_len + 1 + dlen;
            }
        }
    }
    append_after(&style_text, &style_len, tail, tail_len);
    style_text = lift_data(refs, style_text, &style_len);
    /* The UA layer goes FIRST of everything, external sheets included: a layer's
     * rank is the order of its first declaration. */
    char *ua = prepend_ua_css(style_text, &style_len, tree_has_q(root));
    if (ua != NULL) { free(style_text); style_text = ua; }
    *outlen = style_len;
    return style_text;
}

pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                          int prefers_dark, const char *extern_css, size_t extern_len,
                          int viewport_w, pv_view **out) {
    return pv_build_cached(doc, js_enabled, reader, prefers_dark, extern_css, extern_len,
                           viewport_w, NULL, out);
}

/* True when the background a text run takes (resolve_context: the nearest ancestor's) is
 * an INLINE element's: some element strictly between the text and its block declares one.
 * Such a background covers the element's own glyphs, not its block's whole line. */
int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                          const css_sheet *sheet, pv_style_cache *cache) {
    for (int guard = 0; p != NULL && p != block && guard < 4096; ++guard, p = p->parent) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element(
                                  (lxb_dom_node_t *)p), sheet, cache);
        if (cs->background >= 0 || cs->background == CC_COLOR_CURRENT) return 1;
    }
    return 0;
}

pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                          int prefers_dark, const char *extern_css, size_t extern_len,
                          int viewport_w, shc_cache *sheets, pv_view **out) {
    return pv_build_cq(doc, js_enabled, reader, prefers_dark, extern_css, extern_len,
                       viewport_w, sheets, NULL, out);
}

pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      int prefers_dark, const char *extern_css, size_t extern_len,
                      int viewport_w, shc_cache *sheets, pv_cq_src *cq, pv_view **out) {
    return pv_build_live(doc, js_enabled, reader, prefers_dark, extern_css, extern_len,
                         viewport_w, sheets, cq, NULL, out);
}

/* display:none keeps a control out of the page, not out of its form (HTML 4.10.21.4): a CSRF token in a
 * hidden <div>, a captcha's answer. Each one is a hidden field at the END of the view, where it takes no
 * part in any line, item or container. A <select> is left to the DOM submission (spec/form.md 6). */
int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
                                  pv_style_cache *cache, const form_table *forms, pv_node_map *node_map,
                                  int js_enabled) {
    for (lxb_dom_node_t *n = (lxb_dom_node_t *)base; n != NULL; n = node_next(n, (lxb_dom_node_t *)base)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if ((t != LXB_TAG_INPUT && t != LXB_TAG_TEXTAREA) || in_skipped_subtree(n, base, js_enabled)) continue;
        int fidx = form_for(forms, n, base);
        if (fidx < 0 || !in_hidden_subtree(n, base, sheet, cache, js_enabled)) continue;
        pv_input_type itype;
        char *label = NULL, *name = NULL, *value = NULL, *opts = NULL;
        int checked = -1, rc = 0;
        if (describe_control(lxb_dom_interface_element(n), t, n, &itype, &label, &name, &value, &checked, &opts) != 0)
            rc = -1;
        else if (name != NULL && name[0] != '\0' && checked != 0 && itype != PV_IN_SUBMIT && itype != PV_IN_BUTTON) {
            rc = (pv_append_input(v, 0, 0, PV_IN_HIDDEN, "", name, (checked == 1 && value == NULL) ? "on" : value,
                                  forms->recs[fidx].action, fidx, forms->recs[fidx].method) == PV_OK) ? 0 : -1;
            if (rc == 0) pv_set_node_id(v, pv_node_map_id(node_map, n));
        }
        free(label); free(name); free(value); free(opts);
        if (rc != 0) return -1;
    }
    return 0;
}

/* Diagnostic counterpart to pv_build_styled: same document, same collected CSS
 * text, same @media/root-scope context -- but the sheet is thrown away and only the
 * parser's drop log is kept. Nothing here can influence a render; see
 * spec/css_drops.md for why the cause split (unknown property vs rejected value)
 * is the whole point of the instrument. */
pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const char *extern_css, size_t extern_len,
                       int viewport_w, css_drop_log *log) {
    if (doc == NULL || log == NULL) return PV_ERR_NULL_ARG;
    log->n = 0;
    log->total = 0;

    lxb_dom_node_t *root = (lxb_dom_node_t *)hp_document_root(doc);
    if (root == NULL) return PV_OK;  /* empty document: nothing was dropped */

    size_t style_len = 0;
    char *style_text = collect_page_css(NULL, root, extern_css, extern_len, &style_len);

    int media_w = (viewport_w > 0) ? PV_VIEWPORT_W(viewport_w) : CSS_MEDIA_DEFAULT_WIDTH;
    pv_root_els roots = find_root_els(root);
    char *root_style = root_style_dup(&roots);
    css_media media = { prefers_dark ? 1 : 0, 0, media_w, root_els_match, &roots, root_style,
                        PV_VIEWPORT_H(viewport_w) };
    char *root_scope = collect_root_scope(root);

    css_sheet *sheet = NULL;
    (void)css_parse_logged(style_text, style_len, &media, root_scope, &sheet, log);

    css_free(sheet);
    free(root_scope);
    free(root_style);
    free(style_text);
    return PV_OK;
}

pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
                             size_t extern_len, int viewport_w) {
    return pv_computed_new_cached(doc, prefers_dark, extern_css, extern_len, viewport_w, NULL);
}

pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                                    const char *extern_css, size_t extern_len,
                                    int viewport_w, shc_cache *sheets) {
    if (doc == NULL) return NULL;
    lxb_dom_node_t *root = (lxb_dom_node_t *)hp_document_root(doc);
    if (root == NULL) return NULL;
    pv_computed *pc = (pv_computed *)calloc(1, sizeof *pc);
    if (pc == NULL) return NULL;
    pc->sheet_ref = acquire_page_sheet(&pc->refs, root, extern_css, extern_len, prefers_dark,
                                       viewport_w, sheets);
    pc->sheet = shc_css(pc->sheet_ref);
    pv_style_cache sc = { 0 };
    pv_scheme_init(&sc, root, prefers_dark);
    pc->prefers_dark = sc.prefers_dark;
    pc->page_scheme = sc.page_scheme;
    return pc;
}

/* Copies from an ancestor every inherited property the element itself left unset. */
static void inherit_text(css_style *st, const css_style *up) {
    if (st->text_align == CSS_ALIGN_UNSET) st->text_align = up->text_align;
    if (st->line_scale == 0) st->line_scale = up->line_scale;
    if (st->bold < 0) { st->bold = up->bold; st->weight = up->weight; }
    if (st->italic < 0) st->italic = up->italic;
    if (st->text_transform == 0) st->text_transform = up->text_transform;
    if (st->white_space == 0) st->white_space = up->white_space;
    if (st->visibility == 0) st->visibility = up->visibility;
    if (st->cursor == 0) st->cursor = up->cursor;
    if (st->font_list[0] == '\0' && up->font_list[0] != '\0')
        memcpy(st->font_list, up->font_list, sizeof st->font_list);
}

/* The styles already resolved for this tree and state; a page that measures a list asks for the same
 * ancestors a thousand times. NULL on OOM. */
static pv_style_cache *computed_cache(pv_computed *pc) {
    if (pc->cache.cap != 0 && pc->cache.count > PV_COMPUTED_KEEP) { pv_style_cache_free(&pc->cache); pc->cache.cap = 0; }
    if (pc->cache.cap == 0) {
        if (pv_style_cache_init(&pc->cache) != 0) { pc->cache.cap = 0; return NULL; }
        pc->cache.prefers_dark = pc->prefers_dark;
        pc->cache.page_scheme = pc->page_scheme;
    }
    return &pc->cache;
}

void pv_computed_stamp(pv_computed *pc, uint64_t stamp) {
    if (pc == NULL || pc->stamp == stamp) return;
    pc->stamp = stamp;
    if (pc->cache.cap != 0) { pv_style_cache_free(&pc->cache); pc->cache.cap = 0; }
}

int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    double *font_px, int *inherited_color, int *item) {
    if (pc == NULL || native_el == NULL || st == NULL) return -1;
    const lxb_dom_node_t *node = (const lxb_dom_node_t *)native_el;
    if (node->type != LXB_DOM_NODE_TYPE_ELEMENT) return -1;
    pv_style_cache *cache = computed_cache(pc);
    if (cache == NULL) return -1;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node);
    *st = cached_element_style(el, pc->sheet, cache);
    if (font_px != NULL) {
        double f = pv_cached_font_px(cache, node);
        *font_px = (f > 0.0) ? f : CL_INITIAL_FONT_SIZE;
    }
    if (inherited_color != NULL) {
        lxb_dom_element_t *par = pv_parent_element(el);
        *inherited_color = (par != NULL)
            ? inherited_text_color((const lxb_dom_node_t *)par, pc->sheet, cache) : -1;
    }
    if (item != NULL) *item = 0;
    int first = 1;
    for (lxb_dom_element_t *up = pv_parent_element(el); up != NULL; up = pv_parent_element(up)) {
        const css_style *us = cached_element_style_ref(up, pc->sheet, cache);
        if (us == NULL) break;
        if (item != NULL && first && us->display != CSS_DISP_CONTENTS) {
            *item = us->display == CSS_DISP_FLEX || us->display == CSS_DISP_GRID;
            first = 0;
        }
        inherit_text(st, us);
    }
    return 0;
}

int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap) {
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    const lxb_dom_node_t *node = (const lxb_dom_node_t *)native_el;
    if (pc == NULL || node == NULL || name == NULL || node->type != LXB_DOM_NODE_TYPE_ELEMENT) return -1;
    pv_style_cache *cache = computed_cache(pc);
    if (cache == NULL) return -1;
    (void)cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)node), pc->sheet, cache);
    char value[CVR_VALUE_MAX];
    int ok = css_custom_value(pc->sheet, pv_cached_vars(cache, node), name, value, sizeof value);
    return ok ? dr_expand(&pc->refs, value, out, cap) : 0;
}

int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px,
                       int *inherited_color) {
    css_style own;
    double f = CL_INITIAL_FONT_SIZE;
    int inh = -1, item = 0;
    if (pv_computed_get(pc, native_el, &own, &f, &inh, &item) != 0) return -1;
    pv_style_cache *cache = computed_cache(pc);
    if (cache == NULL) return -1;
    const lxb_dom_node_t *node = (const lxb_dom_node_t *)native_el;
    *st = cch_pseudo_style(lxb_dom_interface_element((lxb_dom_node_t *)node), pc->sheet, which, (int)(f + 0.5),
                           pv_cached_vars(cache, node));
    inherit_text(st, &own);
    if (font_px != NULL) *font_px = css_computed_font_size_for_tag(st, f, NULL);
    if (inherited_color != NULL) *inherited_color = own.color >= 0 ? own.color : inh;
    return 0;
}

void pv_computed_free(pv_computed *pc) {
    if (pc == NULL) return;
    if (pc->cache.cap != 0) pv_style_cache_free(&pc->cache);
    shc_release(pc->sheet_ref);
    dr_clear(&pc->refs);
    free(pc);
}
