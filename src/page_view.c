/*
 * page_view — implementation (Lexbor backend, via the hp_document_root seam).
 *
 * Walks the inert, sanitised tree iteratively (child/sibling/parent, never
 * recursively, so attacker-controlled nesting cannot overflow the stack) and
 * emits an ordered display list of inline runs. The tree is read-only here; the
 * view owns copies of all text/href bytes, so it outlives the hp_document.
 */

#define _POSIX_C_SOURCE 200809L

#include "pres_hints.h"
#include "page_view.h"
#include "sheet_cache.h"
#include "freedom_config.h"
#include "box_tree.h"  /* BT_MAX_POSITIONED: the box-id bound the solver can address */
#include "box_style.h"
#include "css.h"
#include "css_chain.h"
#include "css_vars.h"
#include "css_decl.h"   /* css_round_clamp */

_Static_assert(PV_BSHADOW_LAYERS == CSS_BSHADOW_LAYERS,
               "box-shadow layers must match between the cascade and the box def");
#include "css_length.h"   /* CL_INITIAL_FONT_SIZE: the inherited-size base case */
#include "css_color.h"
#include "flex_layout.h"
#include "html_parse.h"
#include "svg_render.h"
#include "util.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* The per-run sized-track cap mirrors the css module's; a divergence would
 * silently truncate track sizes on the wire. */
_Static_assert(PV_GRID_TRACKS == CSS_GRID_TRACKS_MAX,
               "PV_GRID_TRACKS must mirror CSS_GRID_TRACKS_MAX");
_Static_assert(PV_BG_URL_MAX == CSS_URL_MAX,
               "PV_BG_URL_MAX must mirror CSS_URL_MAX");
#include <string.h>
#include <strings.h>
#include <limits.h>
#include <ctype.h>

#include <lexbor/dom/dom.h>
#include <lexbor/html/html.h>
#include <lexbor/tag/const.h>

_Static_assert(PV_MASK_GEO_N == CSS_MASK_GEO_N, "mask geometry: page_view and css disagree");

/* Upper bound for a parsed <img> declared dimension. A declared size only feeds
 * the tracking-pixel heuristic and the layout hint, so absurd values are clamped
 * rather than trusted; this also keeps parse_dim free of integer overflow. */
#define PV_MAX_DIM 1000000

/* Bounds for the font-size relative chain (spec/css.md "font-size: absolute vs
 * relative"). Same window the css module clamps a single declaration to (percent
 * 10..1000), so a chain can never resolve outside what one declaration could. */
#define PV_FONT_REL_MIN 0.1
#define PV_FONT_REL_MAX 10.0

/* Deepest ancestor chain walked to compute an inherited font-size. Bounds a
 * stack buffer against an attacker-chosen nesting depth; past it the walk falls
 * back to the CSS initial size (a wrong `em` very deep inside a pathological
 * document, never a stack overflow). */
#define PV_FONT_CHAIN_MAX 256
#define PV_FONT_PCT_MIN 10
#define PV_FONT_PCT_MAX 1000

/* Rounds a font-size percent to int, clamped to the same window one declaration
 * gets. Clamping BEFORE the cast keeps the conversion defined for any input
 * (a double past INT_MAX is undefined behaviour when cast directly). */
static int round_pct(double pct) {
    if (!(pct > (double)PV_FONT_PCT_MIN)) return PV_FONT_PCT_MIN;
    if (pct > (double)PV_FONT_PCT_MAX) return PV_FONT_PCT_MAX;
    return (int)(pct + 0.5);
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

static char *dup_n(const char *s, size_t n) {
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
    r->text_transform = 0;
    r->letter_spacing = PV_LEN_UNSET;
    r->word_spacing = PV_LEN_UNSET;
    r->shadow_dx = 0;
    r->shadow_dy = 0;
    r->shadow_color = -1;
    r->opacity = -1;
    r->valign = 0;
    r->text_indent = PV_LEN_UNSET;
    r->white_space = 0;
    r->text_balance = 0;
    r->tab_size = 0;
    r->direction = 0;
    r->font_variant = 0;
    r->list_style_pos = 0;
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
    r->ctl_bare = 0;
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

/* Forward declaration: the iterative pre-order successor is defined below. */
static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);

/* Keystone (Stage 0): document-order element identity. page_view builds the same
 * pre-order element walk that dom_build uses, mapping each element pointer to its
 * 0-based id. Runs then stamp the id of their source element so the GUI can map a
 * painted block back to the live DOM node for event dispatch. */
/* A small open-addressed map pointer -> int: the per-element verdict on a
 * generated box (-2 display:none, -1 no box, >= 0 its box id), so the pseudo's
 * cascade runs ONCE per element even though every text node of it asks. Grows
 * by doubling at half load; OOM leaves it as is (the answer is recomputed). */
typedef struct pv_ptrmap {
    const void **key;
    int         *val;
    size_t       cap, n;
} pv_ptrmap;

static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k) {
    uintptr_t x = (uintptr_t)k;
    x ^= x >> 17;
    x *= (uintptr_t)0x9E3779B97F4A7C15ull;
    x ^= x >> 29;
    size_t i = (size_t)x & (m->cap - 1);
    while (m->key[i] != NULL && m->key[i] != k) i = (i + 1) & (m->cap - 1);
    return i;
}

static int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out) {
    if (m->cap == 0) return 0;
    size_t i = pv_ptrmap_slot(m, k);
    if (m->key[i] == NULL) return 0;
    *out = m->val[i];
    return 1;
}

static void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v) {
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

static void pv_ptrmap_free(pv_ptrmap *m) {
    free(m->key);
    free(m->val);
    m->key = NULL; m->val = NULL; m->cap = 0; m->n = 0;
}

#define PV_NODE_MAP_INIT_CAP 64

typedef struct pv_node_map {
    const lxb_dom_node_t **nodes;
    size_t count;
    size_t cap;
    pv_ptrmap index;   /* node -> id, so a lookup is O(1) instead of a scan */
    int explicit_ids;  /* ids came from a resolver: the ordinal of nodes[] is NOT the id */
} pv_node_map;

static int pv_node_map_init(pv_node_map *m) {
    m->nodes = (const lxb_dom_node_t **)calloc(PV_NODE_MAP_INIT_CAP, sizeof *m->nodes);
    if (m->nodes == NULL) return -1;
    m->count = 0;
    m->cap = PV_NODE_MAP_INIT_CAP;
    m->index = (pv_ptrmap){ NULL, NULL, 0, 0 };
    m->explicit_ids = 0;
    return 0;
}

static void pv_node_map_free(pv_node_map *m) {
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
static dom_node_id pv_node_map_id(const pv_node_map *m, const lxb_dom_node_t *node) {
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
static int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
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

void pv_set_text_ext(pv_view *v, const pv_text_ext *e) {
    if (v == NULL || v->count == 0 || e == NULL) return;
    pv_run *r = &v->runs[v->count - 1];
    r->font_family = e->font_family;
    r->fontface = e->fontface;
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
    r->shadow_dx = e->shadow_dx;
    r->shadow_dy = e->shadow_dy;
    r->shadow_color = e->shadow_color;
    r->opacity = e->opacity;
    r->valign = e->valign;
    r->text_indent = e->text_indent;
    r->white_space = e->white_space;
    r->text_balance = (e->text_balance == 1);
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

/* --- builder helpers --- */

/* Iterative pre-order successor of node within the subtree rooted at root. */
static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root) {
    if (node->first_child != NULL) return node->first_child;
    while (node != root && node->next == NULL) {
        if (node->parent == NULL) return NULL;
        node = node->parent;
    }
    if (node == root) return NULL;
    return node->next;
}

static int is_block_tag(lxb_tag_id_t t) {
    switch (t) {
        case LXB_TAG_BODY: case LXB_TAG_DIV: case LXB_TAG_P:
        case LXB_TAG_H1: case LXB_TAG_H2: case LXB_TAG_H3:
        case LXB_TAG_H4: case LXB_TAG_H5: case LXB_TAG_H6:
        case LXB_TAG_UL: case LXB_TAG_OL: case LXB_TAG_LI:
        case LXB_TAG_SECTION: case LXB_TAG_ARTICLE: case LXB_TAG_HEADER:
        case LXB_TAG_FOOTER: case LXB_TAG_NAV: case LXB_TAG_MAIN:
        case LXB_TAG_ASIDE: case LXB_TAG_BLOCKQUOTE: case LXB_TAG_PRE:
        case LXB_TAG_TABLE: case LXB_TAG_TR: case LXB_TAG_FIGURE:
        case LXB_TAG_FORM: case LXB_TAG_FIELDSET:         case LXB_TAG_DL:
        case LXB_TAG_DT: case LXB_TAG_DD:
        case LXB_TAG_MENU:
        case LXB_TAG_DETAILS: case LXB_TAG_SUMMARY:
            return 1;
        default:
            return 0;
    }
}

/* An element should be treated as block-like (eligible for box registration,
 * hbox, float) when its CSS display property indicates a block-level box, even
 * if the tag itself is normally inline. This lets author CSS like
 *   a { display: inline-block; width: 22px; }
 * actually create a box for the <a> tag. */
static int is_block_like(lxb_tag_id_t t, css_display display) {
    if (display == CSS_DISP_INLINE || display == CSS_DISP_CONTENTS) return 0;
    /* A flex or grid container generates a box whatever its tag (CSS Display 3
     * section 2): `<a style=display:flex>` is how card grids are written, and
     * leaving it to is_block_tag lost the card's height and background. */
    if (display == CSS_DISP_BLOCK || display == CSS_DISP_INLINE_BLOCK
        || display == CSS_DISP_LIST_ITEM || display == CSS_DISP_FLEX
        || display == CSS_DISP_GRID) return 1;
    /* Every box of the table family is a BLOCK CONTAINER (CSS 2.1 17.2): a
     * table, a row group, a row, a cell and a caption all establish a block
     * formatting context for their content. Only table-column generates no box
     * at all, so it is deliberately absent.
     *
     * Reaching is_block_tag for them meant a `figcaption{display:table-caption}`
     * -- how every MediaWiki thumbnail caption is written -- registered no box,
     * so nothing downstream could tell the caption apart from the picture it
     * describes. */
    if (display == CSS_DISP_TABLE || display == CSS_DISP_TABLE_ROW_GROUP ||
        display == CSS_DISP_TABLE_ROW || display == CSS_DISP_TABLE_CELL ||
        display == CSS_DISP_TABLE_CAPTION) return 1;
    return is_block_tag(t);
}

/* CSS 2.2 section 9.7: taking an element OUT OF FLOW -- position:absolute|fixed, or
 * any float other than none -- computes its `display` to `block`. An absolutely
 * positioned <span> is a block box, whatever its tag says.
 *
 * This matters beyond pedantry: without it such an element registered no box, and
 * with no box there is no entry in the positioned tree, so the right/bottom insets
 * box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip written on a <span> landed in the flow at full width instead of in
 * its corner. spec/page_view.md "position:absolute|fixed y float...". */
static int is_out_of_flow(const css_style *cs) {
    /* display:contents generates no box to take out of flow (Display 3 2.5). */
    if (cs->display == CSS_DISP_CONTENTS) return 0;
    return cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED
        || cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT;
}

/* is_block_like with the out-of-flow coercion applied. Takes the resolved style
 * because the answer depends on position/float, not just the declared display. */
static int is_block_like_style(lxb_tag_id_t t, const css_style *cs) {
    return is_out_of_flow(cs) || is_block_like(t, cs->display);
}

/* An element that can carry a BOX (border/background/padding rect). Table cells are
 * box-generating even though they are not block tags: they must not cause a block
 * break (a row of cells flows as one line through the grid container, and making
 * <td> a block tag would split multi-link nav cells), but `td { border: 1px solid }`
 * is one of the most common declarations on the web and used to paint nothing at all
 * because no box was ever registered for the cell. */
static int generates_box_style(lxb_tag_id_t t, const css_style *cs);

static int generates_box(lxb_tag_id_t t, css_display display) {
    /* Form controls (input/select/textarea/button) are inline-block by default
     * but can carry author CSS like position:absolute, opacity:0, borders, etc.
     * that need a box entry — otherwise they never register and the painter
     * ignores author styles on them entirely. */
    return is_block_like(t, display)
        || t == LXB_TAG_TD || t == LXB_TAG_TH
        || t == LXB_TAG_INPUT || t == LXB_TAG_SELECT
        || t == LXB_TAG_TEXTAREA || t == LXB_TAG_BUTTON;
}

/* generates_box with the out-of-flow coercion (see is_block_like_style). */
static int generates_box_style(lxb_tag_id_t t, const css_style *cs) {
    return is_out_of_flow(cs) || generates_box(t, cs->display);
}

/* Returns 1 when the element should cause a block break (start a new line).
 * display:inline-block and display:inline do NOT cause a break; they flow
 * inline while still being eligible for box registration. */
static int causes_block_break(lxb_tag_id_t t, css_display display) {
    if (display == CSS_DISP_INLINE || display == CSS_DISP_INLINE_BLOCK ||
        display == CSS_DISP_CONTENTS) return 0;
    /* A flex or grid container (and a list item) is block-LEVEL whatever its tag
     * (CSS Display 3 section 2): the text of `<a style=display:flex>` belongs to
     * the <a>, not to the block around it. */
    if (display == CSS_DISP_BLOCK || display == CSS_DISP_FLEX ||
        display == CSS_DISP_GRID || display == CSS_DISP_LIST_ITEM) return 1;
    return is_block_tag(t);
}

/* True iff an element has NO content of its own: no child elements and no
 * non-whitespace text. Such a decorated element (a styled bar/spacer/tile/icon)
 * is never reached by the text-node walk, so page_view emits a placeholder run
 * for it so its box reserves space and paints (spec/page_view.md §4 "Cajas
 * vacías"). Comment and other node types are ignored (they carry no content). */
/* True iff a TEXT node carries nothing but HTML whitespace (so it contributes no
 * content of its own). */
static lxb_tag_id_t node_tag(const lxb_dom_node_t *n);

/* True when an ancestor element of `n` (inclusive) is one whose UA style is
 * `white-space: pre` (HTML Rendering 15.3.3: pre, listing, xmp, plaintext). */
static int pre_ancestor(const lxb_dom_node_t *n) {
    for (int guard = 0; n != NULL && guard < 4096; ++guard, n = n->parent) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if (t == LXB_TAG_PRE || t == LXB_TAG_LISTING || t == LXB_TAG_XMP ||
            t == LXB_TAG_PLAINTEXT)
            return 1;
    }
    return 0;
}

static int text_node_is_blank(const lxb_dom_node_t *c) {
    lxb_dom_text_t *tx = lxb_dom_interface_text((lxb_dom_node_t *)c);
    const char *d = (const char *)tx->char_data.data.data;
    size_t len = tx->char_data.data.length;
    for (size_t i = 0; i < len; ++i) {
        char ch = d[i];
        if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r' && ch != '\f')
            return 0;
    }
    return 1;
}

/* element_is_content_leaf lives further down, next to the style cache it needs. */

/* User-agent box identity of a block-level element, from its lexbor tag id. Only the
 * tags the UA sheet gives a vertical margin need naming; everything else -- div,
 * section, header, article, footer, nav, main, the table family, the form family --
 * is BX_UA_NONE, which is the correct answer (no UA margin) and the fail-closed one.
 *
 * The lexbor id is page_view's own vocabulary, so the mapping lives here; the METRICS
 * behind each code stay in box_style's one table. spec/box_style.md 4d. */
static bx_ua_tag ua_tag_of(lxb_tag_id_t t) {
    switch (t) {
        case LXB_TAG_P:          return BX_UA_P;
        case LXB_TAG_H1:         return BX_UA_H1;
        case LXB_TAG_H2:         return BX_UA_H2;
        case LXB_TAG_H3:         return BX_UA_H3;
        case LXB_TAG_H4:         return BX_UA_H4;
        case LXB_TAG_H5:         return BX_UA_H5;
        case LXB_TAG_H6:         return BX_UA_H6;
        case LXB_TAG_UL:         return BX_UA_UL;
        case LXB_TAG_OL:         return BX_UA_OL;
        case LXB_TAG_MENU:       return BX_UA_MENU;
        case LXB_TAG_DL:         return BX_UA_DL;
        case LXB_TAG_PRE:        return BX_UA_PRE;
        case LXB_TAG_BLOCKQUOTE: return BX_UA_BLOCKQUOTE;
        case LXB_TAG_FIGURE:     return BX_UA_FIGURE;
        case LXB_TAG_HR:         return BX_UA_HR;
        case LXB_TAG_LI:         return BX_UA_LI;
        default:                 return BX_UA_NONE;
    }
}

static int heading_level(lxb_tag_id_t t) {
    switch (t) {
        case LXB_TAG_H1: return 1;
        case LXB_TAG_H2: return 2;
        case LXB_TAG_H3: return 3;
        case LXB_TAG_H4: return 4;
        case LXB_TAG_H5: return 5;
        case LXB_TAG_H6: return 6;
        default:         return 0;
    }
}

static int is_skipped_tag(lxb_tag_id_t t) {
    /* TEXTAREA/SELECT content is a control's value/label, emitted as a PV_INPUT,
     * not as page text; suppress their inner text from the normal walk. A <button>
     * is NOT here: its content is laid out like any box's (HTML Rendering 15.5.3).
     * NOSCRIPT is handled separately (in_skipped_subtree): its fallback content is
     * shown when JS is disabled and hidden when JS runs.
     * PROGRESS/METER/LEGEND content is captured as attributes/text and emitted
     * as PV_INPUT runs with their respective types.
     * VIDEO/AUDIO children are fallback content for browsers WITHOUT media
     * support; this browser renders the media element itself (PV_VIDEO run),
     * so the fallback text is never shown -- same as every modern engine. */
    /* SVG children are GEOMETRY, not prose: an <svg> is emitted whole as a PV_SVG
     * run, so its <text>/<title>/<desc> content must not also flow into the page
     * as paragraphs (it used to land mid-article as loose words). */
    return t == LXB_TAG_SCRIPT || t == LXB_TAG_STYLE || t == LXB_TAG_HEAD
        || t == LXB_TAG_TITLE
        || t == LXB_TAG_TEXTAREA || t == LXB_TAG_SELECT
        || t == LXB_TAG_PROGRESS || t == LXB_TAG_METER || t == LXB_TAG_LEGEND
        || t == LXB_TAG_VIDEO || t == LXB_TAG_AUDIO || t == LXB_TAG_SVG;
}

static lxb_tag_id_t node_tag(const lxb_dom_node_t *n) {
    return lxb_dom_element_tag_id(lxb_dom_interface_element((lxb_dom_node_t *)n));
}

/* Nonzero if any ancestor up to base is a non-rendered container. When js_enabled,
 * a <noscript> ancestor also suppresses content (the script would run, so the
 * fallback is hidden); when JS is off, <noscript> content IS rendered (a no-JS
 * browser shows the fallback). */
static int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                              int js_enabled) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_tag_id_t t = node_tag(p);
            if (is_skipped_tag(t)) return 1;
            if (t == LXB_TAG_NOSCRIPT && js_enabled) return 1;
            /* With scripting the <canvas> is a replaced element: its content is fallback
             * that is not rendered (HTML 4.12.5), like <noscript>. */
            if (t == LXB_TAG_CANVAS && js_enabled) return 1;
        }
        if (p == base) break;
    }
    return 0;
}

/* Largest color token value extracted from markup. A longer value is not a valid
 * color and is ignored (fail closed). */
#define PV_COLOR_TOKEN_MAX 64u

/* A color-valued legacy attribute (e.g. <font color>, bgcolor) as a packed
 * 0xRRGGBB, or -1. Not CSS: a separate fallback consulted only when no CSS
 * declaration for that channel won. */
static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len) {
    size_t cl = 0;
    const lxb_char_t *col =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)name, name_len, &cl);
    if (col != NULL && cl > 0 && cl < PV_COLOR_TOKEN_MAX) {
        char buf[PV_COLOR_TOKEN_MAX];
        memcpy(buf, col, cl);
        buf[cl] = '\0';
        cc_rgb rgb;
        cc_status st = cc_parse(buf, &rgb);
        if (st == CC_OK) return cc_pack(rgb);
        if (st == CC_TRANSPARENT) return CC_COLOR_TRANSPARENT;
        if (st == CC_CURRENT_COLOR) return CC_COLOR_CURRENT;
    }
    return -1;
}

static int font_color_attr(lxb_dom_element_t *el) {
    return color_attr(el, "color", 5);
}

/* --- author flex/grid container layout: structure, not author styling. render_doc
 * applies it ALWAYS, decoupled from caps.css (doctrine "Layout != estilo de autor");
 * only author colors/text-align/font-size stay gated. The display and its params
 * (gap/justify/columns) come from the css cascade (<style> + inline), resolved by
 * cch_element_style like the colors. --- */

#define PV_MAX_GRID_COLS    64

/* Anti-DoS bound on the BOX registry (spec/page_view.md). Distinct from
 * PV_MAX_CONTAINERS: a flex/grid container is a rare element, while a box is
 * generated by anything with a border, a background, padding or a vertical margin,
 * which on a real page is most of the document. Sized so no ordinary page is
 * truncated -- the front page of a news site registers a few hundred -- while a
 * page built to exhaust memory still stops. */
#define PV_MAX_BOXES        1024u

/* The box registry and the out-of-flow solver index the same ids, so a box the
 * registry accepts must be one the solver can address (include/box_tree.h). */
_Static_assert(PV_MAX_BOXES <= BT_MAX_POSITIONED,
               "PV_MAX_BOXES must fit the out-of-flow solver's per-box arrays");

/* Nearest-container info attached to a run, plus the flex per-item values (Stage 3):
 * grow/shrink/basis/order come from the ITEM element (the container's direct child on
 * the run's ancestor chain); direction from the container itself. Unset sentinels:
 * grow/shrink -1, basis/order CSS_LEN_UNSET, direction 0. `item` is that same direct
 * child (NULL = anonymous item: text directly inside the container); pv_build maps it
 * to the run's cont_item ordinal so inline fragments of one child share one item. */
typedef struct pv_cont_info {
    int id, display, gap, justify, cols;
    /* Grid track sizes of the container (0 auto / >0 px / <0 fr x100) and the
     * ITEM's grid-column span (tracked like grow/shrink via the previous element
     * on the walk; 0 = 1 column). */
    int col_w[PV_GRID_TRACKS];
    int col_span;
    int grow, shrink, basis, order, direction;
    const lxb_dom_node_t *item;
    /* Float context (spec/float.md): float_side/float_id from the nearest floated
     * self-or-ancestor block, float_clear from the run's own leaf block. */
    int float_side, float_id, float_clear;
    /* The float FOUNDER's own horizontal margins (spec/float.md §7c.1): px halves
     * signed, pct halves per-mille signed, 0 = none. Stamped when the founder is
     * found, so the band packer sizes outer (margin) boxes, not borders. */
    int float_ml, float_ml_pct, float_mr, float_mr_pct;
    int float_w, float_w_pct;   /* the founder's own declared width (pv_run.float_w) */
    int float_box;              /* the founder's own box id (pv_run.float_box), -1 none */
    int float_ow, float_ow_pct; /* the OUTERMOST founder's own width halves (pv_run.float_ow) */
    int float_obox;             /* the OUTERMOST founder's own box id (pv_run.float_obox), -1 none */
    /* The OUTERMOST float founder (spec/float.md §7d.1): the last (highest)
     * floated self-or-ancestor block on this run's chain. float_oid is its
     * group id (-1 = the nearest IS the outermost: single-level float, the
     * painter's old path); float_oside its css_float side; float_oml/oml_pct/
     * omr/omr_pct its own horizontal margins (same halves as above, for the
     * outer column's pack). The walk already visits every ancestor, so keeping
     * the last match costs nothing. Structure like float_id. */
    int float_oid, float_oside;
    int float_oml, float_oml_pct, float_omr, float_omr_pct;
/* flex-wrap / row-gap / align-items (CONTAINER); align-self (ITEM, tracked
 * like grow/shrink/basis/order via the previous element on the walk).
 * align_content / justify_items (CONTAINER), grid_rows / grid_flow (grid
 * container), row_span (ITEM) — 2026-07-12 batch. */
int wrap, row_gap, align_items, align_self;
int justify_self;   /* the ITEM's justify-self (css_align_kw) */
/* Main-axis auto margins of the ITEM (Flexbox 8.1): bit 1 = margin-left:auto,
 * bit 2 = margin-right:auto (PV_MAUTO_*). */
int mauto;
int align_content, justify_items;
int grid_rows, grid_flow, row_span;
/* Named grid placement (2026-08-14): the item's resolved cell, or -1 for auto.
 * Resolved on the trusted side from grid-template-areas + grid-area, so the
 * painter receives numbers and never a name. */
int grid_row_start, grid_col_start;
/* The box enclosing the container's items (see pv_run.cont_box_id): the container
 * element's own box, else the nearest box-carrying ancestor, else -1. box_pending
 * is the walk's bookkeeping -- set when the container itself carried no box, so the
 * first box found further out claims the slot. */
int box_id, box_pending;
/* Set when this container is the ANONYMOUS row synthesised for a parent whose
 * children are all inline-block: its justify comes from the INHERITED text-align,
 * which is only known once the ancestor walk finishes. */
int anon_row;
/* Ancestor container chain for this run, INNERMOST FIRST (anc_id[0] == id).
 * pv_build turns it into parent_id/parent_item links on the descriptor table,
 * which is what lets a nested container lay out as one item of its parent.
 * Bounded: past PV_CONT_DEPTH the outer levels are dropped and those containers
 * lay out as top level (degrades to today's flat behaviour, never crashes). */
int anc_id[PV_CONT_DEPTH];
const lxb_dom_node_t *anc_item[PV_CONT_DEPTH];
/* Flex/grid ITEM properties of anc_item[k] (the direct child of container
 * anc_id[k] on this run's chain). pv_build copies anc_item_*[k+1] onto the
 * descriptor of the container at anc_id[k], because that container occupies
 * anc_item[k+1]'s item slot in its parent anc_id[k+1] -- so the wrapper element's
 * flex props reach the parent even though the wrapper carries no run. */
int anc_item_grow[PV_CONT_DEPTH];
int anc_item_shrink[PV_CONT_DEPTH];
int anc_item_basis[PV_CONT_DEPTH];
int anc_item_order[PV_CONT_DEPTH];
int anc_item_align[PV_CONT_DEPTH];
int anc_item_jself[PV_CONT_DEPTH];
int anc_item_mauto[PV_CONT_DEPTH];
/* anc_item[k]'s raw grid placement sides (FX_GL_*), resolved against the PARENT's
 * tracks when the link is written (spec/grid_areas.md 6). */
int anc_item_gl[PV_CONT_DEPTH][4];
int anc_n;
} pv_cont_info;

/* Per-container item-ordinal tracker: ord[cid] is the ordinal last handed out for
 * container cid, node[cid] the direct-child element it belongs to. A run whose item
 * differs from the tracked one (or is NULL = anonymous) opens the next ordinal, so
 * consecutive runs of one child share it and nested-container interruptions do not
 * break the outer container's item continuity. */
typedef struct pv_item_track {
    const lxb_dom_node_t **node;   /* PV_MAX_CONTAINERS entries, heap (pv_build owns) */
    int *ord;
    /* (container, ordinal) of the items that white space separates from the item before
     * them (PV_BR_ATOM_SPACE); bounded, heap, pv_build owns. */
    int (*spaced)[2];
    size_t nspaced, spaced_cap;
} pv_item_track;

#define PV_ATOM_SPACE_MAX ((size_t)4096)

/* True iff collapsible white space separates element `item` from the sibling element
 * before it (comments ignored; non-blank text between them is content, not a gap). */
static int text_node_is_blank(const lxb_dom_node_t *c);
static int item_space_before(const lxb_dom_node_t *item) {
    int blank = 0;
    for (const lxb_dom_node_t *p = item->prev; p != NULL; p = p->prev) {
        if (p->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(p)) return 0;
            blank = 1;
        } else if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            return blank;
        }
    }
    return 0;
}

/* Ordinal for a run of container `cid` whose direct-child item is `item` (NULL =
 * anonymous: every such run is its own item). -1 when the run has no container. */
static int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item) {
    if (cid < 0 || (size_t)cid >= PV_MAX_CONTAINERS || tr->node == NULL) return -1;
    if (item == NULL || item != tr->node[cid]) {
        tr->ord[cid]++;
        tr->node[cid] = item;
        if (item != NULL && tr->nspaced < PV_ATOM_SPACE_MAX && item_space_before(item)) {
            if (tr->nspaced == tr->spaced_cap) {
                size_t nc = tr->spaced_cap ? tr->spaced_cap * 2 : 32;
                int (*g)[2] = realloc(tr->spaced, nc * sizeof *g);
                if (g == NULL) return tr->ord[cid];   /* the gap is lost, never the item */
                tr->spaced = g;
                tr->spaced_cap = nc;
            }
            tr->spaced[tr->nspaced][0] = cid;
            tr->spaced[tr->nspaced][1] = tr->ord[cid];
            ++tr->nspaced;
        }
    }
    return tr->ord[cid];
}

/* Author box model resolved for a run: horizontal placement (l/r insets, w cap,
 * centered) from the nearest block ancestor that declares a box, plus the leaf
 * block's own vertical-margin override (mt/mb, or PV_LEN_UNSET). */
typedef struct pv_box_info {
    int l, r, w, center, mt, mb;
    int w_pct;   /* per-mille width cap (Hito 32), 0 = none; LAST so the existing
                  * positional initializers keep meaning what they say */
    int ua;      /* bx_ua_tag of the block this box came from; rides beside mt/mb
                  * because it is what makes them meaningful when the author sets
                  * neither. Appended, same reason as w_pct. */
    /* Percentage halves of the same placement, per-mille of the containing
     * block WIDTH (all four of them: CSS 2.1 8.3/8.4 resolve even the vertical
     * margins against the width). 0 = none. Appended for the same reason. */
    int l_pct, r_pct, mt_pct, mb_pct;
    int mw, mw_pct;  /* max-width, its own <length-percentage> (tanda 40) */
    dom_node_id block_node;  /* the block element these placements belong to */
} pv_box_info;

/* The author text-presentation extensions struct (pv_text_ext) is public now
 * (include/page_view.h): each field resolves from the nearest ancestor that sets
 * it (they inherit in CSS). list_style drives the <li> marker (structural); the
 * rest are gated by caps.css downstream. */

/* CSS 2.1 11.2, pure: see the contract in page_view.h. */
int pv_content_hidden(int box_hidden, int run_visibility) {
    if (run_visibility == CSS_VIS_HIDDEN || run_visibility == CSS_VIS_COLLAPSE) return 1;
    if (run_visibility == CSS_VIS_VISIBLE) return 0;
    return box_hidden ? 1 : 0;
}

void pv_text_ext_reset(pv_text_ext *e) {
    if (e == NULL) return;
    e->font_family = 0; e->fontface = 0u; e->font_list[0] = '\0'; e->text_transform = 0;
    e->family_locked = 0;
    e->size_from_medium = 0;
    e->letter_spacing = PV_LEN_UNSET; e->word_spacing = PV_LEN_UNSET;
    e->shadow_dx = 0; e->shadow_dy = 0; e->shadow_color = -1;
    e->opacity = -1; e->valign = 0; e->text_indent = PV_LEN_UNSET;
    e->white_space = 0; e->list_style = 0; e->text_balance = -1;
    e->text_overflow = 0; e->word_break = 0;
    e->visibility = 0;
    e->text_decoration_color = -1;
    e->text_decoration_style = 0;
    e->text_decoration_thickness = -1;
    e->text_underline_offset = CSS_LEN_UNSET;
    e->tab_size = 0; e->direction = 0; e->font_variant = 0; e->list_style_pos = 0;
    e->image_rendering = 0;
    e->caret_color = -1;
    e->object_fit = 0;
    e->object_pos = 0;
    e->text_fill = -1;
    e->bgclip_seen = 0;
    e->bgclip_src_bg = -1;
    e->grad_text_n = 0;
    e->grad_text_angle = 0;
    for (int gt = 0; gt < 4; ++gt) e->grad_text_c[gt] = -1;
}

/* Merges one ancestor's resolved css_style into ext, nearest ancestor first (a field
 * already set is not overwritten — keeps the nearest, matching inheritance). */
static void pv_text_ext_merge(pv_text_ext *e, const css_style *cs) {
    /* font-family is ONE property: the nearest element that declares it decides
     * the bucket, the @font-face and the name list together (a face-less
     * `pre{font-family:Consolas,monospace}` must not borrow body's webfont). */
    if (!e->family_locked &&
        (cs->font_family != CSS_FF_UNSET || cs->fontface != 0u || cs->font_list[0] != '\0')) {
        if (e->font_family == 0) e->font_family = cs->font_family != CSS_FF_UNSET ? cs->font_family : 0;
        if (e->fontface == 0u) e->fontface = cs->fontface;
        if (e->font_list[0] == '\0')
            memcpy(e->font_list, cs->font_list, sizeof e->font_list);
        e->family_locked = 1;
    }
    if (e->text_transform == 0 && cs->text_transform != CSS_TT_UNSET) e->text_transform = cs->text_transform;
    if (e->letter_spacing == PV_LEN_UNSET && cs->letter_spacing != CSS_LEN_UNSET)
        e->letter_spacing = cs->letter_spacing;
    if (e->word_spacing == PV_LEN_UNSET && cs->word_spacing != CSS_LEN_UNSET)
        e->word_spacing = cs->word_spacing;
    if (e->shadow_color == -1 && cs->shadow_color != -1) {
        e->shadow_dx = cs->shadow_dx; e->shadow_dy = cs->shadow_dy;
        e->shadow_color = cs->shadow_color;
    }
    if (e->opacity == -1 && cs->opacity != -1) e->opacity = cs->opacity;
    if (e->valign == 0 && cs->valign != CSS_VA_UNSET) e->valign = cs->valign;
    if (e->text_indent == PV_LEN_UNSET && cs->text_indent != CSS_LEN_UNSET)
        e->text_indent = cs->text_indent;
    if (e->white_space == 0 && cs->white_space != CSS_WS_UNSET) e->white_space = cs->white_space;
    if (e->text_balance < 0 && cs->text_balance >= 0) e->text_balance = cs->text_balance;
    if (e->list_style == 0 && cs->list_style != CSS_LS_UNSET) e->list_style = cs->list_style;
    if (e->text_overflow == 0 && cs->text_overflow != CSS_TO_UNSET)
        e->text_overflow = cs->text_overflow;
    if (e->word_break == 0 && cs->word_break != CSS_WB_UNSET) e->word_break = cs->word_break;
    /* visibility inherits (CSS 2.1 11.2). Nearest-ancestor-wins is what lets a
     * descendant declare `visible` and reappear inside a hidden subtree. */
    if (e->visibility == 0 && cs->visibility != CSS_VIS_UNSET) e->visibility = cs->visibility;
    if (e->text_decoration_color == -1 && cs->text_decoration_color != -1)
        e->text_decoration_color = cs->text_decoration_color;
    if (e->text_decoration_style == 0 && cs->text_decoration_style != CSS_TDS_UNSET)
        e->text_decoration_style = cs->text_decoration_style;
    if (e->text_decoration_thickness == -1 && cs->text_decoration_thickness != -1)
        e->text_decoration_thickness = cs->text_decoration_thickness;
    if (e->text_underline_offset == CSS_LEN_UNSET && cs->text_underline_offset != CSS_LEN_UNSET)
        e->text_underline_offset = cs->text_underline_offset;
    if (e->tab_size == 0 && cs->tab_size > 0) e->tab_size = cs->tab_size;
    if (e->direction == 0 && cs->direction != CSS_DIR_UNSET) e->direction = cs->direction;
    if (e->font_variant == 0 && cs->font_variant != CSS_FV_UNSET) e->font_variant = cs->font_variant;
    if (e->list_style_pos == 0 && cs->list_style_pos != CSS_LP_UNSET) e->list_style_pos = cs->list_style_pos;
    if (e->image_rendering == 0 && cs->image_rendering != CSS_IR_UNSET)
        e->image_rendering = cs->image_rendering;
    /* caret-color: an explicit `auto` (CSS_LEN_AUTO) on a nearer ancestor is a
     * resolved value -- it stops the walk, and pv_set_text_ext maps it to -1. */
    if (e->caret_color == -1 && cs->caret_color != -1) e->caret_color = cs->caret_color;
    if (e->object_fit == 0 && cs->object_fit != CSS_OFI_UNSET) e->object_fit = cs->object_fit;
    if (e->object_pos == 0 && cs->object_pos != 0) e->object_pos = cs->object_pos;
    /* Gradient text (2026-07-19): -webkit-text-fill-color inherits like color;
     * the NEAREST ancestor with background-clip:text latches its background
     * (gradient or solid) as the glyph fill source. */
    if (e->text_fill == -1 && cs->text_fill_color != -1) e->text_fill = cs->text_fill_color;
    if (!e->bgclip_seen && cs->bg_clip == CSS_BGC_TEXT) {
        e->bgclip_seen = 1;
        if (cs->bg_grad_n >= 2) {
            e->grad_text_n = cs->bg_grad_n;
            e->grad_text_angle = cs->bg_grad_angle;
            for (int gt = 0; gt < 4; ++gt) e->grad_text_c[gt] = cs->bg_grad_c[gt];
        } else if (cs->background >= 0) {
            e->bgclip_src_bg = cs->background;
        }
    }
}

/* True if the resolved style declares any HORIZONTAL box property, in either
 * half of the <length-percentage>: `width: 50%` states a width just as much as
 * `width: 400px` does. */
static int css_has_hbox(const css_style *cs) {
    return cs->margin_left != CSS_LEN_UNSET || cs->margin_right != CSS_LEN_UNSET ||
           cs->pad_left   != CSS_LEN_UNSET || cs->pad_right   != CSS_LEN_UNSET ||
           cs->width != CSS_LEN_UNSET || cs->max_width != CSS_LEN_UNSET ||
           cs->pct[CSS_PCT_WIDTH] != 0 || cs->pct[CSS_PCT_MAX_WIDTH] != 0 ||
           cs->pct[CSS_PCT_MARGIN_LEFT] != 0 || cs->pct[CSS_PCT_MARGIN_RIGHT] != 0 ||
           cs->pct[CSS_PCT_PAD_LEFT] != 0 || cs->pct[CSS_PCT_PAD_RIGHT] != 0 ||
           cs->min_width > 0;
}

/* Pre-resolves the horizontal box (px) into a run's wire fields: l/r insets =
 * padding + non-auto margin of each side (clamped >= 0); w = the tightest of
 * width/max-width (0 = none); center = margin: 0 auto with a width cap. */
/* The PV_MAUTO_* bits of an element's own horizontal auto margins. */
static int pv_mauto_of(const css_style *cs) {
    return ((cs->margin_left == CSS_LEN_AUTO) ? PV_MAUTO_LEFT : 0)
         | ((cs->margin_right == CSS_LEN_AUTO) ? PV_MAUTO_RIGHT : 0)
         | ((cs->margin_top == CSS_LEN_AUTO) ? PV_MAUTO_TOP : 0)
         | ((cs->margin_bottom == CSS_LEN_AUTO) ? PV_MAUTO_BOTTOM : 0);
}

static void css_hbox_resolve(const css_style *cs, pv_box_info *out) {
    int ml = cs->margin_left, mr = cs->margin_right;
    int pl = (cs->pad_left  != CSS_LEN_UNSET) ? cs->pad_left  : 0;
    int pr = (cs->pad_right != CSS_LEN_UNSET) ? cs->pad_right : 0;
    int l = pl + ((ml != CSS_LEN_UNSET && ml != CSS_LEN_AUTO) ? ml : 0);
    int r = pr + ((mr != CSS_LEN_UNSET && mr != CSS_LEN_AUTO) ? mr : 0);
    /* An intrinsic sizing keyword is not a px cap: it names a measurement, and the
     * measurement this engine takes for an undeclared dimension IS content sizing
     * (CSS Sizing 3 section 5.1). Feeding the sentinel forward as a length would
     * hand layout a large negative width, so it reads as "no cap" here -- the same
     * answer `auto` gets -- and the keyword survives in cs->width for the
     * shrink-to-fit path that can act on it. */
    int cw = CSS_LEN_IS_INTRINSIC(cs->width) ? CSS_LEN_UNSET : cs->width;
    int cmw = CSS_LEN_IS_INTRINSIC(cs->max_width) ? CSS_LEN_UNSET : cs->max_width;
    /* width and max-width are two <length-percentage> values, each kept whole
     * (px half + per-mille half) and only compared at layout, where the basis is
     * known (bx_width_cap2). Racing their px halves and their percentage halves
     * separately and then SUMMING the winners turned `width:100%;max-width:768px`
     * into 768px + 100% = no cap at all. */
    int w = (cw != CSS_LEN_UNSET) ? cw : CSS_LEN_UNSET;
    int wp = (cs->pct[CSS_PCT_WIDTH] > 0) ? cs->pct[CSS_PCT_WIDTH] : 0;
    int mwp = (cs->pct[CSS_PCT_MAX_WIDTH] > 0) ? cs->pct[CSS_PCT_MAX_WIDTH] : 0;
    out->mw = (cmw != CSS_LEN_UNSET && (cmw > 0 || (mwp > 0 && cmw != CSS_LEN_AUTO)))
              ? cmw : 0;
    out->mw_pct = mwp;
    /* The inset percentages add exactly like the px ones: padding and margin on
     * one side share the containing block width as their basis, so their
     * per-mille shares are additive (CSS 2.1 8.3/8.4). An `auto` margin has no
     * percentage half by definition. */
    int lp = cs->pct[CSS_PCT_PAD_LEFT]  + ((ml != CSS_LEN_AUTO) ? cs->pct[CSS_PCT_MARGIN_LEFT]  : 0);
    int rp = cs->pct[CSS_PCT_PAD_RIGHT] + ((mr != CSS_LEN_AUTO) ? cs->pct[CSS_PCT_MARGIN_RIGHT] : 0);
    /* margin + padding: negative only through a negative margin (padding is >= 0), which
     * is real and pulls the box outward (CSS 2.1 10.3.3), so it is kept, not clamped. */
    out->l = l;
    out->r = r;
    /* A negative px half is real when a percentage half rides with it: it is
     * `calc(50% - 16px)`, the gutter-aware column width of every grid. */
    out->w = (w != CSS_LEN_UNSET && (w > 0 || (wp > 0 && !CSS_LEN_IS_INTRINSIC(w)
                                                && w != CSS_LEN_AUTO))) ? w : 0;
    out->w_pct = wp;
    out->l_pct = lp;
    out->r_pct = rp;
    /* An intrinsic width (fit-content / max-content) is a definite shrink-wrapped
     * width once measured, so auto margins centre it like any other declared one. */
    out->center = (ml == CSS_LEN_AUTO && mr == CSS_LEN_AUTO &&
                   (out->w > 0 || wp > 0 || out->mw > 0 || out->mw_pct > 0 ||
                    cs->width == CSS_LEN_FIT_CONTENT || cs->width == CSS_LEN_MAX_CONTENT)) ? 1 : 0;
}

/* True if the resolved style declares any paintable box (border/padding/radius/
 * shadow/outline). box-sizing alone is not a box (it only matters with a width). */
/* A real (non-static) position makes a block box-carrying too, so its position/insets/
 * z-index ride the box-def tree (painted for relative; carried for the box engine). */
static int css_has_position(const css_style *cs) {
    return cs->position == CSS_POS_RELATIVE || cs->position == CSS_POS_ABSOLUTE ||
           cs->position == CSS_POS_FIXED   || cs->position == CSS_POS_STICKY;
}

/* A side whose border the author zeroed (`border:0`, `border-width:0`) or switched off
 * (`border:none`); an unset side is the UA's, so it keeps its frame. */
static int border_side_cleared(int width, int style) {
    return width == 0 || style == CSS_BST_NONE;
}

/* The author cleared the control's frame on all four sides (pure): Firefox then paints
 * no native field chrome at all. */
static int pv_control_frame_cleared(const css_style *cs) {
    return cs != NULL &&
           border_side_cleared(cs->border_top_width, cs->border_top_style) &&
           border_side_cleared(cs->border_right_width, cs->border_right_style) &&
           border_side_cleared(cs->border_bottom_width, cs->border_bottom_style) &&
           border_side_cleared(cs->border_left_width, cs->border_left_style);
}

/* A text field whose author frame replaces the native chrome (frame cleared, a border
 * or a radius: the painter then draws no field of its own) still has the UA's
 * `background-color: Field` unless the author set one (HTML Rendering 15.5.15): Firefox
 * paints jkanime's `border:0;border-radius:25px` search box white, not see-through. */
static void ua_field_background(pv_box_def *d, int frame_cleared) {
    if (d == NULL || d->bg_rgb != -1 || d->grad_n > 0 || d->bg_image_url[0] != '\0') return;
    int framed = frame_cleared || d->border_radius > 0 || d->bord_tw > 0 || d->bord_rw > 0
              || d->bord_bw > 0 || d->bord_lw > 0;
    if (framed) d->bg_rgb = PV_UA_FIELD_BG;
}

static int css_has_boxdeco(const css_style *cs) {
    /* A ZERO-valued edge is not decoration: `padding: 0` / `border: 0` (the
     * universal reset half the web ships) paints nothing and insets nothing, and
     * registering a box for it makes the painter flush lines at every element
     * (e.g. every `td {padding:0}` cell of a flowed table split its row).
     * Same for `visibility: visible` (the default, declared or not). */
    return cs->pad_top > 0 || cs->pad_right > 0 ||
           cs->pad_bottom > 0 || cs->pad_left > 0 ||
           /* ...and the percentage half: `padding-top:56.25%` (the aspect-ratio
            * box of every thumbnail grid) has no px half at all. */
           cs->pct[CSS_PCT_PAD_TOP] > 0 || cs->pct[CSS_PCT_PAD_RIGHT] > 0 ||
           cs->pct[CSS_PCT_PAD_BOTTOM] > 0 || cs->pct[CSS_PCT_PAD_LEFT] > 0 ||
           cs->border_top_width > 0 || cs->border_right_width > 0 ||
           cs->border_bottom_width > 0 || cs->border_left_width > 0 ||
           (cs->border_radius != CSS_LEN_UNSET && cs->border_radius > 0) ||
           (cs->border_radius_tr != CSS_LEN_UNSET && cs->border_radius_tr > 0) ||
           (cs->border_radius_br != CSS_LEN_UNSET && cs->border_radius_br > 0) ||
           (cs->border_radius_bl != CSS_LEN_UNSET && cs->border_radius_bl > 0) ||
           cs->pct[CSS_PCT_RADIUS_TL] > 0 || cs->pct[CSS_PCT_RADIUS_TR] > 0 ||
           cs->pct[CSS_PCT_RADIUS_BR] > 0 || cs->pct[CSS_PCT_RADIUS_BL] > 0 ||
           cs->box_shadow_color != -1 ||
           (cs->outline_width != CSS_LEN_UNSET && cs->outline_width > 0) ||
           css_has_position(cs) ||
           cs->visibility == CSS_VIS_HIDDEN || cs->visibility == CSS_VIS_COLLAPSE ||
           cs->overflow_x != CSS_OF_UNSET ||
           cs->overflow_y != CSS_OF_UNSET || cs->cursor != CSS_CUR_UNSET ||
           /* pointer-events / content-visibility:hidden alone make the box worth
            * tracking (hit-test skip / the visibility fold need the def). */
           cs->pointer_events != CSS_PE_UNSET ||
           cs->content_visibility == CSS_CV_HIDDEN ||
           /* A non-zero VERTICAL MARGIN alone makes the box worth tracking. A margin
            * is space OUTSIDE the border box, so the only place the painter can
            * apply it is where that element's box begins -- and without a box entry
            * it had nowhere to live. The engine only ever carried the NEAREST block
            * ancestor's margins on the text run, so an undecorated wrapper
            * (`section { margin-bottom: 24px }` around a couple of <div>s, or any
            * `.row`/`.section`/`.stack` class whose whole job is vertical rhythm)
            * lost its margins entirely -- and a page whose blocks are all decorated
            * boxes had no run to carry anything at all. Zero and `auto` are not
            * margins for this purpose: `margin: 0` is the universal reset and
            * registering a box for it would make the painter flush a line at every
            * element that ships one. Negative counts -- overlapping borders with
            * `margin-top:-1px` is exactly a case that must survive. */
           (cs->margin_top != CSS_LEN_UNSET && cs->margin_top != CSS_LEN_AUTO &&
            cs->margin_top != 0) ||
           (cs->margin_bottom != CSS_LEN_UNSET && cs->margin_bottom != CSS_LEN_AUTO &&
            cs->margin_bottom != 0) ||
           cs->pct[CSS_PCT_MARGIN_TOP] != 0 || cs->pct[CSS_PCT_MARGIN_BOTTOM] != 0 ||
           /* HORIZONTAL margins generate a box too: `margin-right: 320px` on a bare
            * block (no padding/border/width) is how a two-column layout reserves the
            * gap for a floated sidebar (CSS 2.1 section 10.3.3 -- an auto-width
            * block's used width shrinks by its margins). Without a box the painter
            * had nowhere to apply the right margin, so the main column of slashdot's
            * float+margin layout painted at full page width with the rail pushed
            * below instead of beside it. `auto` is excluded (that is the centring
            * idiom, handled by box_center) and zero is the reset, as above. */
           (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO &&
            cs->margin_left != 0) ||
           (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO &&
            cs->margin_right != 0) ||
           cs->pct[CSS_PCT_MARGIN_LEFT] != 0 || cs->pct[CSS_PCT_MARGIN_RIGHT] != 0 ||
           /* Author vertical dimensions or aspect-ratio alone make the box worth
            * tracking (the painter needs them at open_box). */
           cs->height > 0 || cs->min_height > 0 || cs->max_height > 0 ||
           (cs->aspect_num > 0 && cs->aspect_den > 0) ||
           /* min-width alone too: a div with only `min-width:Npx` is a paintable
            * floor; the painter needs the box entry to honour it. */
           cs->min_width > 0 ||
           /* ...and a declared WIDTH, for the same reason the declared HEIGHT
            * above needs one. It matters most for a flex/grid container: its
            * items are laid out inside the box the painter finds for it, so a
            * `.row{display:flex;width:300px}` with no other decoration had no
            * box at all and its items wrapped against the PAGE width instead of
            * the 300px the author declared. */
           (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID
            ? (cs->width > 0 || cs->pct[CSS_PCT_WIDTH] > 0 ||
               cs->max_width > 0 || cs->pct[CSS_PCT_MAX_WIDTH] > 0)
            : 0) ||
           /* A multi-column container is a box even with no decoration at all:
            * the painter fragments its content into columns, which it can only
            * do from a box def. `.refs { column-count: 3 }` on a bare <div> is
            * the entire wikipedia reference-list idiom. */
           cs->column_count > 0 || cs->column_width > 0 ||
           /* A clamped block needs a box for the painter to cut its lines in. */
           cs->line_clamp > 0 ||
           /* a linear-gradient background needs the box machinery to paint (a solid
            * background alone still rides the runs, unchanged). */
           cs->bg_grad_n >= 2 ||
           /* M1.1 increments 3-4 / M1.2: opacity, mix-blend-mode, isolation and
            * transform all need the box def to reach the painter's group-
            * compositing path (gui/browser_ui.c box_forms_stacking_context) --
            * without a box entry a plain `<div style="opacity:.5">` (no padding/
            * border/position alongside it) would silently never fade, exactly
            * the class of bug this whole box-registration gate exists to avoid
            * for every other author-CSS box property above. */
           cs->opacity != -1 || cs->mix_blend_mode != CSS_MB_UNSET ||
           cs->isolation != CSS_ISO_UNSET ||
           cs->transform_tx != CSS_LEN_UNSET || cs->transform_ty != CSS_LEN_UNSET ||
           cs->pct[CSS_PCT_TRANSLATE_X] != 0 || cs->pct[CSS_PCT_TRANSLATE_Y] != 0 ||
           cs->transform_sx != CSS_LEN_UNSET || cs->transform_sy != CSS_LEN_UNSET ||
           cs->transform_rotate != CSS_LEN_UNSET ||
           /* M1.2c: skew triggers like any other transform function; origin
            * alone is inert (no transform -> nothing to pivot). */
           cs->transform_skx != CSS_LEN_UNSET || cs->transform_sky != CSS_LEN_UNSET ||
           /* background-image: url(...) (2026-07-16): same reasoning as the
            * gradient case above -- a `<div style="background-image:url(x)">`
            * with no other box-triggering property alone still needs the box
            * def to reach the painter's image path. */
            cs->bg_image_url[0] != '\0' ||
            cs->bg_image_url2[0] != '\0' ||
            /* animation-duration (Phase R1): a box with an animation needs the box
             * def for the painter's animation-tick path. */
            cs->anim_duration_ms > 0 ||
            /* filter (Phase R3): needs box def for group compositing path */
            cs->filter_blur > 0 || cs->filter_grayscale > 0 ||
            cs->filter_brightness > 0 || cs->filter_contrast > 0 ||
            cs->filter_sepia > 0 || cs->filter_invert > 0 ||
            cs->filter_saturate > 0 || cs->filter_hue_rotate > 0 ||
            /* drop-shadow (2026-07-19): same group-compositing reasoning */
            cs->filter_drop_color != -1 ||
            /* backdrop-filter (2026-07-19): needs the box def for the painter's
             * backdrop-sampling path, same reasoning as filter. */
            cs->backdrop_blur > 0 ||
            /* clip:rect(...) (2026-07-30): a positioned box with a clip rect
             * needs the box def so paint_positioned_one can apply the Cairo
             * clip. Without the box entry the painter never sees it. */
            cs->clip_top != CSS_LEN_UNSET || cs->clip_right != CSS_LEN_UNSET ||
            cs->clip_bottom != CSS_LEN_UNSET || cs->clip_left != CSS_LEN_UNSET ||
            cs->content_str[0] != '\0';
}

/* Document-order registry of flex/grid container nodes, so the runs of one
 * container share a stable id. */
typedef struct pv_container_reg {
    /* `cap` entries each, on the heap: at PV_MAX_CONTAINERS the two arrays are far
     * too large for the worker's stack (cont_reg_init / cont_reg_free). */
    const lxb_dom_node_t **node;
    /* Per-container parameters + parent linkage (2026-07-31). Mirrors pv_box_reg's
     * def[] array: the registry is the one place that knows a container by identity,
     * so it is also the one place that describes it. See pv_cont_def. */
    pv_cont_def           *def;
    size_t cap;
    size_t count;
    const struct pv_node_map *nodes;  /* element ids (block_node), or NULL */
} pv_container_reg;

/* Resets a descriptor to "registered but undescribed": no parent, no parameters. */
static void cont_def_reset(pv_cont_def *d) {
    memset(d, 0, sizeof *d);
    d->parent_id = -1;
    d->parent_item = -1;
    d->row_gap = -1;
    d->box_id = -1;
    d->item_grow = -1;
    d->item_shrink = -1;
    d->item_basis = CSS_LEN_UNSET;
    d->item_order = CSS_LEN_UNSET;
    d->item_align_self = CSS_AK_UNSET;
    d->item_justify_self = CSS_AK_UNSET;
    d->item_mauto = 0;
    d->item_col_start = -1;
    d->item_row_start = -1;
    d->node_id = DOM_NODE_NONE;
}

/* Allocates a registry of `cap` slots. 0 on success; on OOM the registry stays
 * empty with cap 0, so every container_id() fails closed to -1. */
static int cont_reg_init(pv_container_reg *reg, size_t cap) {
    memset(reg, 0, sizeof *reg);
    reg->node = calloc(cap, sizeof *reg->node);
    reg->def = calloc(cap, sizeof *reg->def);
    if (reg->node == NULL || reg->def == NULL) {
        free(reg->node); free(reg->def);
        reg->node = NULL; reg->def = NULL;
        return -1;
    }
    reg->cap = cap;
    return 0;
}

static void cont_reg_free(pv_container_reg *reg) {
    free(reg->node); free(reg->def);
    memset(reg, 0, sizeof *reg);
}

/* Id of node in reg, registering it on first sight. -1 when reg is full. */
static int container_id(pv_container_reg *reg, const lxb_dom_node_t *node) {
    for (size_t i = 0; i < reg->count; ++i)
        if (reg->node[i] == node) return (int)i;
    if (reg->count >= reg->cap) return -1;
    reg->node[reg->count] = node;
    cont_def_reset(&reg->def[reg->count]);
    reg->def[reg->count].node_id = pv_node_map_id(reg->nodes, node);
    return (int)reg->count++;
}

/* Links the ancestor container chain of one run onto the descriptor table: for each
 * pair (inner, outer) on the chain, records that `inner` is item N of `outer`. The
 * ordinal comes from the SAME per-container tracker the runs use, called here in
 * document order, so a nested container occupies exactly one of its parent's item
 * slots -- interleaved with the parent's own direct runs, in the right order.
 *
 * Idempotent per (inner, outer): the link is written every time a run of `inner` is
 * seen, and item_ordinal only advances when the direct-child element changes, so
 * repeated calls for the same child keep the same ordinal. */
static void link_cont_chain(pv_container_reg *reg, pv_item_track *tr,
                            const pv_cont_info *cont) {
    if (reg == NULL || tr == NULL || cont == NULL) return;
    for (int k = 0; k + 1 < cont->anc_n; ++k) {
        int inner = cont->anc_id[k];
        int outer = cont->anc_id[k + 1];
        if (inner < 0 || (size_t)inner >= reg->count) continue;
        if (outer < 0 || (size_t)outer >= reg->count) continue;
        reg->def[inner].parent_id = outer;
        reg->def[inner].parent_item = item_ordinal(tr, outer, cont->anc_item[k + 1]);
        /* The flex props of the wrapper element (outer's direct child = anc_item[k+1])
         * that `inner` sits inside: this is how a nested container's item grow/shrink/
         * basis/order/align-self reach its parent's layout. */
        reg->def[inner].item_grow       = cont->anc_item_grow[k + 1];
        reg->def[inner].item_shrink     = cont->anc_item_shrink[k + 1];
        reg->def[inner].item_basis      = cont->anc_item_basis[k + 1];
        reg->def[inner].item_order      = cont->anc_item_order[k + 1];
        reg->def[inner].item_align_self = cont->anc_item_align[k + 1];
        reg->def[inner].item_justify_self = cont->anc_item_jself[k + 1];
        reg->def[inner].item_mauto      = cont->anc_item_mauto[k + 1];
        const int *gl = cont->anc_item_gl[k + 1];
        const pv_cont_def *od = &reg->def[outer];
        int pos, span;
        fx_grid_line_resolve(gl[0], gl[1], od->cols > 0 ? od->cols : 0, &pos, &span);
        reg->def[inner].item_col_start = pos;
        reg->def[inner].item_col_span  = (span > 1) ? span : 0;
        fx_grid_line_resolve(gl[2], gl[3], od->rows > 0 ? od->rows : 0, &pos, &span);
        reg->def[inner].item_row_start = pos;
        reg->def[inner].item_row_span  = (span > 1) ? span : 0;
    }
}

/* A data table's grid container is synthesised from its cells, so resolve_context never
 * sees it on a run's ancestor chain. Link it as an item of the container that encloses
 * the cell (chain[0]): the chain with the table prepended is exactly what
 * link_cont_chain consumes, with every per-item array shifted by one. Written once per
 * table (parent_id is the "already linked" mark). */
static void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid,
                            const pv_cont_info *cont) {
    if (reg == NULL || tr == NULL || cont == NULL || cont->anc_n < 1) return;
    if (cid < 0 || (size_t)cid >= reg->count || reg->def[cid].parent_id >= 0) return;
    if (cont->anc_id[0] == cid) return;
    pv_cont_info ext = *cont;
    int n = cont->anc_n < PV_CONT_DEPTH ? cont->anc_n : PV_CONT_DEPTH - 1;
    for (int a = n; a > 0; --a) {
        ext.anc_id[a] = cont->anc_id[a - 1];
        ext.anc_item[a] = cont->anc_item[a - 1];
        ext.anc_item_grow[a] = cont->anc_item_grow[a - 1];
        ext.anc_item_shrink[a] = cont->anc_item_shrink[a - 1];
        ext.anc_item_basis[a] = cont->anc_item_basis[a - 1];
        ext.anc_item_order[a] = cont->anc_item_order[a - 1];
        ext.anc_item_align[a] = cont->anc_item_align[a - 1];
        ext.anc_item_jself[a] = cont->anc_item_jself[a - 1];
        ext.anc_item_mauto[a] = cont->anc_item_mauto[a - 1];
        memcpy(ext.anc_item_gl[a], cont->anc_item_gl[a - 1], sizeof ext.anc_item_gl[a]);
    }
    ext.anc_id[0] = cid;
    ext.anc_item[0] = NULL;
    ext.anc_n = n + 1;
    link_cont_chain(reg, tr, &ext);
}



/* Stamps the last run with its element's layout annotation: container membership
 * and item slot, flex/grid item properties, float band and author box. Shared by a
 * text run and by the ::before run that opens the same element's first line (CSS
 * 2.1 12.1): the marker must ride the SAME float/container/box or the painter
 * separates the two -- a floated upvote triangle became a full-width row. */
static void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                              const pv_cont_info *cont, const pv_box_info *box) {
    pv_set_container(v, cont->id, cont->display, cont->gap, cont->justify, cont->cols,
                     cont->wrap, cont->row_gap, cont->align_items);
    pv_set_grid(v, cont->col_w, PV_GRID_TRACKS, cont->col_span);
    pv_set_grid_rows(v, cont->grid_rows);
    pv_set_cont_box(v, cont->box_id);
    pv_set_row_span(v, cont->row_span);
    pv_set_grid_area(v, cont->grid_row_start, cont->grid_col_start);
    pv_set_flex(v, cont->grow, cont->shrink, cont->basis, cont->order, cont->direction,
                cont->align_self);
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
    pv_set_box(v, box->l, box->r, box->w, box->center, box->mt, box->mb);
    pv_set_ua_tag(v, box->ua);
    pv_set_box_pct(v, box->w_pct, box->l_pct, box->r_pct, box->mt_pct, box->mb_pct);
    pv_set_box_maxw(v, box->mw, box->mw_pct);
    pv_set_block_node(v, box->block_node);
}

/* The ::after of an element that has children is emitted when the walk LEAVES the element,
 * so everything it must ride is captured when it is armed: the element's own container,
 * item and block annotation, and the text style of its last text. A generated run that
 * carries none of it (the case when the pseudo has no box of its own) is a stray run
 * outside the flex/grid item, which ends the item's band and starts the next item on a
 * fresh one. */
typedef struct pv_after_pending {
    const lxb_dom_node_t *el;   /* element whose ::after is pending, NULL = none */
    char *text;                 /* owned generated content */
    int box;                    /* generated box id, -1 = none */
    int brk;                    /* generated box is block-level */
    int bdeco, indent;          /* the element's own block box and list indent */
    int heading;                /* the element's heading level: generated text rides its text style */
    int align, font_scale, font_abs, line_scale, text_decoration;
    int color;                  /* the generated text's colour, -1 = none declared */
    int bold, italic;           /* the generated text's emphasis (pseudo_text_style) */
    pv_cont_info cont;
    pv_box_info boxinfo;
    pv_text_ext ext;
} pv_after_pending;

static pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                                    pv_after_pending *ap, int node_id,
                                    const css_style *acs, int *pending_break) {
    pv_status st = pv_append(v, PV_TEXT, ap->heading, (ap->box >= 0) ? ap->brk : 0, ap->text, NULL);
    if (st != PV_OK) return st;
    pv_set_node_id(v, node_id);
    if (ap->color >= 0) pv_set_color(v, ap->color);
    if (acs != NULL && acs->background >= 0) pv_set_bgcolor(v, acs->background);
    pv_set_emphasis(v, ap->bold, ap->italic);
    pv_set_indent(v, ap->indent);
    pv_set_text_style(v, ap->align, ap->font_scale, ap->font_abs, ap->line_scale,
                      ap->text_decoration);
    annotate_flow_run(v, reg, items, &ap->cont, &ap->boxinfo);
    pv_set_text_ext(v, &ap->ext);
    pv_set_block_id(v, ap->box >= 0 ? ap->box : ap->bdeco);
    if (ap->box >= 0 && ap->brk && pending_break != NULL) *pending_break = 1;
    free(ap->text);
    ap->text = NULL;
    ap->el = NULL;
    ap->box = -1;
    return PV_OK;
}

/* Box engine (Hito 23b-8 Step D): document-order registry of box-carrying block
 * nodes plus each box's resolved definition (decoration + parent link). A box's
 * block_id is its index here, so the painter can reconstruct the box tree. */
typedef struct pv_box_reg {
    const lxb_dom_node_t **node;
    pv_box_def            *def;
    size_t                 count, cap;
} pv_box_reg;

/* The registry grows on the HEAP, doubling, up to PV_MAX_BOXES.
 *
 * It used to be two fixed arrays inline in the struct, which put 1.5 MiB of
 * pv_box_def on pv_build's stack frame AND capped a page at 256 boxes -- a bound
 * a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_id returns -1, so an element silently loses its box: no decoration, no
 * margins, and its descendants lay out against the page instead of against it. A
 * limit that a normal page hits is not an anti-DoS bound, it is a rendering bug.
 * PV_MAX_BOXES is the real bound and it is still hard: past it the page renders
 * with the boxes it has rather than growing without limit.
 *
 * Returns 0 on success, -1 when the cap or memory is exhausted (the caller then
 * degrades to "no box for this element", never a crash). */
static int box_reg_grow(pv_box_reg *r) {
    size_t ncap = (r->cap == 0) ? 64u : r->cap * 2u;
    if (ncap > PV_MAX_BOXES) ncap = PV_MAX_BOXES;
    if (ncap <= r->cap) return -1;
    const lxb_dom_node_t **nn =
        (const lxb_dom_node_t **)realloc(r->node, ncap * sizeof *nn);
    if (nn == NULL) return -1;
    r->node = nn;
    pv_box_def *nd = (pv_box_def *)realloc(r->def, ncap * sizeof *nd);
    if (nd == NULL) return -1;
    r->def = nd;
    /* V-002: realloc leaves the new tail uninitialised, and a pv_box_def read
     * before boxdef_from_style fills it would make the render depend on heap
     * residue. Zero it here so a slot is never live before it is defined. */
    memset(r->node + r->cap, 0, (ncap - r->cap) * sizeof *nn);
    memset(r->def  + r->cap, 0, (ncap - r->cap) * sizeof *nd);
    r->cap = ncap;
    return 0;
}

static void box_reg_free(pv_box_reg *r) {
    free(r->node); free(r->def);
    r->node = NULL; r->def = NULL;
    r->count = r->cap = 0;
}

/* Fills *d (decoration + hbox + bg; parent_id defaults to -1) from a resolved style.
 * Padding unset -> 0 (geometry default); the rest keep the css module's sentinels
 * (PV_LEN_UNSET width/radius/outline width, -1 colors, 0 the rest). */
static void boxdef_from_style(pv_box_def *d, const css_style *cs) {
    d->parent_id = -1;
    d->node_id = DOM_NODE_NONE;
    pv_box_info hb = { .mt = PV_LEN_UNSET, .mb = PV_LEN_UNSET, .ua = BX_UA_NONE };
    css_hbox_resolve(cs, &hb);
    d->box_l = hb.l; d->box_r = hb.r; d->box_w = hb.w; d->box_center = hb.center;
    d->box_w_pct = hb.w_pct;
    d->box_mw = hb.mw; d->box_mw_pct = hb.mw_pct;
    d->box_h_pct = cs->pct[CSS_PCT_HEIGHT];
    d->box_l_pct = hb.l_pct; d->box_r_pct = hb.r_pct;
    /* The box's own vertical margins, straight from its cascade. They are NOT
     * folded into box_l/box_r like the horizontal ones: a vertical margin has to
     * meet its neighbour's before either is used up (CSS 2.1 8.3.1 collapsing).
     * ua_tag is stamped by the caller, which is where the element's tag is known. */
    d->box_mt = (cs->margin_top    != CSS_LEN_UNSET) ? cs->margin_top    : PV_LEN_UNSET;
    d->box_mb = (cs->margin_bottom != CSS_LEN_UNSET) ? cs->margin_bottom : PV_LEN_UNSET;
    d->box_mt_pct = cs->pct[CSS_PCT_MARGIN_TOP];
    d->box_mb_pct = cs->pct[CSS_PCT_MARGIN_BOTTOM];
    d->ua_tag = BX_UA_NONE;
    d->font_px = 0;
    d->box_min_w_pct = (cs->pct[CSS_PCT_MIN_WIDTH] > 0) ? cs->pct[CSS_PCT_MIN_WIDTH] : 0;
    int bg = cs->background;
    d->bg_rgb = (bg >= 0) ? bg
              : (bg == CC_COLOR_TRANSPARENT) ? CC_COLOR_TRANSPARENT
              : (bg == CC_COLOR_CURRENT) ? -1
              : -1;
    d->bg_alpha = cs->bg_alpha;
    d->bg_clip = (cs->bg_clip == CSS_BGC_PADDING_BOX || cs->bg_clip == CSS_BGC_CONTENT_BOX) ? cs->bg_clip : 0;
    d->oof_inline = 0;
    d->box_sizing = cs->box_sizing;
    d->pad_t = (cs->pad_top    != CSS_LEN_UNSET) ? cs->pad_top    : 0;
    d->pad_r = (cs->pad_right  != CSS_LEN_UNSET) ? cs->pad_right  : 0;
    d->pad_b = (cs->pad_bottom != CSS_LEN_UNSET) ? cs->pad_bottom : 0;
    d->pad_l = (cs->pad_left   != CSS_LEN_UNSET) ? cs->pad_left   : 0;
    /* All four padding percentages measure the containing block WIDTH (CSS 2.1
     * 8.4, including padding-top/-bottom): that is what makes a percentage
     * padding produce a constant-ratio box. */
    d->pad_t_pct = cs->pct[CSS_PCT_PAD_TOP];
    d->pad_r_pct = cs->pct[CSS_PCT_PAD_RIGHT];
    d->pad_b_pct = cs->pct[CSS_PCT_PAD_BOTTOM];
    d->pad_l_pct = cs->pct[CSS_PCT_PAD_LEFT];
    d->bord_tw = cs->border_top_width;    d->bord_rw = cs->border_right_width;
    d->bord_bw = cs->border_bottom_width; d->bord_lw = cs->border_left_width;
    d->bord_ts = cs->border_top_style;    d->bord_rs = cs->border_right_style;
    d->bord_bs = cs->border_bottom_style; d->bord_ls = cs->border_left_style;
    d->bord_tc = cs->border_top_color;    d->bord_rc = cs->border_right_color;
    d->bord_bc = cs->border_bottom_color; d->bord_lc = cs->border_left_color;
    d->border_radius = cs->border_radius;
    d->border_radius_tr = cs->border_radius_tr;
    d->border_radius_br = cs->border_radius_br;
    d->border_radius_bl = cs->border_radius_bl;
    d->radius_tl_pct = cs->pct[CSS_PCT_RADIUS_TL];
    d->radius_tr_pct = cs->pct[CSS_PCT_RADIUS_TR];
    d->radius_br_pct = cs->pct[CSS_PCT_RADIUS_BR];
    d->radius_bl_pct = cs->pct[CSS_PCT_RADIUS_BL];
    d->transform_tx_pct = cs->pct[CSS_PCT_TRANSLATE_X];
    d->transform_ty_pct = cs->pct[CSS_PCT_TRANSLATE_Y];
    d->bsh_dx = cs->shadow2_dx; d->bsh_dy = cs->shadow2_dy;
    d->bsh_blur = cs->shadow2_blur; d->bsh_spread = cs->shadow2_spread;
    d->bsh_color = cs->box_shadow_color; d->bsh_inset = cs->box_shadow_inset;
    d->bsh_n = (cs->box_shadow_n > 0 && cs->box_shadow_n <= PV_BSHADOW_LAYERS)
             ? cs->box_shadow_n : (cs->box_shadow_color != -1 ? 1 : 0);
    for (int k = 0; k < PV_BSHADOW_LAYERS - 1; ++k)
        for (int f = 0; f < 6; ++f) d->bsh_x[k][f] = cs->box_shadow_x[k][f];
    /* An omitted shadow color is currentColor (CSS Backgrounds 3 7.1): the
     * element's own color, black when it inherits none here. */
    if (d->bsh_color == CC_COLOR_CURRENT) d->bsh_color = (cs->color >= 0) ? cs->color : 0;
    for (int k = 0; k < PV_BSHADOW_LAYERS - 1; ++k)
        if (d->bsh_x[k][4] == CC_COLOR_CURRENT) d->bsh_x[k][4] = (cs->color >= 0) ? cs->color : 0;
    d->outline_w = cs->outline_width; d->outline_style = cs->outline_style;
    d->outline_color = cs->outline_color;
    d->outline_offset = cs->outline_offset;
    d->position = cs->position;
    d->display = cs->display;
    d->line_clamp = cs->line_clamp;
    d->col_count = cs->column_count;
    d->col_width = cs->column_width;
    d->col_gap = cs->gap;                 /* column-gap and the box-alignment gap are one property */
    d->col_fill = cs->column_fill;
    d->col_span = cs->column_span;
    d->col_rule_w = cs->column_rule_width;
    d->col_rule_style = cs->column_rule_style;
    d->col_rule_color = cs->column_rule_color;
    d->inset_top = cs->inset_top; d->inset_right = cs->inset_right;
    d->inset_bottom = cs->inset_bottom; d->inset_left = cs->inset_left;
    d->inset_top_pct = cs->pct[CSS_PCT_INSET_TOP];
    d->inset_right_pct = cs->pct[CSS_PCT_INSET_RIGHT];
    d->inset_bottom_pct = cs->pct[CSS_PCT_INSET_BOTTOM];
    d->inset_left_pct = cs->pct[CSS_PCT_INSET_LEFT];
    d->z_index = cs->z_index;
    d->visibility = cs->visibility;
    /* content-visibility: hidden folds into visibility (skip paint, keep space --
     * the documented visibility:collapse simplification). An explicit visibility
     * on the element wins. */
    if (d->visibility == CSS_VIS_UNSET && cs->content_visibility == CSS_CV_HIDDEN)
        d->visibility = CSS_VIS_HIDDEN;
    d->overflow_x = cs->overflow_x; d->overflow_y = cs->overflow_y;
    d->cursor = cs->cursor;
    d->pointer_events = cs->pointer_events;
    d->aspect_num = cs->aspect_num; d->aspect_den = cs->aspect_den;
    /* Author vertical dimensions (this batch, 2026-07-10): height/min-height/
     * max-height in px, 0 unset; min-width too. A negative css_style value is the
     * CSS_LEN_AUTO sentinel for height/width -- the user-agent's auto-sizing is
     * always 0 here (the engine sizes boxes by their content). An intrinsic
     * keyword on the block axis (CSS Sizing 3 section 5.1) is content height
     * with indefinite available space, i.e. `auto`: letting CSS_LEN_FIT_CONTENT
     * arm box_h_set collapsed the box to zero and buried max-height with it
     * (jkanime's trending_div sidebar). */
    int h_intrinsic = CSS_LEN_IS_INTRINSIC(cs->height);
    d->box_h = (!h_intrinsic && cs->height > 0) ? cs->height : 0;
    d->box_h_set = (!h_intrinsic && cs->height != CSS_LEN_UNSET) ? 1 : 0;
    d->box_min_h = (cs->min_height > 0) ? cs->min_height : 0;
    d->box_max_h = (cs->max_height > 0) ? cs->max_height : 0;
    d->box_min_w = (cs->min_width > 0) ? cs->min_width : 0;
    d->box_min_w_set = ((cs->min_width >= 0 && !CSS_LEN_IS_INTRINSIC(cs->min_width)) ||
                        cs->pct[CSS_PCT_MIN_WIDTH] > 0) ? 1 : 0;
    /* width:max-content|fit-content (CSS Sizing 3 3.1): the box shrink-wraps its
     * content, exactly the inline-block measurement; fit-content is that clamped
     * to the available width, which the shrink path already does. */
    d->box_w_intrinsic = (cs->width == CSS_LEN_MAX_CONTENT || cs->width == CSS_LEN_FIT_CONTENT);
    d->grad_n = (cs->bg_grad_n >= 2) ? cs->bg_grad_n : 0;
    d->grad_angle = cs->bg_grad_angle;
    d->grad_c0 = cs->bg_grad_c[0]; d->grad_c1 = cs->bg_grad_c[1];
    d->grad_c2 = cs->bg_grad_c[2]; d->grad_c3 = cs->bg_grad_c[3];
    d->opacity = cs->opacity;
    d->mix_blend = cs->mix_blend_mode;
    d->isolation = cs->isolation;
    d->transform_tx = cs->transform_tx;
    d->transform_ty = cs->transform_ty;
    d->transform_sx = cs->transform_sx;
    d->transform_sy = cs->transform_sy;
    d->transform_rotate = cs->transform_rotate;
    d->transform_skx = cs->transform_skx;
    d->transform_sky = cs->transform_sky;
    d->transform_ox = cs->transform_ox;
    d->transform_oy = cs->transform_oy;
    /* background-image: url(...) (2026-07-16). Raw, unresolved -- render_doc.c
     * resolves it against the page origin and gates it like an <img>. */
    memcpy(d->bg_image_url, cs->bg_image_url, PV_BG_URL_MAX);
    d->bg_image_url[PV_BG_URL_MAX - 1] = '\0';
    memcpy(d->bg_image_url2, cs->bg_image_url2, PV_BG_URL_MAX);
    d->bg_image_url2[PV_BG_URL_MAX - 1] = '\0';
    for (int k = 0; k < 4; ++k) d->bg_grad_pos[k] = cs->bg_grad_pos[k];
    d->bg_grad_radial = cs->bg_grad_radial;
    d->bg_rad_size = cs->bg_rad_size; d->bg_rad_cx = cs->bg_rad_cx; d->bg_rad_cy = cs->bg_rad_cy;
    d->bg_rad_rx = cs->bg_rad_rx; d->bg_rad_ry = cs->bg_rad_ry;
    d->mask_n = cs->mask_n; d->mask_comp = cs->mask_comp; d->mask_clip = cs->mask_clip;
    for (int mk = 0; mk < 6; ++mk) d->mask_w[mk] = cs->mask_w[mk];
    memcpy(d->mask_url, cs->mask_url, PV_BG_URL_MAX);
    d->mask_url[PV_BG_URL_MAX - 1] = '\0';
    for (int mk = 0; mk < PV_MASK_GEO_N; ++mk) d->mask_geo[mk] = cs->mask_geo[mk];
    d->bg_size = cs->bg_size;
    d->bg_repeat = cs->bg_repeat;
    /* background-clip:text (2026-07-19): the background lives INSIDE the
     * glyphs (the runs carry it as their fill source); the box paints none
     * of it (no band, no gradient rect, no image). */
    if (cs->bg_clip == CSS_BGC_TEXT) {
        d->bg_rgb = -1;
        d->grad_n = 0;
        d->bg_image_url[0] = '\0';
        d->bg_image_url2[0] = '\0';
    }
    d->anim_duration_ms = cs->anim_duration_ms;
    d->filter_blur = cs->filter_blur;
    d->filter_grayscale = cs->filter_grayscale;
    d->filter_brightness = cs->filter_brightness;
    d->filter_contrast = cs->filter_contrast;
    d->filter_sepia = cs->filter_sepia;
    d->filter_invert = cs->filter_invert;
    d->filter_saturate = cs->filter_saturate;
    d->filter_hue_rotate = cs->filter_hue_rotate;
    d->filter_drop_dx = cs->filter_drop_dx;
    d->filter_drop_dy = cs->filter_drop_dy;
    d->filter_drop_blur = cs->filter_drop_blur;
    d->filter_drop_color = cs->filter_drop_color;
    d->backdrop_blur = cs->backdrop_blur;
    d->bg_pos_x = cs->bg_pos_x;
    d->bg_pos_x_pct = cs->pct[CSS_PCT_BG_POS_X];
    d->bg_pos_y_pct = cs->pct[CSS_PCT_BG_POS_Y];
    d->bg_size_w = cs->bg_size_w;
    d->bg_size_h = cs->bg_size_h;
    d->bg_size_w_pct = cs->pct[CSS_PCT_BG_SIZE_W];
    d->bg_size_h_pct = cs->pct[CSS_PCT_BG_SIZE_H];
    d->clip_top = cs->clip_top;
    d->clip_right = cs->clip_right;
    d->clip_bottom = cs->clip_bottom;
    d->clip_left = cs->clip_left;
    d->clip_top_pm = cs->clip_top_pm;
    d->clip_right_pm = cs->clip_right_pm;
    d->clip_bottom_pm = cs->clip_bottom_pm;
    d->clip_left_pm = cs->clip_left_pm;
    d->bg_pos_y = cs->bg_pos_y;
    d->anim_iterations = cs->anim_iterations;
    d->anim_timing = cs->anim_timing;
    /* Phase R4: animation direction, fill-mode, delay, and @keyframes name. */
    d->anim_direction = cs->anim_direction;
    d->anim_fill_mode = cs->anim_fill_mode;
    d->anim_delay_ms = cs->anim_delay_ms;
    if (cs->anim_name[0] != '\0') {
        size_t nlen = strlen(cs->anim_name);
        if (nlen >= sizeof d->anim_name) nlen = sizeof d->anim_name - 1;
        memcpy(d->anim_name, cs->anim_name, nlen);
        d->anim_name[nlen] = '\0';
    } else {
        d->anim_name[0] = '\0';
    }
    /* Phase R1c: resolved @keyframes data. */
    d->anim_nkf = cs->anim_nkf;
    for (int k = 0; k < cs->anim_nkf && k < 8; ++k) {
        d->anim_kf_pct[k] = cs->anim_kf_pct[k];
        d->anim_kf_val[k] = cs->anim_kf_val[k];
        d->anim_kf_tx[k]  = cs->anim_kf_tx[k];
        d->anim_kf_ty[k]  = cs->anim_kf_ty[k];
        d->anim_kf_sx[k]  = cs->anim_kf_sx[k];
        d->anim_kf_sy[k]  = cs->anim_kf_sy[k];
        d->anim_kf_rot[k] = cs->anim_kf_rot[k];
        d->anim_kf_bg[k]  = cs->anim_kf_bg[k];
        d->anim_kf_fg[k]  = cs->anim_kf_fg[k];
    }
    /* R8: ::before/::after generated content. Copy up to the field size. */
    if (cs->content_str[0] != '\0') {
        size_t clen = strlen(cs->content_str);
        if (clen >= sizeof d->content_str) clen = sizeof d->content_str - 1;
        memcpy(d->content_str, cs->content_str, clen);
        d->content_str[clen] = '\0';
    } else {
        d->content_str[0] = '\0';
    }
    if (cs->content_before_str[0] != '\0') {
        size_t clen = strlen(cs->content_before_str);
        if (clen >= sizeof d->content_before_str) clen = sizeof d->content_before_str - 1;
        memcpy(d->content_before_str, cs->content_before_str, clen);
        d->content_before_str[clen] = '\0';
    } else {
        d->content_before_str[0] = '\0';
    }
    if (cs->content_after_str[0] != '\0') {
        size_t clen = strlen(cs->content_after_str);
        if (clen >= sizeof d->content_after_str) clen = sizeof d->content_after_str - 1;
        memcpy(d->content_after_str, cs->content_after_str, clen);
        d->content_after_str[clen] = '\0';
    } else {
        d->content_after_str[0] = '\0';
    }
}

/* Id of node in the box registry, recording its decoration on first sight. -1 when
 * full. The parent link is stamped separately as the ancestor walk continues. */
/* Registers (or finds) the box for `node`. font_px is the element's COMPUTED
 * font-size, needed because the user-agent margins this box may fall back on are
 * expressed in em; <= 0 means the caller could not resolve it and the painter uses
 * the theme's body size instead. */
static int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                      double font_px) {
    for (size_t i = 0; i < r->count; ++i)
        if (r->node[i] == node) return (int)i;
    if (r->count == r->cap && box_reg_grow(r) != 0) return -1;
    size_t id = r->count++;
    r->node[id] = node;
    boxdef_from_style(&r->def[id], cs);
    /* The user-agent identity of the element behind the box, so the painter can ask
     * bx_block_ua_box for the margin the UA sheet gives it when the author declares
     * none -- the same question, answered from the same table, that a text run
     * already carries as pv_run.ua_tag. A non-element node keeps BX_UA_NONE (zero
     * UA margin), which is also the answer for div/section/td and every unknown tag. */
    if (node != NULL && node->type == LXB_DOM_NODE_TYPE_ELEMENT) {
        lxb_dom_element_t *bel = lxb_dom_interface_element((lxb_dom_node_t *)node);
        r->def[id].ua_tag = (int)ua_tag_of(lxb_dom_element_tag_id(bel));
    }
    if (font_px > 0.0 && font_px < (double)CSS_LEN_MAX)
        r->def[id].font_px = (int)(font_px + 0.5);
    return (int)id;
}

/* Registers (or finds) the GENERATED box of el's ::before / ::after (which =
 * CSS_PSEUDO_BEFORE / CSS_PSEUDO_AFTER) under the box `parent` (spec/page_view.md
 * "Cajas generadas"). The registry is keyed by node pointer; a generated box has no
 * node, so its key is el's address with `which` in the low bits -- an element is at
 * least 4-byte aligned, so the key can never equal a real node, and it is only ever
 * COMPARED, never dereferenced (the published node_id lookup simply misses: a
 * pseudo-element is not a DOM node). -1 when full or misaligned. */
static int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          const css_style *ps, int parent, double font_px) {
    uintptr_t k = (uintptr_t)el;
    if (el == NULL || (k & 3u) != 0) return -1;
    const lxb_dom_node_t *key = (const lxb_dom_node_t *)(k | (uintptr_t)which);
    for (size_t i = 0; i < r->count; ++i)
        if (r->node[i] == key) return (int)i;
    if (r->count == r->cap && box_reg_grow(r) != 0) return -1;
    size_t id = r->count++;
    r->node[id] = key;
    boxdef_from_style(&r->def[id], ps);
    r->def[id].parent_id = parent;
    r->def[id].ua_tag = (int)BX_UA_NONE;
    if (font_px > 0.0 && font_px < (double)CSS_LEN_MAX)
        r->def[id].font_px = (int)(font_px + 0.5);
    return (int)id;
}

/* True iff a generated box paints or sizes something of its own: the same gate as
 * any element's box, plus a declared width or a plain background colour (a
 * `content:""` bar or swatch is nothing but that). display:none never does. */
static int pseudo_generates_box(const css_style *ps) {
    if (ps->display == CSS_DISP_NONE) return 0;
    /* Only a box that is not plain inline-level: an inline generated box (the
     * `[`/`]` round every Wikipedia reference) is part of its line, and a box here
     * would break the line at each one. Its text still flows as before. */
    int level = (ps->display != CSS_DISP_UNSET && ps->display != CSS_DISP_INLINE)
             || ps->position == CSS_POS_ABSOLUTE || ps->position == CSS_POS_FIXED
             || ps->float_side == CSS_FLOAT_LEFT || ps->float_side == CSS_FLOAT_RIGHT;
    if (!level) return 0;
    return css_has_boxdeco(ps) || ps->width > 0 || ps->pct[CSS_PCT_WIDTH] > 0
        || ps->background >= 0 || ps->bg_image_url[0] != '\0';
}

static int pseudo_is_oof(const css_style *ps) {
    return ps->position == CSS_POS_ABSOLUTE || ps->position == CSS_POS_FIXED;
}

static int css_inline_boxdeco(const css_style *cs);

/* A plain inline ::before WITH TEXT whose margin/padding/border moves that text (the
 * `margin-right:1ex` after a MediaWiki section number): an inline box of its own, the
 * one a `display:inline` element with the same style gets. Without text there is
 * nothing in the line to carry it, so the textless paths keep pseudo_generates_box. */
static int pseudo_inline_box(const css_style *ps) {
    return (ps->display == CSS_DISP_UNSET || ps->display == CSS_DISP_INLINE)
        && !pseudo_is_oof(ps) && ps->float_side != CSS_FLOAT_LEFT
        && ps->float_side != CSS_FLOAT_RIGHT && css_inline_boxdeco(ps);
}

/* The text style of a generated run: the pseudo's own declared colour, weight and
 * slant over what it inherits from its element (CSS 2.1 12.1: the pseudo-element
 * inherits from its element like a child would). The run used to take the ELEMENT's
 * declared values, so a ::before was neither its own colour nor the heading's weight. */
static void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold,
                              int ctx_italic, int *color, int *bold, int *italic) {
    *color = ps->color >= 0 ? ps->color : ctx_color;
    *bold = ps->bold >= 0 ? (ps->bold > 0) : (ctx_bold > 0);
    *italic = ps->italic >= 0 ? (ps->italic > 0) : (ctx_italic > 0);
}

static int pseudo_is_block(const css_style *ps) {
    return ps->display == CSS_DISP_BLOCK || ps->display == CSS_DISP_FLEX
        || ps->display == CSS_DISP_GRID || ps->display == CSS_DISP_LIST_ITEM;
}

/* The tagged registry key of el's generated box (see pseudo_box_reg). */
static const void *pseudo_key(const lxb_dom_node_t *el, int which) {
    return (const void *)((uintptr_t)el | (uintptr_t)which);
}


/* Per-document memo of cch_element_style() results, keyed by element pointer.
 * resolve_context()/in_hidden_subtree() call cch_element_style once per ANCESTOR
 * on every walk from a node up to `base`; a common ancestor (e.g. <body>, a
 * wrapper <div>) is revisited once per descendant text/element node, and each
 * revisit re-runs the full O(nsels) cascade from scratch. On a page with a real
 * stylesheet (hundreds to thousands of selectors -- see css.c's CSS_MAX_* caps)
 * that redundant work dominates page_view's runtime. The cache trades it for one
 * cascade per unique element plus a linear scan (bounded by the document's own
 * element count, normally far smaller than the selector count). Grows like
 * pv_node_map: a dynamic array, doubling, degrading to "no cache" (not a crash)
 * on OOM. */
/* One element's custom-property node: its own winning `--name` table and the
 * chain it inherited. Allocated only for elements that declare something; every
 * other element shares its parent's chain pointer. */
typedef struct pv_var_node {
    cvr_chain chain;
    cvr_table own;
} pv_var_node;

/* The two heights a descendant resolves a percentage `height` against: its
 * parent's definite CONTENT height (CSS 2.1 10.5), and the PADDING-box height of
 * the nearest positioned ancestor, which is the containing block of an
 * absolutely positioned box (10.1). -1 = indefinite. */
typedef struct {
    double content;
    double padbox;
    /* The parent has an aspect-ratio and no declared height: its height is only
     * known once its width is, so a child's `height:%` cannot resolve in the
     * style pass and travels to the layout symbolically (CSS Sizing 4 5.1). */
    int aspect_auto;
    /* The query containers this element's CHILDREN see, nearest first (css_mq.h):
     * handed down with the heights because it is resolved in the same root-down pass. */
    const cmq_container *cq;
} pv_def_h;

#define PV_STYLE_RETIRE_MAX 40

typedef struct pv_style_cache {
    const lxb_dom_node_t **node;
    css_style             *style;
    /* The element's COMPUTED font-size in px, cached beside its style because
     * every descendant needs it as its inherited value. Without memoising it,
     * resolving one element would mean re-resolving its whole ancestor chain --
     * a full cascade per level, per element. */
    double                *font_size;
    /* The element's computed custom-property chain (what its children inherit),
     * memoised for the same reason. NULL = none. */
    const cvr_chain      **vars;
    /* The element's definite CONTENT height in px (-1 = indefinite): the basis
     * its children resolve a percentage height against (CSS 2.1 10.5). */
    pv_def_h              *def_h;
    size_t                 count, cap;
    /* Open-addressed index over node[]: slot holds entry index + 1, 0 = empty.
     * A linear scan here made style resolution quadratic in the element count. */
    size_t                *hidx;
    size_t                 hcap;
    pv_var_node          **vn;
    size_t                 nvn, vncap;
    /* style[] blocks replaced by growth. They are RETIRED, not freed, until the cache dies, so a
     * const css_style * handed out by cached_element_style_ref stays valid while the cache grows
     * (entries are written once and never change). Doubling bounds this at ~log2(count). */
    css_style             *retired[PV_STYLE_RETIRE_MAX];
    size_t                 nretired;
    /* flex_column_flows_as_block verdict per container: the test walks every child, and every
     * child of a column asks it again (quadratic in a wide column). */
    pv_ptrmap              flowcol;
    cch_path   *path;     /* root->element selector path reused between resolutions */
    /* Query containers (spec/css_mq.md). cq_on: the sheet has @container rules, so
     * the scope chain is built; cq_src/cq_nodes: where real widths come from (NULL =
     * none known). cqn owns the chain nodes. */
    int                    cq_on;
    pv_cq_src             *cq_src;
    const struct pv_node_map *cq_nodes;
    cmq_container        **cqn;
    size_t                 ncqn, cqncap;
} pv_style_cache;

/* Chain nodes one build may allocate (anti-DoS): past it an element stops being a
 * query container and its descendants see the enclosing one. */
#define PV_CQ_NODES_MAX ((size_t)4096)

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

/* Ceiling on the up-front reservation: a hostile document cannot make the cache claim more
 * address space than this many styles (~7 KB each) before it has resolved one. */
#define PV_STYLE_RESERVE_MAX ((size_t)65536)

static int pv_style_cache_init(pv_style_cache *c) {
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

static void pv_style_cache_free(pv_style_cache *c) {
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
    for (size_t k = 0; k < c->ncqn; ++k) free(c->cqn[k]);
    free(c->cqn);
    memset(c, 0, sizeof *c);
}

/* Sizes an EMPTY cache for n elements up front. Growing it one doubling at a time copied the
 * whole 7 KB-per-element style array each time and kept every old block alive (the pointers
 * handed out stay valid); the document's element count is known before the first resolution.
 * The arrays are calloc'd, so untouched capacity costs address space, not memory. On any
 * failure the cache is left as it was and simply grows on demand. */
static void pv_style_cache_reserve(pv_style_cache *c, size_t n) {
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

/* The COMPUTED font-size memoized for `node`, or 0 when it is not in the cache
 * (no cache, or the element's style was never resolved). Every caller that needs
 * it has already gone through cached_element_style for the same node, so this is
 * a lookup, never a second cascade. */
static double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node) {
    long h = pv_cache_find(cache, node);
    return (h >= 0) ? cache->font_size[h] : 0.0;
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
static lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el) {
    lxb_dom_node_t *p = ((lxb_dom_node_t *)el)->parent;
    if (p == NULL || p->type != LXB_DOM_NODE_TYPE_ELEMENT) return NULL;
    return lxb_dom_interface_element(p);
}

/* Attribute getter for pres_hints over a Lexbor element. */
static const char *pv_hint_attr(void *ctx, const char *name, size_t *len) {
    return (const char *)lxb_dom_element_get_attribute((lxb_dom_element_t *)ctx,
                                                       (const lxb_char_t *)name, strlen(name), len);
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

/* border-spacing as the table grid's gap (spec/pres_hints.md): never negative, and
 * none at all in the collapsing border model (CSS 2.1 17.6.2). */
static int pv_table_spacing(const css_style *cs) {
    if (cs == NULL || cs->border_collapse == CSS_BCOL_COLLAPSE) return 0;
    return (cs->border_spacing != CSS_LEN_UNSET && cs->border_spacing > 0)
           ? cs->border_spacing : 0;
}

/* HTML presentational attributes, as zero-specificity style (spec/pres_hints.md). */
static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs) {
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
    ph_apply(tag, pv_hint_attr, el, flags, cs);
    lxb_tag_id_t tid = lxb_dom_element_tag_id(el);
    if (tid == LXB_TAG_TD || tid == LXB_TAG_TH) {
        lxb_dom_element_t *tbl = pv_cell_table(el);
        ph_cell_padding((tbl != NULL) ? ph_table_cellpadding(pv_hint_attr, tbl) : -1, cs);
    }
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
static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in) {
    double cb_h = in.content;
    if (cs->position == CSS_POS_FIXED) cb_h = (double)CSS_MEDIA_DEFAULT_HEIGHT;
    else if (cs->position == CSS_POS_ABSOLUTE) cb_h = in.padbox;
    int keep = (cs->position == CSS_POS_ABSOLUTE && cb_h < 0.0);
    if (in.aspect_auto && cb_h < 0.0 && cs->position != CSS_POS_ABSOLUTE &&
        cs->position != CSS_POS_FIXED && cs->pct[CSS_PCT_HEIGHT] != 0 &&
        !CSS_LEN_IS_INTRINSIC(cs->height))
        keep = 1;
    if (!keep && cs->pct[CSS_PCT_HEIGHT] != 0 && !CSS_LEN_IS_INTRINSIC(cs->height)) {
        int px = (cs->height == CSS_LEN_UNSET || cs->height == CSS_LEN_AUTO) ? 0 : cs->height;
        double v = bx_pct_block_size(px, cs->pct[CSS_PCT_HEIGHT], cb_h);
        /* Against an indefinite block it computes to auto: undeclared here
         * (the cascade is done), so no height box is armed at zero. */
        cs->height = (v < 0.0) ? CSS_LEN_UNSET : css_round_clamp(v, 0, CSS_LEN_MAX);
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
    /* A positioned element is the containing block of the absolutes below it;
     * a static one passes its ancestor's through. */
    out.padbox = in.padbox;
    out.cq = in.cq;
    out.aspect_auto = (cs->aspect_num > 0 && cs->aspect_den > 0 && out.content < 0.0 &&
                       cs->pct[CSS_PCT_HEIGHT] == 0 &&
                       (cs->height == CSS_LEN_UNSET || cs->height == CSS_LEN_AUTO));
    if (cs->position != CSS_POS_UNSET && cs->position != CSS_POS_STATIC) {
        double pe = 0.0;
        if (cs->pad_top > 0) pe += cs->pad_top;
        if (cs->pad_bottom > 0) pe += cs->pad_bottom;
        out.padbox = (out.content < 0.0) ? -1.0 : out.content + pe;
    }
    return out;
}

/* The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and
 * the ancestor/subtree walks below call this ~100 times per element (2.6 M calls on Wikipedia, each
 * one a 7 KB memcpy). The pointer is valid until the cache is freed (retired blocks, see
 * pv_style_cache); the caller must not write through it. */
static const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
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
    pv_def_h cb_h = { -1.0, -1.0, 0, NULL }; /* what the parent hands its children */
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
        cb_h.content = (double)CSS_MEDIA_DEFAULT_HEIGHT;
        cb_h.padbox = (double)CSS_MEDIA_DEFAULT_HEIGHT;
    }

    /* n is at least 1 (el itself was not cached, so it was pushed) unless the
     * bound was already exhausted; resolve directly in that degenerate case. */
    if (n == 0) {
        *scratch = cch_element_style_vars(el, sheet, inherited, vars, NULL);
        if (scratch->display == CSS_DISP_INHERIT) scratch->display = CSS_DISP_UNSET;
        return scratch;
    }
    /* The computed display of the nearest resolved ancestor, for `display:inherit`. */
    int parent_disp = CSS_DISP_UNSET, parent_disp_inline = 0;
    if (cur != NULL) {
        long h = pv_cache_find(cache, (const lxb_dom_node_t *)cur);
        if (h >= 0) {
            parent_disp = cache->style[h].display;
            parent_disp_inline = cache->style[h].display_inline;
        }
    }

    /* Resolve top-down so each level sees its parent's computed size and custom
     * properties (spec/css_vars.md, "Alcance por elemento"). */
    css_style cs = { 0 };
    for (size_t k = n; k-- > 0; ) {
        cvr_table own = { 0 };
        cs = cch_element_style_path(cache != NULL ? cache->path : NULL, stack[k], sheet, inherited, vars, cb_h.cq, &own);
        pv_apply_pres_hints(stack[k], &cs);
        if (cs.display == CSS_DISP_INHERIT) {
            cs.display = (css_display)parent_disp;
            cs.display_inline = parent_disp_inline;
        }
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
static int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet,
                              pv_style_cache *cache) {
    for (int hop = 0; el != NULL && hop < 4096; ++hop, el = el->parent) {
        if (el->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *cs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)el), sheet, cache);
        if (cs != NULL && cs->color >= 0) return cs->color;
    }
    return -1;
}

static css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                                      pv_style_cache *cache) {
    return *cached_element_style_ref(el, sheet, cache);
}

/* The SVG paint the CSS resolved for an inline <svg>, from the element or its
 * nearest declaring ancestor (fill and stroke inherit, SVG 2 13.2), written as
 * root attributes. Empty when nothing is declared, so a plain icon's markup is
 * byte-identical. */
static void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet,
                                pv_style_cache *cache, char *out, size_t cap) {
    int fill_none = 0, stroke = -1, stroke_w = -1;
    int got_fill = 0, got_stroke = 0, got_w = 0;
    lxb_dom_element_t *p = el;
    for (int k = 0; p != NULL && k < PV_FONT_CHAIN_MAX; ++k, p = pv_parent_element(p)) {
        const css_style *cs = cached_element_style_ref(p, sheet, cache);
        if (!got_fill && cs->svg_fill != -1) { fill_none = (cs->svg_fill == CSS_SVG_PAINT_NONE); got_fill = 1; }
        if (!got_stroke && cs->svg_stroke != -1) { stroke = cs->svg_stroke; got_stroke = 1; }
        if (!got_w && cs->svg_stroke_w >= 0) { stroke_w = cs->svg_stroke_w; got_w = 1; }
        if (got_fill && got_stroke && got_w) break;
    }
    out[0] = '\0';
    size_t n = 0;
    int r;
    if (fill_none) {
        r = snprintf(out + n, cap - n, " fill=\"none\"");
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

/* box_reg_id plus the line alignment an inline-level box needs (see
 * pv_box_def.line_align). */
static int col_free_share(const lxb_dom_node_t *el, const css_style *cs,
                          const css_sheet *sheet, pv_style_cache *cache, int *grow);

/* The computed `color` of an element: its own declaration, else its nearest
 * ancestor's (`color` inherits). -1 when no ancestor declares one, which leaves
 * the theme's text colour to the painter. Bounded by PV_FONT_CHAIN_MAX. */
static int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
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
static int is_inline_container_style(const css_style *cs) {
    /* A float is blockified (CSS 2.1 9.7): it leaves the line it would sit in. */
    if (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) return 0;
    return cs->display_inline
        && (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID);
}

/* A width the author declared: a length, a percentage or an intrinsic keyword. */
static int css_width_declared(const css_style *cs) {
    return (cs->width != CSS_LEN_UNSET && cs->width != CSS_LEN_AUTO)
        || cs->pct[CSS_PCT_WIDTH] > 0;
}

/* The parent element's own display is flex or grid (an AUTHOR container, as opposed
 * to the anonymous row synthesised around inline-level siblings). */
static int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
                                      pv_style_cache *cache) {
    const lxb_dom_node_t *par = node->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(
        lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
    return pcs->display == CSS_DISP_FLEX || pcs->display == CSS_DISP_GRID;
}

static int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                         double font_px, const css_sheet *sheet, pv_style_cache *cache) {
    size_t before = r->count;
    int id = box_reg_id(r, node, cs, font_px);
    /* `background-color: currentColor` is the element's own computed colour --
     * inherited when it declares none (every hamburger bar and divider drawn as
     * a coloured empty box). A box cannot know it from its style alone. */
    if (id >= 0 && r->count > before && cs->background == CC_COLOR_CURRENT)
        r->def[id].bg_rgb = inherited_text_color(node, sheet, cache);
    if (id >= 0 && r->count > before && cs->display == CSS_DISP_INLINE_BLOCK)
        r->def[id].line_align = inherited_line_align(node, sheet, cache);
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
    /* The <body> background is the canvas background unless <html> declares one (Backgrounds
     * 3 2.11.2): mark the box so the painter lays it behind everything. */
    if (id >= 0 && r->count > before && node != NULL &&
        node->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(node) == LXB_TAG_BODY &&
        cs->background >= 0) {
        int html_has_bg = 0;
        const lxb_dom_node_t *par = node->parent;
        if (par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            const css_style *hs = cached_element_style_ref(
                lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
            html_has_bg = (hs->background >= 0 || hs->bg_grad_n >= 2);
        }
        r->def[id].canvas_bg = html_has_bg ? 0 : 1;
    }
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
static css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                                     pv_style_cache *cache, int which) {
    (void)cached_element_style_ref(el, sheet, cache);
    long h = pv_cache_find(cache, (const lxb_dom_node_t *)el);
    double fs = (h >= 0) ? cache->font_size[h] : CL_INITIAL_FONT_SIZE;
    const cvr_chain *vars = (h >= 0) ? cache->vars[h] : NULL;
    return cch_pseudo_style(el, sheet, which, fs, vars);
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
static int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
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

/* Overrides the intrinsic dimensions of a replaced element (iw, ih) with the
 * element's OWN resolved CSS width/height when each is a positive px. auto,
 * percent and unset are left untouched: percent has no containing block in this
 * flat model, and auto keeps the intrinsic/attribute size (so the common
 * `img{max-width:100%;height:auto}` rule does not disturb it). This is layout,
 * not author colour, so it applies unconditionally (CLAUDE.md: layout != style).
 * An author rule therefore wins over the width/height presentation attribute,
 * matching the browser cascade. Regression it fixes: inline icons drawn at their
 * viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
static void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet,
                                    pv_style_cache *cache, int *iw, int *ih) {
    const css_style *own = cached_element_style_ref(el, sheet, cache);
    int aw = *iw, ah = *ih;                       /* the attributes (or -1) */
    if (own->width  > 0 && own->width  <= CSS_LEN_MAX) *iw = own->width;
    if (own->height > 0 && own->height <= CSS_LEN_MAX) *ih = own->height;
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

/* 1 when the element's height is a CSS px length (apply_css_replaced_size took it). */
static int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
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
static int nearest_ancestor_content_width(const lxb_dom_node_t *n,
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

/* Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify.
 * Unset / start / unknown all fall to FX_JUSTIFY_START (the default). */
static int css_to_fx_justify(css_justify j) {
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

/* Inline emphasis carried by a tag: bold from <b>/<strong>/<th>, italic from
 * <i>/<em>. <th> is a header cell, conventionally bold. */
/* Tags the user-agent sheet renders bold. Headings belong here: making the UA bold
 * part of the RESOLVED weight is what lets an author turn it off -- the painter used
 * to force bold for every heading and only OR the author's value in, so
 * `h1{font-weight:normal}` was unrepresentable. */
static int is_bold_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_B || t == LXB_TAG_STRONG || t == LXB_TAG_TH
        || t == LXB_TAG_H1 || t == LXB_TAG_H2 || t == LXB_TAG_H3
        || t == LXB_TAG_H4 || t == LXB_TAG_H5 || t == LXB_TAG_H6;
}
static int is_italic_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_I || t == LXB_TAG_EM || t == LXB_TAG_VAR || t == LXB_TAG_CITE ||
           t == LXB_TAG_DFN;
}
/* Tags the UA sheet sets in monospace (HTML 15.3.4; <pre> is handled with its
 * white-space default). */
static int is_mono_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_CODE || t == LXB_TAG_KBD || t == LXB_TAG_SAMP || t == LXB_TAG_TT;
}

/* A bare generic monospace (the UA family of code/kbd/samp/tt/pre, or an author list that
 * is exactly `monospace`) whose size still derives from `medium` is scaled to the generic's
 * own default; the relative product (em, %, the UA heading scale) rides on top of it. */
static void mono_generic_size(const pv_text_ext *ext, int *font_scale) {
    if (!ext->size_from_medium || ext->font_family != CSS_FF_MONO) return;
    if (ext->font_list[0] != '\0' && strcmp(ext->font_list, "monospace") != 0) return;
    double pct = (*font_scale != 0) ? (double)*font_scale : 100.0;
    *font_scale = round_pct(pct * FC_MONO_DEFAULT_PX / CL_INITIAL_FONT_SIZE);
}

/* Resolves the inline context of a text node: nearest <a href>, nearest heading
 * level, nearest block-level ancestor (defaults to base), the inherited author
 * color (nearest ancestor that sets one, packed 0xRRGGBB, or -1), the author
 * background (nearest ancestor that sets one), the inline emphasis (bold/italic),
 * the author text-align (*align, a css_align) and font-size (*font_scale, percent),
 * and the list context: the nearest <li> ancestor (*li, or NULL), the list nesting
 * depth (*list_depth = count of <ul>/<ol> ancestors), and whether the innermost
 * list is ordered (*ordered).
 *
 * Author presentation now comes from the css module: for each ancestor element its
 * computed css_style (document <style> sheet + that element's inline style=, inline
 * winning) is merged into the inheriting fields, nearest ancestor first. Inline
 * emphasis from tags (<b>/<em>/...) still applies; an explicit CSS font-weight /
 * font-style on the nearest ancestor that sets it takes precedence over the tag
 * default. The <font color> attribute is a legacy fallback when no CSS color won. */
/* True iff element `p` lays its children out as a ROW of inline-level boxes: it has
 * at least one element child, EVERY element child is display:inline-block, and it
 * carries no text of its own beyond whitespace. Such a parent -- a nav bar, a badge
 * strip, a button group, a tag list -- flows its children side by side shrink-wrapped
 * to their content, which is exactly the flex-row model the presentation layer
 * already implements, so page_view stamps it as an ANONYMOUS flex container.
 * Without this every inline-block child opened a full-width block box and they
 * stacked vertically, one per line.
 *
 * Deliberately narrow: MIXED content (text sitting next to an inline-block) is left
 * alone, because that needs real inline layout inside a line box, not a flex row --
 * turning it into a row would reflow the surrounding sentence. Bounded so a hostile
 * page cannot build an unbounded row; past the cap the presentation layer would
 * degrade the container to plain flow anyway. */
#define PV_MAX_INLINE_ROW_ITEMS 128   /* mirrors the layout engine's per-container item cap */

/* Inline-level box (CSS 2.1 9.2.2): display inline or inline-block, or a tag the UA
 * sheet makes inline, and not taken out of flow (which blockifies it). */
static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs) {
    return !is_out_of_flow(cs) && cs->display != CSS_DISP_NONE
        && cs->display != CSS_DISP_FLEX && cs->display != CSS_DISP_GRID
        && (cs->display == CSS_DISP_INLINE_BLOCK || !is_block_like(t, cs->display));
}

/* True when `p` shares a line with inline content: a sibling that is non-blank text
 * or an inline-level element. */
static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,
                         pv_style_cache *cache) {
    if (p->parent == NULL) return 0;
    for (const lxb_dom_node_t *c = p->parent->first_child; c != NULL; c = c->next) {
        if (c == p) continue;
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 1;
        } else if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            const css_style *ccs = cached_element_style_ref(
                lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
            if (is_inline_level_style(node_tag(c), ccs)) return 1;
        }
    }
    return 0;
}

/* A FLOATED flex/grid container (in flow otherwise). Alone in its parent it is laid
 * out as the single item of the parent's anonymous row, packed to its float side:
 * shrink-to-fit (CSS 2.1 10.3.5) at the edge of the containing block, and -- unlike a
 * float band -- contained by a parent that establishes a formatting context (a flex
 * item holding one floated icon button). */
static int is_float_container_style(const css_style *cs) {
    return (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID)
        && (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT)
        && cs->position != CSS_POS_ABSOLUTE && cs->position != CSS_POS_FIXED;
}

/* The float side of `p`'s LONE in-flow child when that child is a floated flex/grid
 * container and `p` has no text of its own; 0 otherwise. */
static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,
                               pv_style_cache *cache) {
    int side = 0, nel = 0;
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 0;
        } else if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            const css_style *ccs = cached_element_style_ref(
                lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
            if (ccs->display == CSS_DISP_NONE || ccs->position == CSS_POS_ABSOLUTE
                || ccs->position == CSS_POS_FIXED)
                continue;
            if (++nel > 1 || !is_float_container_style(ccs)) return 0;
            side = ccs->float_side;
        }
    }
    return side;
}

static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
                                     pv_style_cache *cache) {
    int nel = 0;
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 0;
        } else if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *ce = lxb_dom_interface_element((lxb_dom_node_t *)c);
            const css_style *ccs = cached_element_style_ref(ce, sheet, cache);
            /* Not part of the line at all (CSS 2.1 9.7 / display:none): an
             * absolute overlay beside the inline-blocks does not stop them
             * forming their row. */
            if (ccs->display == CSS_DISP_NONE || ccs->position == CSS_POS_ABSOLUTE
                || ccs->position == CSS_POS_FIXED)
                continue;
            if (is_float_container_style(ccs))
                return row_lone_float_side(p, sheet, cache) != 0;
            if (ccs->display != CSS_DISP_INLINE_BLOCK && !is_inline_container_style(ccs))
                return 0;
            if (++nel > PV_MAX_INLINE_ROW_ITEMS) return 0;
        }
    }
    return nel > 0;
}

/* True iff EVERY pair of adjacent in-flow element children of an anonymous inline-block
 * row is separated by white-space text: that space collapses to one word space of the line
 * (CSS Text 3 4.1.1) and is what PV_GAP_WORD_SPACE stands for. A single pair written
 * without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
static int row_atoms_space_separated(const lxb_dom_node_t *p, const css_sheet *sheet,
                                     pv_style_cache *cache) {
    int nel = 0, blank_since = 0;
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (text_node_is_blank(c)) blank_since = 1;
            continue;
        }
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *ccs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
        if (ccs->display == CSS_DISP_NONE || ccs->position == CSS_POS_ABSOLUTE
            || ccs->position == CSS_POS_FIXED)
            continue;
        if (nel > 0 && !blank_since) return 0;
        ++nel;
        blank_since = 0;
    }
    return nel > 1;
}

/* True iff a column can have FREE space on its main axis: a px height or a px
 * min-height floor. Without one, auto margins distribute nothing, and block flow is
 * the same layout. Percentage heights are not resolved by this engine yet. */
static int col_has_free_space(const css_style *cs) {
    if (cs->min_height > 0) return 1;
    return cs->height > 0 && cs->height != CSS_LEN_AUTO && !CSS_LEN_IS_INTRINSIC(cs->height);
}

/* A flex COLUMN with the initial geometry (no reverse, no wrap, justify-content
 * start, align-items stretch) stacks full-width items one below the other: exactly
 * block flow. Such a container is not registered, so its items reach the full block
 * engine -- floats, boxes, margins, replaced rows -- instead of the column branch of
 * layout_container, which flowed bare text and lost every float on lobste.rs'
 * `body{display:flex;flex-direction:column}`. spec/page_view.md "Flex en COLUMNA". */
static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
                                               const css_sheet *sheet, pv_style_cache *cache);

static int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
                                      const css_sheet *sheet, pv_style_cache *cache) {
    int verdict;
    if (cache != NULL && pv_ptrmap_get(&cache->flowcol, el, &verdict)) return verdict;
    verdict = flex_column_flows_as_block_uncached(el, cs, sheet, cache);
    if (cache != NULL) pv_ptrmap_put(&cache->flowcol, el, verdict);
    return verdict;
}

static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
                                               const css_sheet *sheet, pv_style_cache *cache) {
    if (!(cs->display == CSS_DISP_FLEX
          && cs->flex_direction == CSS_FD_COLUMN
          && (cs->flex_wrap == CSS_FW_UNSET || cs->flex_wrap == CSS_FW_NOWRAP)
          && (cs->justify == CSS_JUSTIFY_UNSET || cs->justify == CSS_JUSTIFY_START)
          && (cs->align_items == CSS_AK_UNSET || cs->align_items == CSS_AK_STRETCH)))
        return 0;
    /* `order` reorders a column too, and a per-item `align-self` other than
     * stretch shrink-wraps that item: either makes the column not block flow. */
    for (const lxb_dom_node_t *c = el->first_child; c != NULL; c = c->next) {
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *ccs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)c),
                                             sheet, cache);
        if (ccs->order != CSS_LEN_UNSET && ccs->order != 0) return 0;
        if (ccs->align_self != CSS_AK_UNSET && ccs->align_self != CSS_AK_AUTO &&
            ccs->align_self != CSS_AK_STRETCH) return 0;
        /* A growing item or a vertical auto margin (the sticky footer) does NOT
         * leave block flow: the column's free space is handed to the painter as
         * each child's share (col_free_share) and spent when the column's box
         * closes, so the page keeps the full block engine. */
    }
    return 1;
}

/* A child of a flex column that flows as plain block (see above) is still a flex ITEM, and
 * every item is blockified (CSS Display 3 2.7): a `<span>` there is a block of its own, not an
 * inline fragment of its parent's line. A container that IS registered blockifies its items
 * through the container path instead, so this only answers for the block-flow case. The
 * parent's display is checked first because the flow test walks the siblings. */
static int is_flow_column_item(const lxb_dom_node_t *el, const css_sheet *sheet,
                               pv_style_cache *cache) {
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(
        lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
    if (pcs->display != CSS_DISP_FLEX || pcs->flex_direction != CSS_FD_COLUMN) return 0;
    return flex_column_flows_as_block(par, pcs, sheet, cache);
}

/* The share of its parent column's free space a child takes, when the parent is a
 * flex column that flows as block (above) with a definite height to distribute:
 * returns its PV_MAUTO_TOP/BOTTOM bits and stores its flex-grow (x100) in *grow.
 * 0 and *grow 0 for anything else. The painter spends that space when the
 * column's box closes (Flexbox 9.7 flexible lengths, then 8.1 auto margins). */
static int col_free_share(const lxb_dom_node_t *el, const css_style *cs,
                          const css_sheet *sheet, pv_style_cache *cache, int *grow) {
    *grow = 0;
    if (el == NULL || el->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED) return 0;
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                         sheet, cache);
    if (pcs->display != CSS_DISP_FLEX || pcs->flex_direction != CSS_FD_COLUMN ||
        !col_has_free_space(pcs) || !flex_column_flows_as_block(par, pcs, sheet, cache))
        return 0;
    int m = ((cs->margin_top == CSS_LEN_AUTO) ? PV_MAUTO_TOP : 0)
          | ((cs->margin_bottom == CSS_LEN_AUTO) ? PV_MAUTO_BOTTOM : 0);
    if (cs->flex_grow > 0) *grow = cs->flex_grow;
    return m;
}

/* The gap of a column that flows as block (above) is the space BETWEEN its items
 * (Flexbox 8.1), so every item but the first takes it as extra top margin. Folded
 * into the item's own style where the walk reads it, so the block margin and the
 * item's box both see it. (v1: a UA margin the item had is replaced, and margins
 * around the gap collapse, where flex keeps both.) */
static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            const css_sheet *sheet, pv_style_cache *cache) {
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                                    sheet, cache);
    if (pcs->gap <= 0 || pcs->display != CSS_DISP_FLEX ||
        pcs->flex_direction != CSS_FD_COLUMN)
        return;
    if (is_out_of_flow(cs) || cs->display == CSS_DISP_NONE) return;
    int prev = 0;
    for (const lxb_dom_node_t *c = el->prev; c != NULL && !prev; c = c->prev) {
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *ccs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)c),
                                                        sheet, cache);
        if (ccs->display != CSS_DISP_NONE && !is_out_of_flow(ccs)) prev = 1;
    }
    if (!prev || !flex_column_flows_as_block(par, pcs, sheet, cache)) return;
    int base = (cs->margin_top == CSS_LEN_UNSET || cs->margin_top == CSS_LEN_AUTO)
             ? 0 : cs->margin_top;
    cs->margin_top = base + pcs->gap;
}

/* Cheap prefilter: could fold_column_gap change this element's style? Only under a column flex
 * parent with a gap. resolve_context copies the (7 KB) style just when this is true. */
static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
                                pv_style_cache *cache) {
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                                    sheet, cache);
    return pcs->gap > 0 && pcs->display == CSS_DISP_FLEX && pcs->flex_direction == CSS_FD_COLUMN;
}

/* A flex/grid container that lays its children out itself (see above). */
static int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                               const css_sheet *sheet, pv_style_cache *cache) {
    return (cs->display == CSS_DISP_FLEX
            && !flex_column_flows_as_block(el, cs, sheet, cache))
        || cs->display == CSS_DISP_GRID;
}

/* An element with a declared width (or max-width) needs a box even with no
 * decoration: the width bounds EVERYTHING inside it, nested boxes included, and
 * only a box can carry that to them. Without one, `.container{max-width:48rem;
 * margin:0 auto}` -- the page wrapper of every CSS framework -- capped its own text
 * runs but let a decorated child box span the whole page; and a flex item's size
 * (`.meter{width:280px}` in a centring column) had nowhere to be read from
 * (spec/page_view.md, tanda 40). */
/* A flex/grid ITEM: its parent element is a layout container. Such an item is
 * blockified whatever its display says (CSS Display 3 2.7, Flexbox 4). */
static int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv_style_cache *cache) {
    /* A display:contents parent is transparent: the item belongs to the first
     * box-generating ancestor (Display 3 2.5). Bounded by the DOM depth. */
    const lxb_dom_node_t *par = el->parent;
    while (par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT) {
        const css_style *pcs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
        if (pcs->display != CSS_DISP_CONTENTS)
            return is_layout_container(par, pcs, sheet, cache);
        par = par->parent;
    }
    return 0;
}

/* A non-zero horizontal margin, either half. */
static int css_has_hmargin(const css_style *cs) {
    return (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO &&
            cs->margin_left != 0) ||
           (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO &&
            cs->margin_right != 0) ||
           cs->pct[CSS_PCT_MARGIN_LEFT] != 0 || cs->pct[CSS_PCT_MARGIN_RIGHT] != 0;
}

/* An INLINE element whose box model changes the line: horizontal padding, border or
 * margin (CSS 2.1 8.1, 10.3.1 -- they apply to inline boxes and move the text around
 * them), or a background that needs a shape (radius, vertical padding, a border).
 * A bare background alone stays on the per-fragment fill, which is the common
 * `<code>`/`<mark>` case and needs no box. */
static int css_inline_boxdeco(const css_style *cs) {
    int hpad = (cs->pad_left != CSS_LEN_UNSET && cs->pad_left > 0) ||
               (cs->pad_right != CSS_LEN_UNSET && cs->pad_right > 0) ||
               cs->pct[CSS_PCT_PAD_LEFT] > 0 || cs->pct[CSS_PCT_PAD_RIGHT] > 0;
    int vpad = (cs->pad_top != CSS_LEN_UNSET && cs->pad_top > 0) ||
               (cs->pad_bottom != CSS_LEN_UNSET && cs->pad_bottom > 0);
    int border = (cs->border_left_width != CSS_LEN_UNSET && cs->border_left_width > 0) ||
                 (cs->border_right_width != CSS_LEN_UNSET && cs->border_right_width > 0) ||
                 (cs->border_top_width != CSS_LEN_UNSET && cs->border_top_width > 0) ||
                 (cs->border_bottom_width != CSS_LEN_UNSET && cs->border_bottom_width > 0);
    int bg = (cs->background >= 0 && (cs->bg_alpha == CSS_LEN_UNSET || cs->bg_alpha > 0)) ||
             cs->bg_grad_n >= 2;
    int radius = cs->border_radius != CSS_LEN_UNSET && cs->border_radius > 0;
    return hpad || css_has_hmargin(cs) || border || (bg && (vpad || radius));
}

static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                             const css_sheet *sheet, pv_style_cache *cache) {
    if (!(cs->width > 0 || cs->pct[CSS_PCT_WIDTH] > 0 ||
          cs->max_width > 0 || cs->pct[CSS_PCT_MAX_WIDTH] > 0))
        return 0;
    if (is_layout_item(el, sheet, cache)) return 1;
    /* Otherwise only a BLOCK-level box: an inline-block with a width is an atom of
     * its line, sized on its run, and a box here would break the line around it. */
    if (cs->display == CSS_DISP_INLINE_BLOCK || cs->display == CSS_DISP_INLINE)
        return 0;
    return is_block_like_style(node_tag(el), cs);
}

/* A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is
 * what the UA sheet makes an <li>; an author display (inline-block chips, a flex
 * nav) removes it. */
static int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           pv_style_cache *cache) {
    const css_style *lcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)li),
                                         sheet, cache);
    return lcs->display == CSS_DISP_UNSET || lcs->display == CSS_DISP_LIST_ITEM;
}

/* The anonymous row is a BLOCK-level box, so only a parent that may be one gets it.
 * An inline-level parent (inline / inline-block) sitting in its own parent's mixed
 * line is an atom of that line (CSS 2.1 9.2.2): a row there split lobste.rs' story
 * title from its domain. It stays a row when its own parent is itself a row of
 * inline-blocks (it is then an item of that row, a nested container). */
static int is_inline_block_row(const lxb_dom_node_t *p, const css_sheet *sheet,
                               pv_style_cache *cache) {
    if (!children_all_inline_block(p, sheet, cache)) return 0;
    if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) return 1;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)p),
                                         sheet, cache);
    if (!is_inline_level_style(node_tag(p), pcs)) return 1;
    const lxb_dom_node_t *gp = p->parent;
    if (gp == NULL || gp->type != LXB_DOM_NODE_TYPE_ELEMENT) return 1;
    return children_all_inline_block(gp, sheet, cache);
}

/* True iff an element has NO IN-FLOW content of its own: no in-flow child elements
 * and no non-whitespace text. Such a decorated element (a styled bar, spacer, tile,
 * icon) is never reached by the text-node walk, so page_view emits a placeholder run
 * for it so its box reserves space and paints (spec/page_view.md §4 "Cajas vacías").
 *
 * A child that is display:none or OUT OF FLOW (position:absolute/fixed) is not
 * content: it is painted by the positioning pass, not by the parent's flow. Counting
 * such a child as content meant a `position:relative` wrapper holding only absolutely
 * positioned children (a hero with an overlay, a card with a corner badge) registered
 * no box at all -- so it painted nothing, reserved no height, and, worst of all, its
 * children lost their containing block and resolved their insets against a degenerate
 * 0x0 rect, landing off-screen. Comment and other node types carry no content. */
/* True when a child TEXT node of n carries non-blank text. The ::before text path fires from
 * a text node whose DIRECT parent is the host; a host whose text lives only in descendant
 * elements (a frame wrapping an sr-only caption and a video) never reaches it, so its
 * generated box is emitted at the host's entry instead. */
static int has_direct_text(const lxb_dom_node_t *n) {
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        lxb_dom_text_t *tx = lxb_dom_interface_text((lxb_dom_node_t *)c);
        const char *t = (const char *)tx->char_data.data.data;
        size_t len = tx->char_data.data.length;
        for (size_t i = 0; t != NULL && i < len; ++i)
            if (t[i] != ' ' && t[i] != '\t' && t[i] != '\n' && t[i] != '\r' && t[i] != '\f')
                return 1;
    }
    return 0;
}

/* A host whose text lives only in descendant elements and whose ::before is an OUT-OF-FLOW
 * generated box (a glow, a frame, an overlay): the text path never fires from the host, so
 * the box is emitted at the host's entry. Out-of-flow only: such a box reserves no flow
 * space, whereas an in-flow one (clearfix `content:" "` tables) would add rows to every
 * wrapper that holds text deeper -- the pre-existing, benchmark-stable behaviour. */
static int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet,
                                   pv_style_cache *cache) {
    if (has_direct_text(n)) return 0;
    const css_style *ecs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, cache);
    if (!ecs->content_before_on) return 0;
    css_style bps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, cache,
                                        CSS_PSEUDO_BEFORE);
    return bps.display != CSS_DISP_NONE && pseudo_generates_box(&bps) && pseudo_is_oof(&bps);
}

/* True when the element's resolved style carries ::before generated content
 * (spec/css.md ::before/::after: only `content` crosses over). BEFORE-only by
 * design: ::before has no pending mechanism, so entry emission (which needs a
 * textless subtree, where the text-node path can never fire) is single-fire by
 * construction. ::after stays on the pre-existing pending path: its content is
 * routinely zero-geometry by its own rule (`content:"."` + `height:0` +
 * `visibility:hidden`, the clearfix idiom), and this engine has no generated-box
 * model to honor that with -- emitting it as a normal run would paint a visible
 * line where every browser paints nothing. */
static int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                                 pv_style_cache *cache) {
    const css_style *ecs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, cache);
    if (ecs->content_before_str[0] != '\0') return 1;
    /* `content:""` generates a BOX when the pseudo has a style of its own (a glow, a frame,
     * an aspect-ratio spacer): the string is empty but the element does own ::before. A host
     * with no text of its own has no text node to fire it from. */
    if (!ecs->content_before_on) return 0;
    css_style bps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, cache,
                                        CSS_PSEUDO_BEFORE);
    return bps.display != CSS_DISP_NONE && pseudo_generates_box(&bps);
}

/* Depth cap for subtree_has_own_text: attacker-controlled nesting fails open to
 * "has text", i.e. the pre-existing behavior (no entry emission). */
#define PV_TEXTLESS_DEPTH_MAX 64

/* Skip predicates defined further down (used before their definitions). */
static int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                             const css_sheet *sheet, pv_style_cache *style_cache,
                             int js_enabled);
static int in_closed_details_subtree(const lxb_dom_node_t *n,
                                     const lxb_dom_node_t *base);
static int in_boilerplate_subtree(const lxb_dom_node_t *n,
                                  const lxb_dom_node_t *base);

/* True when the subtree holds no non-blank text of its own outside skipped /
 * hidden / closed-details subtrees -- exactly the text the walk could ever visit
 * (blank text is skipped at emit, hidden/skipped/closed text never is). Lets an
 * element whose only content would be generated (::before on an icon wrapper
 * holding one empty span) emit it at entry; with own text the text-node path
 * stays the single emitter, so double emission is impossible by construction. */
static int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                                const css_sheet *sheet, pv_style_cache *cache,
                                int js_enabled, int reader, int depth) {
    if (depth > PV_TEXTLESS_DEPTH_MAX) return 1;
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 1;
            continue;
        }
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (in_skipped_subtree(c, base, js_enabled)) continue;
        if (in_hidden_subtree(c, base, sheet, cache, js_enabled)) continue;
        if (in_closed_details_subtree(c, base)) continue;
        if (reader && in_boilerplate_subtree(c, base)) continue;
        if (subtree_has_own_text(c, base, sheet, cache, js_enabled, reader, depth + 1))
            return 1;
    }
    return 0;
}

/* A plain wrapper: a generic container with no decoration and no size of its own, so
 * it adds nothing to its parent's geometry (a `<div>` around an absolute <video>). */
static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs) {
    switch (lxb_dom_node_tag_id((lxb_dom_node_t *)c)) {
        case LXB_TAG_DIV: case LXB_TAG_SPAN: case LXB_TAG_SECTION: case LXB_TAG_ARTICLE:
        case LXB_TAG_HEADER: case LXB_TAG_FOOTER: case LXB_TAG_ASIDE: case LXB_TAG_FIGURE:
            break;
        default:
            return 0;
    }
    return !css_has_boxdeco(cs) && cs->height <= 0 && cs->min_height <= 0 && cs->width <= 0 &&
           cs->aspect_num <= 0;
}

static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
                                     pv_style_cache *cache, int depth) {
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *ce = lxb_dom_interface_element((lxb_dom_node_t *)c);
            const css_style *ccs = cached_element_style_ref(ce, sheet, cache);
            if (ccs->display == CSS_DISP_NONE) continue;
            if (ccs->position == CSS_POS_ABSOLUTE || ccs->position == CSS_POS_FIXED) continue;
            /* Out-of-flow content is not content of the box: a wrapper holding only
             * such children contributes nothing either, so the frame around it is as
             * empty as if the wrapper were not there (CSS 2.1 9.3.1: the box exists
             * whatever its content). */
            if (depth < PV_TEXTLESS_DEPTH_MAX && is_plain_wrapper(c, ccs) &&
                element_is_content_leaf_d(c, sheet, cache, depth + 1))
                continue;
            return 0;
        }
        if (c->type == LXB_DOM_NODE_TYPE_TEXT && !text_node_is_blank(c)) return 0;
    }
    return 1;
}

/* Whether a <video>/<audio> names anything to play: its own `src`, or a <source> child
 * with one. A source-less element has no frame to show but still has its CSS BOX (a
 * `background-color` placeholder, a radius, a declared size), exactly like any empty
 * decorated element -- so it must reach the empty-box path instead of vanishing. */
static int media_has_source(const lxb_dom_node_t *n) {
    size_t sl = 0;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    if (lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl) != NULL && sl > 0)
        return 1;
    for (const lxb_dom_node_t *ch = n->first_child; ch != NULL; ch = ch->next) {
        if (ch->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(ch) != LXB_TAG_SOURCE) continue;
        lxb_dom_element_t *sel = lxb_dom_interface_element((lxb_dom_node_t *)ch);
        if (lxb_dom_element_get_attribute(sel, (const lxb_char_t *)"src", 3, &sl) != NULL && sl > 0)
            return 1;
    }
    return 0;
}

static int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                                   pv_style_cache *cache) {
    return element_is_content_leaf_d(n, sheet, cache, 0);
}

struct pv_flow_reg;
static bx_table_role node_table_role(const lxb_dom_node_t *n, const struct pv_flow_reg *fr);
/* Nonzero when cell is a RICH cell of a gridded table: walked, each of its runs a member
 * of the table's grid with the cell as the item (spec/page_view.md "Celda rica"). */
static int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                             struct pv_flow_reg *fr);
static int table_columns(const lxb_dom_node_t *table, const struct pv_flow_reg *fr);
static int table_cell_pos(struct pv_flow_reg *fr, const lxb_dom_node_t *table,
                          const lxb_dom_node_t *cell, int *row, int *col);
static int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
                          long max);

static void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                            const css_sheet *sheet,
                            const char **href, size_t *href_len,
                            const lxb_dom_node_t **block, int *heading,
                            int *fg, int *bg, int *bold, int *italic,
                            int *align, int *font_scale, int *font_abs,
                            int *line_scale, int *deco,
                            const lxb_dom_node_t **li, int *list_depth, int *ordered,
                            pv_container_reg *reg, pv_cont_info *cont, pv_box_info *box,
                            pv_text_ext *ext, pv_box_reg *box_reg,
                            pv_container_reg *float_reg, int *block_id_out,
                            pv_style_cache *style_cache, struct pv_flow_reg *flowreg) {
    *href = NULL; *href_len = 0; *block = base; *heading = 0; *fg = -1; *bg = -1;
    *bold = 0; *italic = 0; *align = CSS_ALIGN_UNSET; *font_scale = 0; *font_abs = 0;
    *line_scale = 0;
    *deco = -1;
    *li = NULL; *list_depth = 0; *ordered = 0;
    cont->id = -1; cont->display = 0; cont->gap = 0;
    cont->justify = FX_JUSTIFY_START; cont->cols = 0;
    for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cont->col_w[gk] = 0;
    cont->col_span = 0;
    cont->grow = -1; cont->shrink = -1; cont->basis = CSS_LEN_UNSET;
    cont->order = CSS_LEN_UNSET; cont->direction = 0;
    cont->item = NULL;
    cont->float_side = 0; cont->float_id = -1; cont->float_clear = 0;
    cont->float_ml = 0; cont->float_ml_pct = 0;
    cont->float_mr = 0; cont->float_mr_pct = 0;
    cont->float_w = 0; cont->float_w_pct = 0; cont->float_box = -1;
    cont->float_ow = 0; cont->float_ow_pct = 0; cont->float_obox = -1;
    cont->float_oid = -1; cont->float_oside = 0;
    cont->float_oml = 0; cont->float_oml_pct = 0;
    cont->float_omr = 0; cont->float_omr_pct = 0;
    cont->wrap = 0; cont->row_gap = -1; cont->align_items = 0; cont->align_self = 0;
    cont->justify_self = CSS_AK_UNSET;
    cont->mauto = 0;
    cont->align_content = 0; cont->justify_items = 0;
    cont->grid_rows = 0; cont->grid_flow = 0; cont->row_span = 0;
    cont->grid_row_start = -1; cont->grid_col_start = -1;
    cont->box_id = -1; cont->box_pending = 0; cont->anon_row = 0;
    cont->anc_n = 0;
    for (int ak = 0; ak < PV_CONT_DEPTH; ++ak) {
        cont->anc_id[ak] = -1;
        cont->anc_item[ak] = NULL;
    }
    box->l = 0; box->r = 0; box->w = 0; box->center = 0;
    box->mt = PV_LEN_UNSET; box->mb = PV_LEN_UNSET;
    box->ua = BX_UA_NONE;
    /* Symbolic halves start at none: without this they are stack garbage on
     * every caller that declares pv_box_info without zeroing it (all of
     * them), and the merge below reads them — nondeterministic render. */
    box->w_pct = 0; box->l_pct = 0; box->r_pct = 0;
    box->mt_pct = 0; box->mb_pct = 0;
    box->mw = 0; box->mw_pct = 0;
    pv_text_ext_reset(ext);
    *block_id_out = -1;
    int got_link = 0, got_block = 0, got_heading = 0, heading_in_atom = 0, got_color = 0, got_bg = 0, got_cont = 0;
    int color_inherits = 0;   /* an element on the walk said `color:inherit|currentColor` */
    int got_align = 0, got_fs = 0, got_lh = 0, got_deco = 0, got_hbox = 0, got_boxdeco = 0;
    /* The text-align the run's anonymous inline-block row inherits (see below). */
    int row_align = CSS_ALIGN_UNSET, row_align_seek = 0, row_align_found = 0;
    /* font-size chaining (spec/css.md "font-size: absolute vs relative"): a RELATIVE
     * declaration (em/%/smaller/larger) does not end the search -- it multiplies into
     * fs_rel and the walk continues outward until an ABSOLUTE one anchors the chain
     * (`.card{font-size:14px} .card h3{font-size:1.2em}` -> 16.8px). A chain that
     * reaches the root with no anchor stays relative, which is what an inline inside
     * a heading needs. */
    double fs_rel = 1.0;
    int fs_rel_any = 0;
    /* The heading itself declared font-size (any unit): that declaration, not the
     * UA `h1{font-size:2em}`, is the heading's font-size, so the painter must not
     * apply the UA heading scale on top of it. */
    int heading_fs_own = 0;
    int got_li = 0, got_list_kind = 0, got_float = 0;
    const lxb_dom_node_t *float_el = NULL;   /* the nearest float founder */
    const lxb_dom_node_t *float_oel = NULL;  /* the OUTERMOST float founder (last one met) */
    /* Set once the walk passes through (or starts at) an absolutely/fixed positioned
     * element. Per CSS 2.2 section 9.7 such an element computes `float` to none and is
     * taken out of flow, so it does NOT join an ancestor float's column -- the OOF
     * positioner places it against its containing block instead. Without this a
     * `position:absolute` comment badge inside a floated story card inherited the
     * card's float and flowed as an extra line (slashdot's teal header ballooning). */
    int oof_seen = 0;
    /* Set once the walk reaches the run's INNERMOST flex/grid container. `width` is not
     * an inherited property: a container's own width (or a container-float's column
     * width) sizes the container, never its items. So the run's box width may be seeded
     * only from its OWN element or inline wrappers BELOW the container; at or above the
     * container the width belongs to the container's layout, not to this item. Without
     * this an `.ua{width:50%}` bar of inline-block <li> made every login/sign-up item
     * 50% of the PAGE (three page-half teal blocks) instead of small shrink-wrapped
     * links inside the bar. A plain (non-flex) run never crosses a container, so its
     * float-column/max-width seeding is unchanged. */
    int crossed_container = 0;
    int prev_box_id = -1;  /* the box-carrying block seen one step more inner, for parent linking */
    int tag_bold = 0, tag_italic = 0;
    int css_bold = 0, css_italic = 0, got_css_bold = 0, got_css_italic = 0;
    /* Stage 3: the flex ITEM is the element visited just before the container on
     * this walk (its direct child on the run's path). Track the previous element's
     * flex values so the container hit can adopt them; text directly inside the
     * container (anonymous item) has no previous element and keeps the sentinels. */
    int prev_grow = -1, prev_shrink = -1;
    int prev_basis = CSS_LEN_UNSET, prev_order = CSS_LEN_UNSET;
    int prev_align_self = CSS_AK_UNSET;
    int prev_justify_self = CSS_AK_UNSET;
    int prev_mauto = 0;
    /* The item's raw placement sides (FX_GL_*): resolved only at its container,
     * the one place that knows how many tracks a negative line counts back from. */
    int prev_gcs = FX_GL_AUTO, prev_gce = FX_GL_AUTO;
    int prev_grs = FX_GL_AUTO, prev_gre = FX_GL_AUTO;
    unsigned prev_area_name = 0u;
    int have_prev_el = 0;
    const lxb_dom_node_t *prev_el = NULL;
    /* The nearest RICH table cell on the chain, pending until the walk reaches its
     * table: that table is then the run's grid container and the cell its item. */
    const lxb_dom_node_t *tcell = NULL;

    /* A text node's context starts at its parent element; an ELEMENT passed
     * directly (a collected table cell, an input, an image) starts at itself,
     * so its own rules (td{...}) and inline style= are not skipped. */
    const lxb_dom_node_t *start =
        (n->type == LXB_DOM_NODE_TYPE_ELEMENT) ? n : n->parent;
    for (const lxb_dom_node_t *p = start; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
            lxb_tag_id_t t = lxb_dom_element_tag_id(el);
            /* A read-only view of the memoized style (7 KB: copying it at every ancestor of every
             * run was the single biggest cost of the cascade). A private copy exists only for the
             * levels this walk adjusts: a column-flex gap fold, or a <fieldset>'s UA defaults. */
            const css_style *cs = cached_element_style_ref(el, sheet, style_cache);
            css_style cs_own;
            if (column_gap_candidate(p, sheet, style_cache) ||
                (t == LXB_TAG_FIELDSET &&
                 (cs->border_top_width == CSS_LEN_UNSET || cs->border_top_width <= 0 ||
                  cs->pad_top == CSS_LEN_UNSET || cs->pad_top <= 0))) {
                cs_own = *cs;
                fold_column_gap(p, &cs_own, sheet, style_cache);
                if (t == LXB_TAG_FIELDSET) {
                    if (cs_own.border_top_width == CSS_LEN_UNSET || cs_own.border_top_width <= 0) {
                        cs_own.border_top_width = 1;  cs_own.border_right_width = 1;
                        cs_own.border_bottom_width = 1; cs_own.border_left_width = 1;
                        cs_own.border_top_style = CSS_BST_SOLID; cs_own.border_right_style = CSS_BST_SOLID;
                        cs_own.border_bottom_style = CSS_BST_SOLID; cs_own.border_left_style = CSS_BST_SOLID;
                        cs_own.border_top_color = 0xCCCCCC; cs_own.border_right_color = 0xCCCCCC;
                        cs_own.border_bottom_color = 0xCCCCCC; cs_own.border_left_color = 0xCCCCCC;
                    }
                    if (cs_own.pad_top == CSS_LEN_UNSET || cs_own.pad_top <= 0) {
                        cs_own.pad_top = 8; cs_own.pad_right = 8;
                        cs_own.pad_bottom = 8; cs_own.pad_left = 8;
                    }
                }
                cs = &cs_own;
            }
            /* The UA monospace of code/kbd/samp/tt sits below the element's own author
             * family and above anything it would inherit. */
            if (is_mono_tag(t) && !ext->family_locked && ext->font_family == 0 &&
                cs->font_family == CSS_FF_UNSET) {
                ext->font_family = CSS_FF_MONO;
                ext->family_locked = 1;
            }
            pv_text_ext_merge(ext, cs);

            if (is_bold_tag(t)) tag_bold = 1;
            if (is_italic_tag(t)) tag_italic = 1;
            if (!got_css_bold && cs->bold != -1) { css_bold = cs->bold; got_css_bold = 1; }
            if (!got_css_italic && cs->italic != -1) { css_italic = cs->italic; got_css_italic = 1; }
            /* Is THIS ancestor a flex/grid container of the run? (Same test used to
             * register the container below, computed once and reused there.) The moment
             * the walk reaches it, the item's own width is settled -- see crossed_container. */
            int is_real_cont = is_layout_container(p, cs, sheet, style_cache);
            bx_table_role trole = (reg != NULL && flowreg != NULL)
                                  ? node_table_role(p, flowreg) : BX_TROLE_NONE;
            if (trole == BX_TROLE_CELL && tcell == NULL && cell_is_grid_item(p, base, flowreg))
                tcell = p;
            /* An author display:flex|grid on the <table> itself wins: the cell then is
             * whatever that container makes of it, not a synthesised grid item. */
            int is_table_cont = (trole == BX_TROLE_TABLE && tcell != NULL && !is_real_cont);
            if (trole == BX_TROLE_TABLE && !is_table_cont) tcell = NULL;
            int is_anon_cont = (reg != NULL && !is_real_cont && !is_table_cont) &&
                               is_inline_block_row(p, sheet, style_cache);
            int p_is_container = (reg != NULL) &&
                                 (is_real_cont || is_anon_cont || is_table_cont);
            if (p_is_container) crossed_container = 1;
            if (!got_li && t == LXB_TAG_LI) { *li = p; got_li = 1; }
            if (t == LXB_TAG_UL || t == LXB_TAG_OL) {
                /* The UA indent of a list level IS its padding-inline-start (HTML
                 * rendering 15.3.7): an author padding-left replaces it, and the box
                 * model applies that one, so the level no longer counts here. */
                if (cs->pad_left == CSS_LEN_UNSET && cs->pct[CSS_PCT_PAD_LEFT] == 0)
                    ++(*list_depth);
                if (!got_list_kind) { *ordered = (t == LXB_TAG_OL); got_list_kind = 1; }
            }
            if (!got_link && t == LXB_TAG_A) {
                size_t hl = 0;
                const lxb_char_t *h =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"href", 4, &hl);
                if (h != NULL && hl > 0) { *href = (const char *)h; *href_len = hl; got_link = 1; }
            }
            /* Is THIS ancestor the heading itself? (Distinct from got_heading, which
             * only says the walk has PASSED one.) The font-size rule below needs the
             * difference. */
            int heading_here = 0;
            if (!got_heading) {
                int lv = heading_level(t);
                if (lv) {
                    *heading = lv; got_heading = 1; heading_here = 1;
                    /* The run's block is a strict descendant of the heading (a
                     * `display:block` link inside `h2{margin:0}`): the flat run model
                     * folds the heading's box into the run, so the heading's DECLARED
                     * margin must ride along or the UA heading margin fills the gap
                     * the author zeroed. Undeclared stays UA; the block's own wins. */
                    if (got_block && *block != p) {
                        if (box->mt == PV_LEN_UNSET && box->mt_pct == 0) {
                            box->mt = (cs->margin_top != CSS_LEN_UNSET) ? cs->margin_top : PV_LEN_UNSET;
                            box->mt_pct = cs->pct[CSS_PCT_MARGIN_TOP];
                        }
                        if (box->mb == PV_LEN_UNSET && box->mb_pct == 0) {
                            box->mb = (cs->margin_bottom != CSS_LEN_UNSET) ? cs->margin_bottom : PV_LEN_UNSET;
                            box->mb_pct = cs->pct[CSS_PCT_MARGIN_BOTTOM];
                        }
                    }
                }
            }
            /* A block INSIDE an inline-block that sits in a mixed line is internal
             * to that atom (CSS 2.1 9.2.2): the line belongs to the block around the
             * inline-block, so the search starts over above it. Without this the
             * <summary> of lobste.rs' inline-block `details.caches` broke the byline
             * into three lines. (v1: a multi-block inline-block inside a sentence
             * flattens into the line.) */
            if (got_block && *block != p && cs->display == CSS_DISP_INLINE_BLOCK &&
                !is_out_of_flow(cs) && in_mixed_line(p, sheet, style_cache)) {
                got_block = 0;
                /* A heading seen on the way up lives INSIDE this atom: its margin is the
                 * atom's own (laid out by the item), not the margin of the block found
                 * above, which the UA heading margin would otherwise leak into. */
                if (got_heading) heading_in_atom = 1;
            }
            int block_set_here = (!got_block &&
                                  (causes_block_break(t, cs->display) ||
                                   (reg != NULL && is_flow_column_item(p, sheet, style_cache))));
            if (block_set_here) {
                *block = p; got_block = 1;
                /* The leaf block's OWN vertical margins override the UA (a wrapper's
                 * do not, so they are not duplicated across its inner blocks).
                 * A table row has NO margins in real CSS (margins do not apply to
                 * table-row boxes): default it to 0 explicitly, or the painter
                 * spaces every row a full paragraph apart (4x-tall tables). */
                int row_zero = (t == LXB_TAG_TR ||
                                (heading_in_atom && ua_tag_of(t) == BX_UA_NONE)) ? 0 : PV_LEN_UNSET;
                box->mt = (cs->margin_top != CSS_LEN_UNSET) ? cs->margin_top : row_zero;
                box->mb = (cs->margin_bottom != CSS_LEN_UNSET) ? cs->margin_bottom : row_zero;
                /* The percentage half of the same two margins. It resolves against
                 * the containing block WIDTH, not its height (CSS 2.1 8.3) -- the
                 * one rule about percentage margins that surprises everyone. */
                box->mt_pct = cs->pct[CSS_PCT_MARGIN_TOP];
                box->mb_pct = cs->pct[CSS_PCT_MARGIN_BOTTOM];
                /* ...and WHICH element it is, so the painter can apply that element's
                 * user-agent margin instead of assuming <p>. Same nearest-block-
                 * ancestor rule as the margins it rides with. spec/box_style.md 4d. */
                box->ua = ua_tag_of(t);
                /* The leaf block's own `clear` ends any preceding float band (float.md). */
                cont->float_clear = (cs->clear != CSS_CLEAR_UNSET) ? cs->clear : 0;
            }
            /* Out-of-flow state BELOW this element: whether the run already crossed
             * an absolutely/fixed positioned boundary strictly inside `p`. A flex/grid
             * container's item is `prev_el` (p's direct child on this walk), so this
             * -- not the post-update oof_seen -- is what decides item membership: an
             * element that is ITSELF the container still owns its own children. */
            int oof_below = oof_seen;
            /* An absolutely/fixed positioned self-or-ancestor takes this run out of
             * flow: mark it so no enclosing float claims the run (float:none per
             * CSS 2.2 section 9.7). Checked before the float test below so the
             * positioned element itself is never treated as a float either. */
            if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED)
                oof_seen = 1;
            /* Nearest floated self-or-ancestor block: its side + a document-order id so
             * the painter groups the runs of one floated element into one column. A run
             * inside an out-of-flow (absolute/fixed) subtree is excluded: it is placed
             * by the positioner, not the float column. */
            /* `float` does not apply to a flex/grid item (Flexbox 1 section 4, Grid 1
             * section 6.1): the item stays in its container's line. jkanime's dark-mode
             * switch (`float:left` inside a Bootstrap `.row`) became a float band and
             * pushed the search field to the next line. */
            if (!oof_seen && float_reg != NULL && is_block_like_style(t, cs) &&
                (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) &&
                !parent_is_author_container(p, sheet, style_cache) &&
                /* ...unless it is the lone item of its parent's anonymous row, which
                 * places it (see is_float_container_style). */
                !(is_float_container_style(cs) && p->parent != NULL &&
                  row_lone_float_side(p->parent, sheet, style_cache) != 0 &&
                  is_inline_block_row(p->parent, sheet, style_cache))) {
                /* The OUTERMOST founder (spec/float.md §7d.1): EVERY floated
                 * ancestor refreshes it, so when the walk ends it names the
                 * highest one. Same halves as the nearest founder's margins;
                 * the post-walk fixup below folds it back to -1 when the
                 * nearest IS the outermost (single-level float, old path). */
                cont->float_oid = container_id(float_reg, p);
                cont->float_oside = cs->float_side;
                cont->float_oml = 0; cont->float_oml_pct = 0;
                cont->float_omr = 0; cont->float_omr_pct = 0;
                if (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO)
                    cont->float_oml = cs->margin_left;
                cont->float_oml_pct = cs->pct[CSS_PCT_MARGIN_LEFT];
                if (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO)
                    cont->float_omr = cs->margin_right;
                cont->float_omr_pct = cs->pct[CSS_PCT_MARGIN_RIGHT];
                cont->float_ow = (cs->width > 0 && !CSS_LEN_IS_INTRINSIC(cs->width)) ? cs->width : 0;
                cont->float_ow_pct = (cs->pct[CSS_PCT_WIDTH] > 0) ? cs->pct[CSS_PCT_WIDTH] : 0;
                cont->float_obox = -1;
                float_oel = p;
                if (!got_float) {
                    cont->float_side = cs->float_side;
                    cont->float_id = container_id(float_reg, p);
                    got_float = 1;
                    float_el = p;
                    /* The founder's OWN margins travel with the float context
                     * (spec/float.md §7c.1): the band packer positions outer
                     * (margin) boxes, and only the founder's style answers that —
                     * the run's nearest-hbox insets below belong to descendants.
                     * Both <length-percentage> halves, so a % margin resolves
                     * against the band width at layout time. Gated by caps.css
                     * upstream like every other author length: without it the
                     * cascade fields below read UNSET/0. */
                    if (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO)
                        cont->float_ml = cs->margin_left;
                    cont->float_ml_pct = cs->pct[CSS_PCT_MARGIN_LEFT];
                    if (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO)
                        cont->float_mr = cs->margin_right;
                    cont->float_mr_pct = cs->pct[CSS_PCT_MARGIN_RIGHT];
                    cont->float_w = (cs->width > 0 && !CSS_LEN_IS_INTRINSIC(cs->width))
                                   ? cs->width : 0;
                    cont->float_w_pct = (cs->pct[CSS_PCT_WIDTH] > 0) ? cs->pct[CSS_PCT_WIDTH] : 0;
                    /* The float COLUMN is sized by the floated element's own width, which
                     * the nearest-hbox search misses whenever a width-less inner wrapper
                     * (a padding-only <header>/<div>) claimed the hbox first. Seed the box
                     * width from the float element when still unset, so the whole column
                     * (headers included) takes the float's width instead of being mistaken
                     * for width-less and split evenly across the row (slashdot grid_24
                     * stories collapsing into thin columns). A width-less float seeds
                     * nothing and keeps its even-split. */
                    /* Only the px half: a `%` is the column's width, resolved ONCE by the
                     * band packer from float_w_pct. Seeded on the runs too, the painter
                     * resolved it again against the column (25% of a 225px float). */
                    if (box != NULL && !crossed_container && box->w == 0 && box->w_pct == 0) {
                        if (cs->width != CSS_LEN_UNSET && cs->width > 0) box->w = cs->width;
                    }
                }
            }
            /* Horizontal box from the nearest block ancestor that declares one, so a
             * wrapper's max-width/centering/padding reaches all its descendants. Skipped
             * once the walk crossed the run's flex/grid container: that container's width
             * sizes the container, not this item (crossed_container). A margin-only
             * wrapper above the container (like `.main-content{margin-right:320px}`)
             * does NOT seed runs: its margin lives on its own box def, and the
             * painter applies it when the box opens (band/shared context) — seeding
             * it onto runs too counts it twice (slashdot's column came out ~540px
             * instead of ~654). */
            if (!got_hbox && !crossed_container && is_block_like_style(t, cs) && css_has_hbox(cs)) {
                css_hbox_resolve(cs, box);
                /* The float founder's own `%` width is its column (float_w_pct), see above. */
                if (p == float_el && box != NULL) box->w_pct = 0;
                got_hbox = 1;
            }
            /* Box engine (Hito 23b-8 Step D): EVERY box-carrying block ancestor is
             * registered so the box tree has an entry for it (text-less wrappers
             * included). The nearest one is the run's block_id (*block_id_out). As the
             * walk moves outward, each inner box's parent_id is stamped with the next
             * (outer) box found, so the registry holds the parent links. block_id is
             * structure; the decoration (on the box def) is author presentation that
             * render_doc gates behind caps.css. */
            int this_box = -1;   /* box registered for THIS ancestor, or -1 */
            /* A flex/grid item is blockified (CSS Display 3 2.7): `li{display:inline}`
             * in a flex nav is still a box, and a horizontal margin is reason enough
             * for one -- the item's box is the only place its margin can live, so
             * without it a Bootstrap footer's links ran together. Asked only for an
             * element that would otherwise not get a box, so the item lookup stays
             * off the common path. */
            int want_box = 0;
            int inline_deco_box = 0;
            /* display:contents generates no box at all (Display 3 2.5): its own
             * background, padding and margins never paint or inset anything. */
            if (box_reg != NULL && cs->display != CSS_DISP_CONTENTS) {
                int gen = generates_box_style(t, cs);
                int has_deco = css_has_boxdeco(cs);
                /* A block paints its own BORDER BOX (CSS 2.1 14.2.1): a `background-color`
                 * alone is decoration. Left on the runs it is only a band behind the lines
                 * of text, so a wrapper whose content is all floats or boxes (slashdot's
                 * `body > section{background:#fff}`) painted nothing and the page showed
                 * the body colour through it. */
                /* A <table> too: its background shows through the border-spacing
                 * around and between the cells (CSS 2.1 17.5.1). Rows and row groups
                 * stay on the runs. */
                bx_table_role brole = (!has_deco && cs->background >= 0)
                    ? node_table_role((const lxb_dom_node_t *)p, flowreg) : BX_TROLE_NONE;
                if (!has_deco && cs->background >= 0 &&
                    (cs->bg_alpha == CSS_LEN_UNSET || cs->bg_alpha > 0) &&
                    (brole == BX_TROLE_NONE || brole == BX_TROLE_TABLE))
                    has_deco = 1;
                int cgrow = 0;
                if (gen && has_deco) {
                    want_box = 1;
                } else if (gen && (cs->float_side == CSS_FLOAT_LEFT ||
                                   cs->float_side == CSS_FLOAT_RIGHT)) {
                    /* A float IS a box (CSS 2.1 9.5): the root of its own BFC, and the
                     * only edge its shrink-to-fit width can be measured up to. Without
                     * one a bare `li{float:left}` left the padding of its inner
                     * `a{display:block}` uncounted and every nav label was squeezed by
                     * exactly that padding (Bootstrap 3 navbars, telegram). */
                    want_box = 1;
                } else if (!gen && (cs->display == CSS_DISP_UNSET ||
                                    cs->display == CSS_DISP_INLINE) &&
                           css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache)) {
                    /* An inline-level box: it flows in its line (the painter keeps it
                     * off the box stack) but carries the padding/border/margin the
                     * text must clear and the decoration painted around it. */
                    want_box = 1;
                    inline_deco_box = 1;
                } else if (col_free_share(p, cs, sheet, style_cache, &cgrow) != 0 ||
                           cgrow > 0) {
                    /* A share of a column's free space moves or grows this child:
                     * only a box can carry that to the painter. */
                    want_box = 1;
                } else {
                    /* item_sizes_itself already blockifies an item with a width. */
                    int sized = item_sizes_itself(p, cs, sheet, style_cache);
                    /* A layout item's BACKGROUND alone needs a box too: in flow
                     * the row background paints the same rect, but an item is
                     * sized by its line or grid area (stretch), not by its text. */
                    int has_bg = (cs->background >= 0 &&
                                  (cs->bg_alpha == CSS_LEN_UNSET || cs->bg_alpha > 0)) ||
                                 cs->bg_grad_n >= 2 || cs->bg_image_url[0] != '\0';
                    /* A table cell laid out as a grid item is one too (tcell == p). */
                    want_box = sized ||
                               ((has_deco || has_bg || css_has_hmargin(cs)) &&
                                (is_layout_item(p, sheet, style_cache) || tcell == p));
                }
            }
            if (want_box) {
                int bid = box_reg_id_ex(box_reg, p, cs, pv_cached_font_px(style_cache, p),
                                         sheet, style_cache);
                if (bid >= 0 && inline_deco_box) box_reg->def[bid].display = CSS_DISP_INLINE_BOX;
                if (bid >= 0) {
                    if (!got_boxdeco) {
                        *block_id_out = bid;
                        got_boxdeco = 1;
                        /* A margin belongs to an ELEMENT and is applied exactly once,
                         * where that element's box begins -- OUTSIDE its border box.
                         * When this very ancestor is both the run's nearest block and
                         * the owner of the run's box, the box def already carries these
                         * margins (boxdef_from_style) and the painter applies them when
                         * it opens the box. Leaving them on the run too would apply the
                         * same margin a second time INSIDE the box, which is where the
                         * old engine put a block's whole margin-top: it made every
                         * decorated block that much taller instead of moving it down. */
                        if (block_set_here && box != NULL) {
                            box->mt = 0; box->mb = 0;
                            box->mt_pct = 0; box->mb_pct = 0;
                        }
                    }
                    if (prev_box_id >= 0)
                        box_reg->def[prev_box_id].parent_id = bid;
                    prev_box_id = bid;
                    this_box = bid;
                }
            }
            if (cont != NULL && float_el == p && this_box >= 0) cont->float_box = this_box;
            if (cont != NULL && float_oel == p && this_box >= 0) cont->float_obox = this_box;
            /* The container found one step in carried no box of its own: the first
             * box further out is the rect its items lay out in. */
            if (cont != NULL && cont->box_pending && this_box >= 0) {
                cont->box_id = this_box;
                cont->box_pending = 0;
            }
            if (!got_color) {
                int c = -1;
                if (cs->color >= 0) c = cs->color;
                else if (t == LXB_TAG_FONT) c = font_color_attr(el);
                if (c >= 0) { *fg = c; got_color = 1; }
                else if (cs->color == CC_COLOR_CURRENT) color_inherits = 1;
            }
            /* background-color does not inherit in CSS; in this flat model we take
             * the nearest ancestor's so a block's background shows behind its text.
             * The legacy bgcolor attribute is the fallback when no CSS won.
             * currentColor resolves to the element's own color (already resolved in
             * this pass), and transparent propagates as a sentinel. */
            /* background-clip:text (2026-07-19): that ancestor's background
             * lives INSIDE the glyphs (pv_text_ext_merge captures it as the
             * fill source), never as a band behind the text -- skip it here
             * and let an outer ancestor still supply a band background. */
            /* An ancestor that REGISTERS A BOX and paints a background of its own
             * (colour, gradient or image) ends the search with NO row band: that
             * box paints the background itself, over its exact rect. Letting the
             * walk continue past it handed the row an OUTER element's colour and
             * painted it, full width, on top of what the box had just drawn --
             * every gradient hero lost its heading to a band of the page colour,
             * and a narrow box's band overhung its edges. */
            if (!got_bg && cs->bg_clip != CSS_BGC_TEXT && this_box >= 0 &&
                (cs->background >= 0 || cs->bg_grad_n >= 2 || cs->bg_image_url[0] != '\0')) {
                *bg = -1;
                got_bg = 1;
            }
            if (!got_bg && cs->bg_clip != CSS_BGC_TEXT) {
                int b = -1;
                if (cs->background >= 0) b = cs->background;
                else if (cs->background == CC_COLOR_CURRENT && got_color) b = *fg;
                else if (cs->background == CC_COLOR_TRANSPARENT) b = CC_COLOR_TRANSPARENT;
                if (b >= 0 || b == CC_COLOR_TRANSPARENT) { *bg = b; got_bg = 1; }
            }
            if (!got_align && cs->text_align != CSS_ALIGN_UNSET) {
                *align = (int)cs->text_align; got_align = 1;
            }
            if (row_align_seek && !row_align_found && cs->text_align != CSS_ALIGN_UNSET) {
                row_align = (int)cs->text_align; row_align_found = 1;
            }
            if (!got_fs && cs->font_scale != 0) {
                if (heading_here) heading_fs_own = 1;
                if (cs->font_abs) {
                    *font_scale = round_pct(cs->font_scale * fs_rel);
                    /* An absolute font-size REPLACES the user-agent heading scale
                     * only when the author declared it ON the heading (or inside
                     * it): that is a declaration for the same property on the same
                     * element, and a real cascade lets it win. Declared on an
                     * ANCESTOR it is merely the heading's INHERITED value, and the
                     * UA rule `h1 { font-size: 2em }` still doubles it -- so it must
                     * stay a multiplier of the UA base, not replace it.
                     *
                     * Treating every absolute size as a replacement made
                     * `body { font-size: 16px }` -- which is on essentially every
                     * real page, and is what the `font` shorthand expands to --
                     * render h1, h2 and p at exactly the same size: the whole
                     * document lost its heading hierarchy. The multiplier is exact
                     * rather than approximate because font_scale is already a
                     * percent of the same 16px root that the UA base is built from,
                     * so base(= scale x 16) x font_scale/100(= px/16) == scale x px. */
                    *font_abs = (got_heading && !heading_here && !heading_fs_own) ? 0 : 1;
                    got_fs = 1;
                } else {
                    fs_rel *= (double)cs->font_scale / 100.0;
                    /* Clamp every step, not just the product: a hostile page nesting
                     * hundreds of `font-size:2em` must not overflow the accumulator. */
                    if (fs_rel > PV_FONT_REL_MAX) fs_rel = PV_FONT_REL_MAX;
                    else if (fs_rel < PV_FONT_REL_MIN) fs_rel = PV_FONT_REL_MIN;
                    fs_rel_any = 1;
                }
            }
            if (!got_lh && cs->line_scale != 0) { *line_scale = cs->line_scale; got_lh = 1; }
            /* text-decoration: nearest ancestor that sets it (incl. an explicit
             * `none` = 0, which drops a link underline). -1 means still unset. */
            if (!got_deco && cs->text_decoration != -1) { *deco = cs->text_decoration; got_deco = 1; }
            /* Nearest flex/grid container: derived from the SAME resolved css_style
             * (cs) as the colors above, so a <style> rule feeds gap/justify/columns,
             * not just an inline style=. Its runs share one id so the presentation
             * layer can lay the container out. Structure, so render_doc applies it
             * regardless of caps.css. */
            /* Flex/grid containers on the walk. EVERY one is registered and
             * DESCRIBED (reg->def), not just the innermost: laying out an outer
             * container needs its own parameters, and a grid whose children are all
             * flex containers has no run that would otherwise carry them. The
             * ancestor chain (anc_id/anc_item) is recorded innermost-first so
             * pv_build can link parent_id/parent_item. The INNERMOST one additionally
             * fills *cont (the run's own container annotation), exactly as before.
             *
             * A real display:flex|grid wins over the anonymous inline-block row: the
             * two are mutually exclusive for one element, and the author's own
             * declaration is never overwritten by the synthesised row. */
            {
                int is_real = is_real_cont || is_table_cont;
                int is_anon = is_anon_cont;
                /* The item of a table grid is the CELL, two or three levels in (past the
                 * row and the row group), and it carries no flex/grid item properties. */
                const lxb_dom_node_t *item_el = is_table_cont ? tcell : prev_el;
                int have_item = is_table_cont ? 1 : have_prev_el;
                int item_props = have_prev_el && !is_table_cont;
                /* CSS Flexbox 4.1: an absolutely positioned child of a flex (or grid)
                 * container is NOT an item -- it is placed by the positioner and takes
                 * no share of the line. Skipping the whole block leaves the run with no
                 * membership in this container (and none in any container further out,
                 * since it is out of flow with respect to those too), while the
                 * container itself is still registered by the in-flow siblings that DO
                 * belong to it. Without this an absolutely positioned sibling ate a
                 * full item share and starved the growing items beside it. */
                if (reg != NULL && (is_real || is_anon) && !oof_below) {
                    int cid_here = container_id(reg, p);
                    if (cid_here >= 0) {
                        pv_cont_def *cd = &reg->def[cid_here];
                        if (is_table_cont) {
                            cd->display = BX_DISPLAY_GRID;
                            cd->cols = table_columns(p, flowreg);
                            cd->justify = FX_JUSTIFY_START;
                            cd->gap = pv_table_spacing(cs);
                            cd->row_gap = cd->gap;
                            cd->is_table = 1;
                        } else if (is_real) {
                            cd->display = (cs->display == CSS_DISP_FLEX) ? BX_DISPLAY_FLEX
                                                                        : BX_DISPLAY_GRID;
                            cd->gap = (cs->gap >= 0) ? cs->gap : 0;
                            cd->justify = css_to_fx_justify(cs->justify);
                            /* grid_cols < 0 is the repeat(auto-fill) marker
                             * (-min_px, spec/css.md 2026-10-09): it MUST survive
                             * to layout_container, which counts tracks itself.
                             * Clamping it to 1 here would silently unmark it. */
                            cd->cols = (cs->display == CSS_DISP_GRID)
                                       ? (cs->grid_cols != 0 ? cs->grid_cols : 1) : 0;
                            if (cs->display == CSS_DISP_GRID) {
                                for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) {
                                    cd->col_w[gk] = cs->grid_col_w[gk];
                                    cd->col_min[gk] = cs->grid_col_min[gk];
                                }
                                cd->rows = (cs->grid_rows > 0) ? cs->grid_rows : 0;
                                for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
                                    cd->row_h[gk] = cs->grid_row_h[gk];
                                cd->grid_flow = (cs->grid_auto_flow != CSS_GF_UNSET)
                                                ? cs->grid_auto_flow : 0;
                                /* grid-template-areas defines the EXPLICIT grid just
                                 * as grid-template-columns/-rows do (CSS Grid 1 7.3):
                                 * a template with more columns than the track list
                                 * creates the missing ones. Taking the larger of the
                                 * two is what makes `grid-template-areas` work on its
                                 * own, which is how it is usually written. */
                                fx_area_map am;
                                if (fx_grid_areas_parse(cs->grid_areas, &am) == FX_OK) {
                                    if (am.cols > cd->cols) cd->cols = am.cols;
                                    if (am.rows > cd->rows) cd->rows = am.rows;
                                }
                            }
                            cd->direction = (cs->flex_direction != CSS_FD_UNSET)
                                            ? cs->flex_direction : 0;
                            cd->wrap = (cs->flex_wrap != CSS_FW_UNSET) ? cs->flex_wrap : 0;
                            cd->row_gap = (cs->row_gap >= 0) ? cs->row_gap : -1;
                            cd->align_items = (cs->align_items != CSS_AK_UNSET)
                                              ? cs->align_items : 0;
                            cd->align_content = (cs->align_content != CSS_AK_UNSET)
                                                ? cs->align_content : 0;
                            cd->justify_items = (cs->justify_items != CSS_AK_UNSET)
                                                ? cs->justify_items : 0;
                        } else {
                            cd->display = BX_DISPLAY_FLEX;
                            cd->gap = row_atoms_space_separated(p, sheet, style_cache)
                                      ? PV_GAP_WORD_SPACE : 0;
                            cd->anon_row = 1;
                            cd->cols = 0;
                            /* This row models an INLINE FORMATTING CONTEXT, and an
                             * inline box that does not fit the current line box opens
                             * a new one (CSS 2.1 9.4.2). A nowrap flex row instead
                             * puts every item on ONE line by definition, so a nav bar
                             * or tag cloud ran off the page sideways. An AUTHOR
                             * display:flex is untouched -- there the absence of
                             * flex-wrap really does mean nowrap. */
                            cd->wrap = CSS_FW_WRAP;
                            cd->justify = (cs->text_align == CSS_ALIGN_CENTER) ? FX_JUSTIFY_CENTER
                                        : (cs->text_align == CSS_ALIGN_RIGHT)  ? FX_JUSTIFY_END
                                                                              : FX_JUSTIFY_START;
                            /* A lone floated container packs to its float side. */
                            int fside = row_lone_float_side(p, sheet, style_cache);
                            if (fside == CSS_FLOAT_RIGHT) cd->justify = FX_JUSTIFY_END;
                            else if (fside == CSS_FLOAT_LEFT) cd->justify = FX_JUSTIFY_START;
                        }
                        if (this_box >= 0 && cd->box_id < 0) {
                            cd->box_id = this_box;
                            cd->box_own = 1;
                        }
                        if (cont != NULL && cont->anc_n < PV_CONT_DEPTH) {
                            int a = cont->anc_n;
                            cont->anc_id[a] = cid_here;
                            cont->anc_item[a] = have_item ? item_el : NULL;
                            /* prev_* hold the flex props of prev_el, the direct child
                             * of this container (p) on the chain -- exactly the item
                             * whose slot the NEXT-inner container occupies. */
                            cont->anc_item_grow[a]   = item_props ? prev_grow       : -1;
                            cont->anc_item_shrink[a] = item_props ? prev_shrink     : -1;
                            cont->anc_item_basis[a]  = item_props ? prev_basis      : CSS_LEN_UNSET;
                            cont->anc_item_order[a]  = item_props ? prev_order      : CSS_LEN_UNSET;
                            cont->anc_item_align[a]  = item_props ? prev_align_self : CSS_AK_UNSET;
                            cont->anc_item_jself[a]  = item_props ? prev_justify_self : CSS_AK_UNSET;
                            cont->anc_item_mauto[a]  = item_props ? prev_mauto      : 0;
                            cont->anc_item_gl[a][0]  = item_props ? prev_gcs : FX_GL_AUTO;
                            cont->anc_item_gl[a][1]  = item_props ? prev_gce : FX_GL_AUTO;
                            cont->anc_item_gl[a][2]  = item_props ? prev_grs : FX_GL_AUTO;
                            cont->anc_item_gl[a][3]  = item_props ? prev_gre : FX_GL_AUTO;
                            /* A cell that is itself a container (it holds a nested table)
                             * sits in its table by its row and column, as grid lines. */
                            int trow, tcol;
                            if (is_table_cont && table_cell_pos(flowreg, p, tcell, &trow, &tcol) &&
                                trow + 2 <= FX_GL_LINE_MAX) {
                                int csp = cell_span_attr(tcell, "colspan", 7, PV_MAX_GRID_COLS);
                                cont->anc_item_gl[a][0] = tcol + 1;
                                cont->anc_item_gl[a][1] = tcol + 1 + ((csp > 1) ? csp : 1);
                                cont->anc_item_gl[a][2] = trow + 1;
                                cont->anc_item_gl[a][3] = trow + 2;
                            }
                            cont->anc_n++;
                        }

                        /* A container with NO box of its own inherits the first box
                         * found FURTHER OUT -- the same "box_pending" rule the run's
                         * own annotation uses. Without it such a container reported
                         * box_id -1, the presentation layer had no boundary to stop
                         * the item box walk at, and it re-opened the wrapper box
                         * inside every item. Applied to every container recorded so
                         * far on this walk (they are all inside this element). */

                        /* The innermost container is also the run's own annotation. */
                        if (!got_cont && cont != NULL) {
                            /* An anonymous inline-block row is aligned by the
                             * text-align its OWN element inherits -- found from here
                             * outward -- never by one declared inside an item (a
                             * <button>'s UA text-align:center). */
                            if (cd->anon_row) {
                                row_align_seek = 1;
                                if (cs->text_align != CSS_ALIGN_UNSET) {
                                    row_align = (int)cs->text_align; row_align_found = 1;
                                }
                            }
                            cont->id = cid_here;
                            cont->display = cd->display;
                            cont->gap = cd->gap;
                            cont->justify = cd->justify;
                            cont->cols = cd->cols;
                            for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
                                cont->col_w[gk] = cd->col_w[gk];
                            cont->direction = cd->direction;
                            cont->wrap = cd->wrap;
                            cont->row_gap = cd->row_gap;
                            cont->align_items = cd->align_items;
                            cont->align_content = cd->align_content;
                            cont->justify_items = cd->justify_items;
                            cont->grid_rows = cd->rows;
                            cont->grid_flow = cd->grid_flow;
                            cont->anon_row = cd->anon_row;
                            /* Stage 3: direction is the CONTAINER's; grow/shrink/basis/
                             * order are the ITEM's (the element one step more inner). */
                            if (is_table_cont) {
                                /* HTML colspan/rowspan are the cell's grid spans. */
                                int csp = cell_span_attr(tcell, "colspan", 7, PV_MAX_GRID_COLS);
                                int rsp = cell_span_attr(tcell, "rowspan", 7, 1000);
                                cont->col_span = (csp > 1) ? csp : 0;
                                cont->row_span = (rsp > 1) ? rsp : 0;
                                cont->item = tcell;
                                /* The cell's own slot: a short row, an empty row or a
                                 * colspan must not let the next row's cells slide into
                                 * the gap, which auto-placement would do. */
                                int trow, tcol;
                                if (table_cell_pos(flowreg, p, tcell, &trow, &tcol)) {
                                    cont->grid_row_start = trow;
                                    cont->grid_col_start = tcol;
                                }
                            } else if (have_prev_el) {
                                cont->grow = prev_grow; cont->shrink = prev_shrink;
                                cont->basis = prev_basis; cont->order = prev_order;
                                cont->align_self = prev_align_self;
                                cont->justify_self = prev_justify_self;
                                cont->mauto = prev_mauto;
                                if (is_real) {
                                    /* Line placement (CSS Grid 1 8.3, spec/grid_areas.md
                                     * 6): resolved against THIS container's explicit
                                     * tracks; an auto-fill count (negative marker) is
                                     * only known at layout, so it passes as unknown. */
                                    int lcol, lcsp, lrow, lrsp;
                                    fx_grid_line_resolve(prev_gcs, prev_gce,
                                                         cd->cols > 0 ? cd->cols : 0,
                                                         &lcol, &lcsp);
                                    fx_grid_line_resolve(prev_grs, prev_gre,
                                                         cd->rows > 0 ? cd->rows : 0,
                                                         &lrow, &lrsp);
                                    cont->col_span = (lcsp > 1) ? lcsp : 0;
                                    cont->row_span = (lrsp > 1) ? lrsp : 0;
                                    /* Named placement (CSS Grid 1 8.4): the item's
                                     * `grid-area: <name>` resolved against THIS
                                     * container's template. Resolved here, on the
                                     * trusted side, so only the numbers cross the IPC
                                     * codec -- the painter never sees a name. A name
                                     * the template does not hold leaves the item on
                                     * auto-placement, exactly as a browser does. */
                                    fx_area_map am;
                                    if (prev_area_name != 0u && cs->grid_areas[0] != '\0' &&
                                        fx_grid_areas_parse(cs->grid_areas, &am) == FX_OK) {
                                        int ar, ac, ars, acs;
                                        if (fx_grid_area_rect(&am, prev_area_name,
                                                              &ar, &ac, &ars, &acs) == FX_OK) {
                                            cont->grid_row_start = ar;
                                            cont->grid_col_start = ac;
                                            cont->col_span = acs;
                                            cont->row_span = ars;
                                        }
                                    }
                                    /* A definite line on an axis overrides that axis. */
                                    if (lcol >= 0) {
                                        cont->grid_col_start = lcol;
                                        cont->col_span = (lcsp > 1) ? lcsp : 0;
                                    }
                                    if (lrow >= 0) {
                                        cont->grid_row_start = lrow;
                                        cont->row_span = (lrsp > 1) ? lrsp : 0;
                                    }
                                }
                                cont->item = prev_el;
                            }
                            if (this_box >= 0) cont->box_id = this_box;
                            else cont->box_pending = 1;
                            got_cont = 1;
                        }
                    }
                }
                if (this_box >= 0 && cont != NULL) {
                    for (int ak = 0; ak < cont->anc_n; ++ak) {
                        int aid = cont->anc_id[ak];
                        if (aid >= 0 && (size_t)aid < reg->count &&
                            reg->def[aid].box_id < 0)
                            reg->def[aid].box_id = this_box;
                    }
                }
            }
            if (is_table_cont) tcell = NULL;
            /* A display:contents element is transparent to box generation: the
             * item of the container above it is ITS child, with that child's own
             * flex/grid properties (Display 3 2.5). */
            if (cs->display != CSS_DISP_CONTENTS) {
                prev_grow = cs->flex_grow; prev_shrink = cs->flex_shrink;
                prev_basis = cs->flex_basis; prev_order = cs->order;
                prev_align_self = cs->align_self;
                prev_justify_self = cs->justify_self;
                prev_mauto = pv_mauto_of(cs);
                prev_gcs = cs->grid_col_start; prev_gce = cs->grid_col_end;
                prev_grs = cs->grid_row_start; prev_gre = cs->grid_row_end;
                prev_area_name = cs->grid_area_name;
                have_prev_el = 1;
                prev_el = p;
            }
        }
        /* NOT stopped at `base`. Inheritance in CSS starts at the ROOT element, and
         * base is the RENDERING root (<body>), one level below it. Breaking here
         * dropped every `html { ... }` declaration -- font-size, color, font-family --
         * and `html{font-size:90%|62.5%|...}` is an ordinary idiom, so the whole page
         * rendered at the wrong text size. Only the document node sits above <html>
         * and it is not an element, so the loop ends immediately after it either way;
         * the walk stays bounded by the DOM depth exactly as before. */
    }
    /* `color:inherit` (or currentColor, its synonym in `color`) with no ancestor
     * that sets a colour inherits the INITIAL colour -- CanvasText, black -- never a
     * UA link colour: `a{color:inherit}` is how every reset strips the link blue. */
    if (!got_color && color_inherits) *fg = 0x000000;

    /* The OUTERMOST founder folds back to -1 when the nearest IS the outermost
     * (spec/float.md §7d.1): a single-level float matched once, so oid == id,
     * and the painter must take the old inline path byte-identically. Only a
     * genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid == cont->float_id) {
        cont->float_oid = -1;
        cont->float_oside = 0;
        cont->float_oml = 0; cont->float_oml_pct = 0;
        cont->float_omr = 0; cont->float_omr_pct = 0;
        cont->float_ow = 0; cont->float_ow_pct = 0; cont->float_obox = -1;
    }

    /* The walk ended with relative font-sizes and no absolute anchor: the product
     * stays RELATIVE to the block's user-agent size, which is exactly right for an
     * inline inside a heading (`<h1>big <span style="font-size:.5em">small</span>`). */
    if (!got_fs && fs_rel_any) {
        *font_scale = round_pct(100.0 * fs_rel);
        *font_abs = heading_fs_own;
    }
    ext->size_from_medium = !got_fs;

    *bold = got_css_bold ? css_bold : tag_bold;
    *italic = got_css_italic ? css_italic : tag_italic;

    /* text-align INHERITS, so the anonymous inline-block row's own element rarely
     * declares it -- a `body{text-align:center}` page centres its buttons through
     * inheritance. The resolved value is only known now that the walk has finished,
     * so the row adopts it here. A real flex container keeps its justify-content. */
    if (cont != NULL && cont->anon_row && cont->justify == FX_JUSTIFY_START) {
        if (row_align == CSS_ALIGN_CENTER)     cont->justify = FX_JUSTIFY_CENTER;
        else if (row_align == CSS_ALIGN_RIGHT) cont->justify = FX_JUSTIFY_END;
        /* The DESCRIPTOR must learn it too: the presentation layer lays a container
         * out from the table, so leaving the inherited alignment only on the run
         * annotation put every centred call-to-action button back on the left. */
        if (reg != NULL && cont->id >= 0 && (size_t)cont->id < reg->count)
            reg->def[cont->id].justify = cont->justify;
    }
    if (box != NULL)
        box->block_node = (reg != NULL) ? pv_node_map_id(reg->nodes, *block) : DOM_NODE_NONE;
}

/* Serialises an element subtree (the element itself included) into a fresh
 * NUL-terminated buffer. Two passes -- one to measure, one to fill -- so nothing
 * grows by realloc and nothing is over-allocated.
 *
 * The V-003 chained-block rule targets collectors with NO protocol bound; this one
 * has one: svg_render refuses anything past SV_MAX_INPUT, so a document that
 * serialises larger is rejected here instead of being copied first. Returns NULL on
 * OOM, on serialisation failure, or past the bound (all fail closed: no run is
 * emitted, and the page renders without that graphic). */
static lxb_status_t sz_count(const lxb_char_t *data, size_t len, void *ctx) {
    (void)data;
    size_t *total = (size_t *)ctx;
    if (*total > SV_MAX_INPUT) return LXB_STATUS_ERROR;
    *total += len;
    return LXB_STATUS_OK;
}

typedef struct sz_fill {
    char  *buf;
    size_t cap;
    size_t pos;
} sz_fill;

static lxb_status_t sz_write(const lxb_char_t *data, size_t len, void *ctx) {
    sz_fill *f = (sz_fill *)ctx;
    if (len > f->cap - f->pos) return LXB_STATUS_ERROR;
    memcpy(f->buf + f->pos, data, len);
    f->pos += len;
    return LXB_STATUS_OK;
}

static char *serialize_subtree(const lxb_dom_node_t *n, size_t *out_len) {
    if (out_len != NULL) *out_len = 0;
    size_t total = 0;
    if (lxb_html_serialize_tree_cb((lxb_dom_node_t *)n, sz_count, &total) != LXB_STATUS_OK)
        return NULL;
    if (total == 0 || total > SV_MAX_INPUT) return NULL;
    char *buf = (char *)calloc(1, total + 1u);
    if (buf == NULL) return NULL;
    sz_fill f = { buf, total, 0 };
    if (lxb_html_serialize_tree_cb((lxb_dom_node_t *)n, sz_write, &f) != LXB_STATUS_OK) {
        free(buf);
        return NULL;
    }
    buf[f.pos] = '\0';
    if (out_len != NULL) *out_len = f.pos;
    return buf;
}

/* Collapses ASCII whitespace runs to a single space into a fresh buffer. */
static char *collapse_ws(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *out = (char *)malloc(n + 1);
    if (out == NULL) return NULL;
    size_t o = 0;
    int prev_ws = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        int ws = (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f');
        if (ws) {
            if (!prev_ws) out[o++] = ' ';
            prev_ws = 1;
        } else {
            out[o++] = (char)c;
            prev_ws = 0;
        }
    }
    out[o] = '\0';
    return out;
}

/* Parses the leading non-negative integer of an HTML length attribute value
 * (e.g. "640", "640px", "50%"). Returns the value clamped to a sane bound, or -1
 * if the value is absent, empty, or does not start with a digit. */
/* An <iframe> the confined worker marked live (data-fzf: only the trusted-host frame shim sets it,
 * spec/frame_broker.md section 5) is a replaced element painted from the frame's own document. */
#define PV_FRAME_DEF_W 300
#define PV_FRAME_DEF_H 150
#define PV_FRAME_URL_MAX 2048   /* FBK_URL_MAX: a longer src never opened a frame */

static int pv_frame_marked(const lxb_dom_node_t *n) {
    if (n == NULL || n->local_name != LXB_TAG_IFRAME) return 0;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    size_t fl = 0, sl = 0;
    const lxb_char_t *f = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"data-fzf", 8, &fl);
    const lxb_char_t *src = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
    return f != NULL && fl > 0 && src != NULL && sl > 0;
}

static int parse_dim(const lxb_char_t *s, size_t len) {
    if (s == NULL || len == 0) return -1;
    size_t i = 0;
    while (i < len && (s[i] == ' ' || s[i] == '\t')) ++i;
    if (i >= len || s[i] < '0' || s[i] > '9') return -1;
    long v = 0;
    for (; i < len && s[i] >= '0' && s[i] <= '9'; ++i) {
        v = v * 10 + (s[i] - '0');
        if (v > PV_MAX_DIM) { v = PV_MAX_DIM; break; }
    }
    /* `width="30%"` is a percentage of the containing block (HTML 2.4.4.5), never 30 px. */
    while (i < len && ((s[i] >= '0' && s[i] <= '9') || s[i] == '.')) ++i;
    if (i < len && s[i] == '%') return -1;
    return (int)v;
}

/* Selects the best srcset candidate for a given viewport width. Returns the
 * URL span via *out / *out_len. Uses the "smallest image >= slot_width" strategy:
 * pick the first candidate whose width descriptor is >= slot_width, or fall
 * back to the largest image if none qualifies. Falls back to first candidate
 * when no width descriptors are present (density-only or bare URLs). */
static void srcset_best_url(const lxb_char_t *srcset, size_t len,
                            int slot_width,
                            const char **out, size_t *out_len) {
    *out = NULL; *out_len = 0;
    if (srcset == NULL || len == 0) return;

    /* Collect all candidates: each is a pair of (url_start, url_len). */
    enum { MAX_CANDS = 16 };
    size_t ustart[MAX_CANDS], ulen[MAX_CANDS];
    int    uwidth[MAX_CANDS]; /* 0 = no width descriptor */
    int    nc = 0;

    size_t i = 0;
    while (i < len && nc < MAX_CANDS) {
        /* Skip leading whitespace and commas. */
        while (i < len && (srcset[i] == ' ' || srcset[i] == '\t'
                         || srcset[i] == ',' || srcset[i] == '\n'
                         || srcset[i] == '\r')) ++i;
        if (i >= len) break;

        /* Check for data: URL (comma is NOT a separator inside data:). */
        int is_data = (len - i >= 5 && srcset[i] == 'd');
        if (is_data) {
            if ((srcset[i+1]|32) != 'a' || (srcset[i+2]|32) != 't'
             || (srcset[i+3]|32) != 'a' || srcset[i+4] != ':')
                is_data = 0;
        }

        /* Scan to the end of this candidate: whitespace+comma for normal URLs,
         * whitespace (not comma) for data: URLs. */
        size_t start = i;
        while (i < len) {
            lxb_char_t c = srcset[i];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') break;
            if (!is_data && c == ',') break;
            ++i;
        }
        size_t end = i;

        /* Skip whitespace trailing the URL to check for descriptor. */
        size_t desc_start = end;
        while (desc_start < len && (srcset[desc_start] == ' '
               || srcset[desc_start] == '\t')) ++desc_start;
        size_t desc_end = desc_start;
        while (desc_end < len && srcset[desc_end] != ' '
               && srcset[desc_end] != '\t' && srcset[desc_end] != ','
               && srcset[desc_end] != '\n' && srcset[desc_end] != '\r')
            ++desc_end;

        int w = 0;
        /* Check for width descriptor (e.g. "400w"). */
        if (desc_end > desc_start && srcset[desc_end - 1] == 'w') {
            for (size_t j = desc_start; j < desc_end - 1; ++j) {
                if (srcset[j] >= '0' && srcset[j] <= '9')
                    w = w * 10 + (srcset[j] - '0');
                else { w = 0; break; }
            }
        }

        if (end > start) {
            ustart[nc] = start;
            ulen[nc] = end - start;
            uwidth[nc] = w;
            nc++;
        }
    }

    if (nc == 0) return;

    /* Select best candidate: smallest >= slot_width, else largest. */
    int best = -1;
    int best_w = 0;
    for (int ci = 0; ci < nc; ++ci) {
        if (uwidth[ci] <= 0) continue; /* skip density-only */
        if (slot_width > 0 && uwidth[ci] >= slot_width) {
            if (best < 0 || uwidth[ci] < best_w) {
                best = ci;
                best_w = uwidth[ci];
            }
        } else if (best < 0 || uwidth[ci] > best_w) {
            best = ci;
            best_w = uwidth[ci];
        }
    }
    /* Fall back to first candidate if no width descriptor matched. */
    if (best < 0) best = 0;

    *out = (const char *)(srcset + ustart[best]);
    *out_len = ulen[best];
}

/* Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns
 * the effective slot width in px for the given viewport width. Falls back
 * to 100vw (full viewport) on parse failure — matching browser behavior. */
static int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int viewport_w) {
    if (sizes == NULL || slen == 0 || viewport_w <= 0) return viewport_w;
    /* v1: only handle the simple case "100vw" (no media conditions).
     * Full media-query evaluation is deferred. */
    size_t i = 0;
    /* Skip to the last segment (after the last comma) — the default. */
    int last_val = viewport_w;
    while (i < slen) {
        /* Advance to next segment. */
        size_t seg_start = i;
        while (i < slen && sizes[i] != ',') ++i;
        size_t seg_end = i;
        if (i < slen) ++i; /* skip comma */

        /* Find the length value in the segment. */
        size_t j = seg_start;
        while (j < seg_end && (sizes[j] == ' ' || sizes[j] == '\t')) ++j;
        int has_condition = 0;
        /* Check if segment starts with '(' — simple media condition detection. */
        if (j < seg_end && sizes[j] == '(') has_condition = 1;

        if (!has_condition) {
            /* This is the default value (no condition). */
            size_t k = j;
            int val = 0;
            while (k < seg_end) {
                if (sizes[k] >= '0' && sizes[k] <= '9')
                    val = val * 10 + (sizes[k] - '0');
                else if ((sizes[k]|32) == 'v' && k + 1 < seg_end
                         && (sizes[k+1]|32) == 'w') {
                    val = viewport_w * val / 100;
                    break;
                } else if (sizes[k] == 'p' && k + 1 < seg_end && sizes[k+1] == 'x')
                    break;
                ++k;
            }
            last_val = (val > 0) ? val : viewport_w;
        }
    }
    return (last_val > 0) ? last_val : viewport_w;
}

/* First candidate URL from a srcset attribute value — legacy fallback used
 * when no viewport-based best-candidate selection is needed (e.g. in contexts
 * where slot width is unknown). Kept for callers that do not have access to
 * viewport dimensions (data: inline detection, <picture> <source> scanning). */
static void srcset_first_url(const lxb_char_t *srcset, size_t len,
                             const char **out, size_t *out_len) {
    *out = NULL;
    *out_len = 0;
    if (srcset == NULL) return;

    size_t i = 0;
    while (i < len && (srcset[i] == ' ' || srcset[i] == '\t' || srcset[i] == '\n'
                     || srcset[i] == '\r' || srcset[i] == ',')) ++i;
    if (i >= len) return;

    int is_data = (len - i >= 5)
        && (srcset[i]   == 'd' || srcset[i]   == 'D')
        && (srcset[i+1] == 'a' || srcset[i+1] == 'A')
        && (srcset[i+2] == 't' || srcset[i+2] == 'T')
        && (srcset[i+3] == 'a' || srcset[i+3] == 'A')
        && srcset[i+4]  == ':';

    size_t start = i;
    while (i < len) {
        lxb_char_t c = srcset[i];
        int is_ws = (c == ' ' || c == '\t' || c == '\n' || c == '\r');
        if (is_ws || (!is_data && c == ',')) break;
        ++i;
    }
    if (i > start) {
        *out = (const char *)(srcset + start);
        *out_len = i - start;
    }
}

static lxb_dom_node_t *find_body(lxb_dom_node_t *root) {
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(n) == LXB_TAG_BODY) return n;
    }
    return NULL;
}

/* The document's <html> and <body> elements (either may be NULL): the roots a
 * custom-property rule must match to feed the page-global var() table. */
typedef struct pv_root_els {
    lxb_dom_element_t *el[2];
} pv_root_els;

static pv_root_els find_root_els(lxb_dom_node_t *root) {
    pv_root_els r = { { NULL, NULL } };
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if (t == LXB_TAG_HTML && r.el[0] == NULL) r.el[0] = lxb_dom_interface_element(n);
        if (t == LXB_TAG_BODY) { r.el[1] = lxb_dom_interface_element(n); break; }
    }
    return r;
}

/* css_media.scope_match: answered by cch_element_matches, the same matcher the
 * cascade and querySelector use, so an attribute-scoped palette
 * (`[data-color-mode=dark][data-dark-theme=dark]`) applies iff the real root
 * carries those attributes (spec/css.md, "Root matcher"). */
static int root_els_match(void *ctx, const css_sel *sel) {
    const pv_root_els *r = (const pv_root_els *)ctx;
    for (int k = 0; k < 2; ++k)
        if (r->el[k] != NULL && cch_element_matches(r->el[k], sel)) return 1;
    return 0;
}

/* Space-joined class attributes of the document's <html> and <body> elements: the
 * root scope css_parse_scoped gates custom-property collection with (a theme
 * palette keyed by `.theme-x` applies only when the class is really there).
 * Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply means class-scoped rules are skipped, fail-safe. */
static char *collect_root_scope(lxb_dom_node_t *root) {
    const lxb_char_t *cls[2] = { NULL, NULL };
    size_t clen[2] = { 0, 0 };
    int slot = 0;
    for (lxb_dom_node_t *n = root; n != NULL && slot < 2; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if (t != LXB_TAG_HTML && t != LXB_TAG_BODY) continue;
        cls[slot] = lxb_dom_element_get_attribute(lxb_dom_interface_element(n),
                                                  (const lxb_char_t *)"class", 5,
                                                  &clen[slot]);
        if (cls[slot] != NULL && clen[slot] > 0) ++slot;
        if (t == LXB_TAG_BODY) break;
    }
    if (clen[0] > SIZE_MAX - clen[1]) return NULL;
    size_t total = clen[0] + clen[1];
    if (total == 0 || total > SIZE_MAX - 2) return NULL;
    char *scope = (char *)malloc(total + 2);
    if (scope == NULL) return NULL;
    size_t o = 0;
    for (int k = 0; k < 2; ++k) {
        if (cls[k] == NULL || clen[k] == 0) continue;
        if (o > 0) scope[o++] = ' ';
        memcpy(scope + o, cls[k], clen[k]);
        o += clen[k];
    }
    scope[o] = '\0';
    return scope;
}

static char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,
                              size_t extern_len, size_t *outlen);

/* The page's parsed sheet: collects the CSS text and every other parse input and asks
 * the sheet cache for it (cache == NULL parses afresh). The cache replays root_els_match
 * against the live roots to decide a hit, so a class or attribute a script flips on
 * <html>/<body> (a theme switch) re-parses on its own. NULL on OOM of the handle; the caller treats that as "no author CSS". */
static shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,
                                     size_t extern_len, int prefers_dark, int viewport_w,
                                     shc_cache *cache) {
    size_t style_len = 0;
    char *style_text = collect_page_css(root, extern_css, extern_len, &style_len);
    /* @media gated against the user's color scheme (auto dark mode) and the render
     * viewport width, so a responsive page selects the same breakpoint Firefox does
     * at the paint width (0 => the normalized CSS_MEDIA_DEFAULT_WIDTH desktop). Only
     * the width query sees this; viewport UNITS still resolve against the normalized
     * desktop (no real geometry leaks into lengths). The live <html>/<body> class
     * list scopes custom-property collection, so a theme palette keyed by a class the
     * page actually carries applies and an inactive one never clobbers it. */
    int media_w = (viewport_w > 0) ? viewport_w : CSS_MEDIA_DEFAULT_WIDTH;
    pv_root_els roots = find_root_els(root);
    css_media media = { prefers_dark ? 1 : 0, 0, media_w, root_els_match, &roots };
    char *root_scope = collect_root_scope(root);
    shc_key key = { style_text, (style_text != NULL) ? style_len : 0, &media, root_scope };
    shc_stats before, after;
    shc_stats_get(cache, &before);
    struct timespec pt0, pt1;
    clock_gettime(CLOCK_MONOTONIC, &pt0);
    shc_sheet *sh = shc_acquire(cache, &key);
    clock_gettime(CLOCK_MONOTONIC, &pt1);
    if (getenv("FREEDOM_JS_PROFILE") != NULL) {
        shc_stats_get(cache, &after);
        fprintf(stderr, "pv-profile css-parse %.1f ms (%zu bytes)%s\n",
                (double)(pt1.tv_sec - pt0.tv_sec) * 1e3
                    + (double)(pt1.tv_nsec - pt0.tv_nsec) / 1e6,
                style_len, (after.hits != before.hits) ? " cached"
                    : (after.bypasses != before.bypasses) ? " not-retained" : "");
    }
    free(root_scope);
    free(style_text);
    return sh;
}

/* --- form controls --- */

/* One <form> seen in document order: its grouping id is its index. action is an
 * owned NUL-terminated copy of the raw action attribute (or NULL); method is GET
 * unless method="post". */
typedef struct form_rec {
    const lxb_dom_node_t *node;
    char                 *action;
    int                   method;
} form_rec;

typedef struct form_table {
    form_rec *recs;
    size_t    count, cap;
} form_table;

static void forms_free(form_table *ft) {
    for (size_t i = 0; i < ft->count; ++i) free(ft->recs[i].action);
    free(ft->recs);
    ft->recs = NULL; ft->count = ft->cap = 0;
}

/* Case-insensitive ASCII equality of a NUL-terminated string against a literal. */
static int ascii_ieq(const char *s, const char *lit) {
    if (s == NULL) return 0;
    for (;; ++s, ++lit) {
        int a = (unsigned char)*s, b = (unsigned char)*lit;
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (a != b) return 0;
        if (a == '\0') return 1;
    }
}

/* Owned NUL-terminated copy of an attribute value, or NULL when the attribute is
 * absent. A present-but-empty attribute yields a "" string (distinguishable). */
static char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen) {
    size_t L = 0;
    const lxb_char_t *v =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)name, namelen, &L);
    if (v == NULL) return NULL;
    return dup_n((const char *)v, L);
}

/* Records a <form> element. Returns 0, or -1 on OOM. */
static int forms_add(form_table *ft, const lxb_dom_node_t *node) {
    if (ft->count == ft->cap) {
        size_t nc = ft->cap ? ft->cap * 2 : 8;
        form_rec *g = (form_rec *)realloc(ft->recs, nc * sizeof *g);
        if (g == NULL) return -1;
        ft->recs = g; ft->cap = nc;
    }
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node);
    char *method = attr_dup(el, "method", 6);
    int m = ascii_ieq(method, "post") ? PV_METHOD_POST : PV_METHOD_GET;
    free(method);

    form_rec *r = &ft->recs[ft->count++];
    r->node = node;
    r->action = attr_dup(el, "action", 6); /* may be NULL (submit to current doc) */
    r->method = m;
    return 0;
}

/* Index of the nearest enclosing recorded form, or -1 when the control has none. */
static int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_node_t *base) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(p) == LXB_TAG_FORM) {
            for (size_t i = 0; i < ft->count; ++i)
                if (ft->recs[i].node == p) return (int)i;
        }
        if (p == base) break;
    }
    return -1;
}

/* Nonzero if a descendant text node sits under a non-rendered element (a <style>
 * or <script> nested in the collected subtree -- with run_js the parser keeps
 * <script> nodes in the tree, so a flattened cell or a <button> label would
 * otherwise paint raw CSS/JS source as content, as google.com's markup showed). */
static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL && p != el; p = p->parent) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(p);
        if (t == LXB_TAG_SCRIPT || t == LXB_TAG_STYLE
            || t == LXB_TAG_HEAD || t == LXB_TAG_TITLE) return 1;
    }
    return 0;
}

/* Concatenates the descendant text of el into an owned NUL-terminated string (the
 * value of a <textarea> / the label of a <button> / a flattened table cell),
 * skipping text under non-rendered descendants. Never NULL on success. */
static char *collect_text(const lxb_dom_node_t *el) {
    size_t cap = 0, len = 0;
    char *buf = NULL;
    for (lxb_dom_node_t *n = el->first_child; n != NULL; n = node_next(n, el)) {
        if (n->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        if (under_unrendered(n, el)) continue;
        lxb_dom_text_t *txt = lxb_dom_interface_text(n);
        const char *raw = (const char *)txt->char_data.data.data;
        size_t rl = txt->char_data.data.length;
        if (raw == NULL || rl == 0) continue;
        if (len + rl + 1 > cap) {
            size_t nc = (len + rl + 1) * 2;
            char *g = (char *)realloc(buf, nc);
            if (g == NULL) { free(buf); return NULL; }
            buf = g; cap = nc;
        }
        memcpy(buf + len, raw, rl);
        len += rl;
    }
    if (buf == NULL) return dup_n("", 0);
    buf[len] = '\0';
    return buf;
}

static pv_input_type classify_input(const char *type) {
    if (type == NULL) return PV_IN_TEXT; /* default input type is text */
    if (ascii_ieq(type, "hidden"))   return PV_IN_HIDDEN;
    if (ascii_ieq(type, "password")) return PV_IN_PASSWORD;
    if (ascii_ieq(type, "submit"))   return PV_IN_SUBMIT;
    if (ascii_ieq(type, "image"))    return PV_IN_SUBMIT; /* image button submits */
    if (ascii_ieq(type, "button"))   return PV_IN_BUTTON;
    if (ascii_ieq(type, "reset"))    return PV_IN_BUTTON;
    if (ascii_ieq(type, "checkbox")) return PV_IN_CHECKBOX;
    if (ascii_ieq(type, "radio"))    return PV_IN_RADIO;
    if (ascii_ieq(type, "range"))    return PV_IN_RANGE;
    return PV_IN_TEXT;
}

/* Fills owned label/name/value for a control element and its classified type,
 * plus the checked state (-1, 0, 1) and the pipe-separated options string for
 * <select>. Returns 0, or -1 on OOM (caller frees whatever is non-NULL). */
static int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag,
                            const lxb_dom_node_t *node, pv_input_type *out_type,
                            char **out_label, char **out_name, char **out_value,
                            int *out_checked, char **out_select_opts) {
    *out_label = NULL; *out_name = NULL; *out_value = NULL;
    *out_checked = -1; *out_select_opts = NULL;
    *out_type = PV_IN_TEXT;

    if (tag == LXB_TAG_SELECT) {
        *out_type = PV_IN_SELECT;
        *out_name = attr_dup(el, "name", 4);
        /* Build pipe-separated "value||label||value||label" from <option> children */
        size_t opts_cap = 256, opts_len = 0;
        char *opts = (char *)malloc(opts_cap);
        if (opts == NULL) return -1;
        opts[0] = '\0';
        /* The displayed value of a closed select is the label of its selected
         * option: the LAST <option selected> in tree order, or -- with none --
         * the FIRST option. Captured while the option list is walked below. */
        char *first_label = NULL, *selected_label = NULL;
        for (lxb_dom_node_t *ch = node->first_child; ch != NULL; ch = ch->next) {
            if (ch->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(ch) != LXB_TAG_OPTION)
                continue;
            lxb_dom_element_t *opt_el = lxb_dom_interface_element(ch);
            /* value attribute, or the option's text content */
            size_t vl = 0;
            const lxb_char_t *vattr =
                lxb_dom_element_get_attribute(opt_el, (const lxb_char_t *)"value", 5, &vl);
            char *opt_val = NULL;
            if (vattr != NULL && vl > 0) {
                opt_val = dup_n((const char *)vattr, vl);
            } else {
                opt_val = collect_text(ch);
            }
            if (opt_val == NULL) continue;
            char *opt_label = collect_text(ch);
            if (opt_label == NULL) { free(opt_val); continue; }
            if (first_label == NULL)
                first_label = dup_n(opt_label, strlen(opt_label));
            /* `selected` is a boolean attribute (present, no value), so presence
             * -- not a non-NULL value -- is what marks the option selected. */
            if (lxb_dom_element_has_attribute(
                    opt_el, (const lxb_char_t *)"selected", 8)) {
                free(selected_label);
                selected_label = dup_n(opt_label, strlen(opt_label));
            }
            size_t need = strlen(opt_val) + 2 + strlen(opt_label) + 2;
            if (opts_len + need >= opts_cap) {
                size_t ncap = opts_cap * 2;
                if (ncap < opts_len + need + 1) ncap = opts_len + need + 1;
                char *g = (char *)realloc(opts, ncap);
                if (g == NULL) { free(opt_val); free(opt_label); break; }
                opts = g; opts_cap = ncap;
            }
            size_t space = opts_cap - opts_len;
            if (space == 0) { free(opt_val); free(opt_label); continue; }
            int r = snprintf(opts + opts_len, space, "%s||%s||", opt_val, opt_label);
            if (r < 0 || (size_t)r >= space) { free(opt_val); free(opt_label); continue; }
            opts_len += (size_t)r;
            free(opt_val); free(opt_label);
        }
        /* Remove trailing || if present */
        if (opts_len >= 2 && memcmp(opts + opts_len - 2, "||", 2) == 0) {
            opts_len -= 2;
            opts[opts_len] = '\0';
        }
        *out_select_opts = opts;
        *out_label = dup_n("", 0);
        char *ph = attr_dup(el, "placeholder", 11);
        if (ph != NULL) { free(*out_label); *out_label = ph; }
        /* Display value = selected option's label (last selected, else first),
         * collapsed like all recolected text. Never the whole list concatenated. */
        char *chosen = (selected_label != NULL) ? selected_label : first_label;
        if (chosen != NULL) {
            char *collapsed = collapse_ws(chosen, strlen(chosen));
            *out_value = (collapsed != NULL) ? collapsed
                                             : dup_n(chosen, strlen(chosen));
        } else {
            *out_value = dup_n("", 0);
        }
        free(first_label);
        free(selected_label);
        if (*out_label == NULL || *out_value == NULL) return -1;
        return 0;
    }

    if (tag == LXB_TAG_TEXTAREA) {
        *out_type = PV_IN_TEXTAREA;
        *out_name = attr_dup(el, "name", 4);
        *out_value = collect_text(node);
        char *ph = attr_dup(el, "placeholder", 11);
        *out_label = (ph != NULL) ? ph : dup_n("", 0);
        if (*out_value == NULL || *out_label == NULL) return -1;
        return 0;
    }

    if (tag == LXB_TAG_BUTTON) {
        /* The button's face is its own content box (HTML Rendering 15.5.3), walked
         * like any element: no label is collected and none is invented. Only a
         * submit button gets a run -- the invisible proxy that lets a click inside
         * its box submit the form; button/reset are inert without JS. */
        char *type = attr_dup(el, "type", 4);
        *out_type = (ascii_ieq(type, "button") || ascii_ieq(type, "reset"))
                    ? PV_IN_BUTTON : PV_IN_SUBMIT_BOX; /* default type is submit */
        free(type);
        *out_name = attr_dup(el, "name", 4);
        *out_value = attr_dup(el, "value", 5);
        *out_label = dup_n("", 0);
        if (*out_label == NULL) return -1;
        return 0;
    }

    /* <input> */
    char *type = attr_dup(el, "type", 4);
    *out_type = classify_input(type);
    free(type);
    *out_name = attr_dup(el, "name", 4);
    *out_value = attr_dup(el, "value", 5);
    /* checked attribute for checkbox/radio */
    if (*out_type == PV_IN_CHECKBOX || *out_type == PV_IN_RADIO) {
        /* A boolean attribute has no value, and get_attribute returns NULL for that:
         * presence is the question (HTML 2.4.2), so ask for presence. */
        *out_checked = lxb_dom_element_has_attribute(el, (const lxb_char_t *)"checked", 7) ? 1 : 0;
    }
    if (*out_type == PV_IN_RANGE) {
        /* Encode "min,max" as the label for the painter */
        size_t minl = 0, maxl = 0;
        const lxb_char_t *minattr = lxb_dom_element_get_attribute(el,
            (const lxb_char_t *)"min", 3, &minl);
        const lxb_char_t *maxattr = lxb_dom_element_get_attribute(el,
            (const lxb_char_t *)"max", 3, &maxl);
        char meta[64];
        int nw = snprintf(meta, sizeof meta, "%s,%s",
            (minattr && minl > 0) ? (const char *)minattr : "0",
            (maxattr && maxl > 0) ? (const char *)maxattr : "100");
        (void)nw;
        *out_label = dup_n(meta, strlen(meta));
    } else if (*out_type == PV_IN_SUBMIT || *out_type == PV_IN_BUTTON) {
        const char *def = (*out_type == PV_IN_SUBMIT) ? "Submit" : "Button";
        const char *lab = (*out_value != NULL && (*out_value)[0] != '\0') ? *out_value : def;
        *out_label = dup_n(lab, strlen(lab));
    } else {
        char *ph = attr_dup(el, "placeholder", 11);
        *out_label = (ph != NULL) ? ph : dup_n("", 0);
    }
    if (*out_label == NULL) return -1;
    return 0;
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
static void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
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
    if (ordered && li != NULL) snprintf(out, cap, "%d. ", ord);
    else                       snprintf(out, cap, "\xE2\x80\xA2 ");
}

/* The style context the table machinery needs to answer "what role does this element
 * play", plus its one-entry memos.
 *
 * sheet/cache ride here rather than as two more parameters on nine helpers: the
 * table role of an element is its computed `display` (CSS 2.1 17.2), so resolving it
 * needs the cascade, and the memo cache is what keeps that from being quadratic. */
typedef struct pv_flow_reg {
    const css_sheet      *sheet;
    pv_style_cache       *cache;
    /* One-entry memo of the last cell classified (cell_kind): the text nodes of a
     * cell arrive consecutively, and each asked for a scan of the whole cell. */
    const lxb_dom_node_t *kind_cell;
    unsigned char         kind;
    /* table_cell_pos index: a table's rows are numbered ONCE (row -> ordinal, table ->
     * row count) and each cell's slot is remembered (cell -> row * PV_MAX_GRID_COLS + col).
     * Every run of a cell asks, and an outer and an inner table alternate, so a memo of
     * "the last row" rescanned the table per run. NULL (or OOM) = recomputed by scan. */
    pv_ptrmap            *pos;
} pv_flow_reg;

/* The table role of an element: its computed `display` when that names one, else the
 * role the HTML user-agent sheet gives its tag. Both halves live in box_style, so
 * the user-agent sheet is not restated here -- this only supplies the two inputs.
 *
 * With fr == NULL (or no sheet) the author display is unknown and the tag alone
 * answers, which is exactly the pre-CSS behaviour: <table>/<tr>/<td> still work. */
static bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr) {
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

/* Nearest ancestor of n (up to base) that is a table box, or NULL. */
static const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                                           const pv_flow_reg *fr) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (node_table_role(p, fr) == BX_TROLE_TABLE) return p;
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
static const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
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
static int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr) {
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
static int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr) {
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

/* A colspan/rowspan attribute of a cell as an int in [2, max], or 0. */
static int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
                          long max) {
    size_t len = 0;
    const lxb_char_t *val = lxb_dom_element_get_attribute(
        lxb_dom_interface_element((lxb_dom_node_t *)cell),
        (const lxb_char_t *)name, name_len, &len);
    if (val == NULL || len == 0) return 0;
    long sv = strtol((const char *)val, NULL, 10);
    return (sv > 1 && sv <= max) ? (int)sv : 0;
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

/* The 0-based (row, column) a cell occupies in its table: the row's ordinal among the
 * table's rows and the sum of the colspans of the cells before it in that row. rowspan does
 * not shift later rows (spec/table_layout.md, out of scope). Returns 0 with both outputs
 * untouched when the cell has no row of this table above it. */
static int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table,
                          const lxb_dom_node_t *cell, int *row, int *col) {
    if (fr == NULL || table == NULL || cell == NULL) return 0;
    int v = 0;
    if (fr->pos != NULL && pv_ptrmap_get(fr->pos, cell, &v) && v >= 0) {
        *row = v / PV_MAX_GRID_COLS; *col = v % PV_MAX_GRID_COLS;
        return 1;
    }
    const lxb_dom_node_t *rown = cell->parent;
    if (rown == NULL || node_table_role(rown, fr) != BX_TROLE_ROW) return 0;
    int idx = -1;
    if (fr->pos != NULL) {
        if (!pv_ptrmap_get(fr->pos, table, &v)) {
            int i = 0;
            for (const lxb_dom_node_t *r = table_next_row(table, NULL, fr); r != NULL;
                 r = table_next_row(table, r, fr), ++i)
                pv_ptrmap_put(fr->pos, r, i);
            pv_ptrmap_put(fr->pos, table, i);
        }
        if (pv_ptrmap_get(fr->pos, rown, &v)) idx = v;
    }
    if (idx < 0) {                       /* no index (OOM): find the row by scanning */
        int i = 0;
        for (const lxb_dom_node_t *r = table_next_row(table, NULL, fr); r != NULL;
             r = table_next_row(table, r, fr), ++i)
            if (r == rown) { idx = i; break; }
    }
    if (idx < 0) return 0;
    int c = 0;
    for (const lxb_dom_node_t *k = rown->first_child; k != NULL && k != cell; k = k->next) {
        if (node_table_role(k, fr) != BX_TROLE_CELL) continue;
        int sp = cell_span_attr(k, "colspan", 7, PV_MAX_GRID_COLS);
        c += (sp > 1) ? sp : 1;
        if (c >= PV_MAX_GRID_COLS) { c = PV_MAX_GRID_COLS - 1; break; }
    }
    if (fr->pos != NULL && idx < INT_MAX / PV_MAX_GRID_COLS)
        pv_ptrmap_put(fr->pos, cell, idx * PV_MAX_GRID_COLS + c);
    *row = idx; *col = c;
    return 1;
}

/* Nonzero when flattening the cell to one text run would lose structure: it holds a
 * line break, a replaced element or control, a block, or text beside its one link
 * (the collected run would make the whole cell the link). Bounded by the subtree. */
static int cell_is_rich(const lxb_dom_node_t *cell) {
    for (lxb_dom_node_t *k = cell->first_child; k != NULL; k = node_next(k, cell)) {
        if (k->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(k);
        switch (t) {
            case LXB_TAG_BR: case LXB_TAG_IMG: case LXB_TAG_SVG: case LXB_TAG_PICTURE:
            case LXB_TAG_VIDEO: case LXB_TAG_CANVAS: case LXB_TAG_INPUT:
            case LXB_TAG_BUTTON: case LXB_TAG_SELECT: case LXB_TAG_TEXTAREA:
                return 1;
            default:
                break;
        }
        if (is_block_tag(t)) return 1;
        if (t == LXB_TAG_A) {
            size_t hl = 0;
            const lxb_char_t *h = lxb_dom_element_get_attribute(
                lxb_dom_interface_element(k), (const lxb_char_t *)"href", 4, &hl);
            if (h != NULL && hl > 0) return 1;
        }
    }
    return 0;
}

#define PV_CELL_NESTED 1u   /* holds a nested table: a structural container */
#define PV_CELL_RICH   2u   /* holds structure a single collected run would lose */

/* What kind of cell this is, scanned once per cell rather than once per text node. */
static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell) {
    if (fr->kind_cell == cell) return fr->kind;
    unsigned k = cell_has_nested_table(cell, fr) ? PV_CELL_NESTED : 0u;
    if (k == 0u && cell_is_rich(cell)) k = PV_CELL_RICH;
    fr->kind_cell = cell;
    fr->kind = (unsigned char)k;
    return k;
}

static int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                             pv_flow_reg *fr) {
    if (fr == NULL || cell == NULL || cell_kind(fr, cell) == 0u) return 0;
    return nearest_table(cell, base, fr) != NULL;
}

/* Nonzero if n's NEAREST <td>/<th> ancestor (up to base) is a COLLECTED leaf cell:
 * its text was already emitted as one collected cell run, so the normal walk must
 * not re-emit it. A container cell (one wrapping a nested table) and a rich cell (links,
 * controls, blocks: walked as a grid item) do NOT suppress their content. */
static int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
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

/* Grid column count of a table: the maximum number of logical columns across all its
 * rows, computed by summing each cell's colspan attribute (default 1), clamped to
 * [1, PV_MAX_GRID_COLS]. */
static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr);

/* Memoised per table: every run of every rich cell asks, and the scan is the whole table.
 * The key is the table node offset by one byte, so it cannot collide with the node keys
 * table_cell_pos stores in the same map. */
static int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr) {
    const void *key = (const char *)table + 1;
    int v = 0;
    if (fr != NULL && fr->pos != NULL && pv_ptrmap_get(fr->pos, key, &v) && v >= 1) return v;
    v = table_columns_scan(table, fr);
    if (fr != NULL && fr->pos != NULL) pv_ptrmap_put(fr->pos, key, v);
    return v;
}

static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr) {
    int maxc = 1;
    for (lxb_dom_node_t *n = table->first_child; n != NULL; n = node_next(n, table)) {
        if (node_table_role(n, fr) != BX_TROLE_ROW) continue;
        int c = 0;
        for (const lxb_dom_node_t *k = n->first_child; k != NULL; k = k->next) {
            if (node_table_role(k, fr) != BX_TROLE_CELL) continue;
            int span = 1;
            size_t cl = 0;
            const lxb_char_t *cv = lxb_dom_element_get_attribute(
                lxb_dom_interface_element((lxb_dom_node_t *)k),
                (const lxb_char_t *)"colspan", 7, &cl);
            if (cv != NULL && cl > 0) {
                long sv = strtol((const char *)cv, NULL, 10);
                if (sv > 1) span = (sv > PV_MAX_GRID_COLS) ? PV_MAX_GRID_COLS : (int)sv;
            }
            c += span;
        }
        if (c > maxc) maxc = c;
    }
    if (maxc > PV_MAX_GRID_COLS) maxc = PV_MAX_GRID_COLS;
    return maxc;
}

/* Upper bound on concatenated <style> text (anti-DoS): a pathological document
 * cannot make the parser allocate without limit. One value for inline and fetched
 * sheets alike (freedom_config.h explains why it is not smaller). */
#define PV_MAX_STYLE_BYTES FC_MAX_AUTHOR_CSS_BYTES

/* Concatenates the text of every <style> element in the document (head included)
 * into one owned, NUL-terminated buffer, capped at PV_MAX_STYLE_BYTES. Returns NULL
 * when there is no <style> (or on OOM, treated by the caller as "no author CSS").
 * *outlen receives the length. */
static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen) {
    *outlen = 0;
    size_t cap = 0, len = 0;
    char *buf = NULL;
    for (lxb_dom_node_t *n = root; n != NULL && len < PV_MAX_STYLE_BYTES;
         n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(n) != LXB_TAG_STYLE) continue;
        for (lxb_dom_node_t *k = n->first_child; k != NULL; k = k->next) {
            if (k->type != LXB_DOM_NODE_TYPE_TEXT) continue;
            lxb_dom_text_t *txt = lxb_dom_interface_text(k);
            const char *raw = (const char *)txt->char_data.data.data;
            size_t rl = txt->char_data.data.length;
            if (raw == NULL || rl == 0) continue;
            if (rl > PV_MAX_STYLE_BYTES - len) rl = PV_MAX_STYLE_BYTES - len;
            if (rl == 0) break;
            if (len + rl + 1 > cap) {
                size_t nc = cap ? cap * 2 : 1024;
                while (nc < len + rl + 1) nc *= 2;
                char *g = (char *)realloc(buf, nc);
                if (g == NULL) { free(buf); return NULL; }
                buf = g; cap = nc;
            }
            memcpy(buf + len, raw, rl);
            len += rl;
        }
    }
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
static int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                             const css_sheet *sheet, pv_style_cache *style_cache,
                             int js_enabled) {
    (void)js_enabled;
    for (const lxb_dom_node_t *p = n; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
            int disp = cached_element_style_ref(el, sheet, style_cache)->display;
            if (disp == CSS_DISP_NONE) return 1;
            /* Engine mark (js_dom_ext __shSync): a shadow host's light child whose slot is absent or
             * hidden is not rendered. */
            if (lxb_dom_element_has_attribute(el, (const lxb_char_t *)"data-fzu", 8)) return 1;
            /* HTML Rendering 15.3.1: `[hidden]{display:none}` is a UA rule, so
             * an author `display` on the element wins over it -- and it is
             * structure, so it holds with author CSS off too. */
            if (disp == CSS_DISP_UNSET &&
                lxb_dom_element_has_attribute(el, (const lxb_char_t *)"hidden", 6))
                return 1;
            /* Same section: `dialog:not([open]){display:none}`. */
            if (disp == CSS_DISP_UNSET && lxb_dom_element_tag_id(el) == LXB_TAG_DIALOG &&
                !lxb_dom_element_has_attribute(el, (const lxb_char_t *)"open", 4))
                return 1;
        }
        if (p == base) break;
    }
    return 0;
}

/* Nonzero if n or any ancestor up to base is page boilerplate (<nav>/<header>/
 * <footer>/<aside>). Used only in distraction-free (reader) mode to drop chrome and
 * keep the main content. Deterministic, not heuristic article extraction. */
static int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base) {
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
static int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base) {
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
static void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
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
    "@layer freedom-ua{"
    "button{display:inline-block;box-sizing:border-box;padding:1px 6px;border:1px solid #8f8f9d;border-radius:4px;"
    "background-color:#e9e9ed;color:#000;font-size:13.3333px;text-align:center}"
    /* HTML Rendering 15.3.4: the phrasing-content faces. */
    "u,ins{text-decoration:underline}"
    "s,strike,del{text-decoration:line-through}"
    "mark{background-color:#ff0;color:#000}"
    /* Firefox's UA link colour. Only :link: with no history there is no :visited. */
    "a:link,area:link{color:#0000ee}"
    "abbr[title],acronym[title]{text-decoration:underline dotted}"
    "}\n";

/* Returns a fresh "UA + text" buffer (NUL-terminated) and updates *len, or NULL
 * on OOM (the caller keeps the author text alone: no UA face, never a failure). */
static char *prepend_ua_css(const char *text, size_t *len) {
    size_t ul = sizeof PV_UA_CSS - 1;
    size_t tl = (text != NULL) ? *len : 0;
    if (tl > PV_MAX_STYLE_BYTES) tl = PV_MAX_STYLE_BYTES;
    char *out = (char *)malloc(ul + tl + 1);
    if (out == NULL) return NULL;
    memcpy(out, PV_UA_CSS, ul);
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

static char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,
                              size_t extern_len, size_t *outlen) {
    size_t style_len = 0;
    char *style_text = collect_style_text(root, &style_len);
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
    /* The UA layer goes FIRST of everything, external sheets included: a layer's
     * rank is the order of its first declaration. */
    char *ua = prepend_ua_css(style_text, &style_len);
    if (ua != NULL) { free(style_text); style_text = ua; }
    *outlen = style_len;
    return style_text;
}

/* --- CSS counters (spec/css_counter.md) ------------------------------------------------
 * A counter's value depends on the element's position in the document, so it cannot be
 * resolved by the per-element, memoized cascade. This pass walks the DOM once in document
 * order (iteratively: depth is attacker-chosen), feeds each element's counter-reset /
 * counter-increment to the pure cnt_state, and rewrites the generated-content strings that
 * carry a counter marker with their resolved text, IN the style cache. Every later reader
 * of content_str / content_before_str / content_after_str then sees plain text, so the
 * emission code needs no counter awareness. It runs only when the sheet declares counters. */
typedef struct {
    lxb_dom_element_t *el;
    char               val[256];
} pv_cnt_attr_ctx;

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
static void pv_cnt_resolve_field(const cnt_state *st, lxb_dom_element_t *el, char *field) {
    if (!cnt_is_marker(field)) return;
    char out[CSS_URL_MAX];
    pv_cnt_attr_ctx ctx = { el, { 0 } };
    cnt_resolve(st, field, pv_cnt_attr, &ctx, out, sizeof out);
    memcpy(field, out, sizeof out);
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
    if (before) {
        css_style bps = cached_pseudo_style(el, sheet, cache, CSS_PSEUDO_BEFORE);
        cnt_reset(st, depth + 1, bps.cnt_reset, bps.cnt_reset_n);
        cnt_increment(st, depth + 1, bps.cnt_inc, bps.cnt_inc_n);
        cnt_set(st, depth + 1, bps.cnt_set, bps.cnt_set_n);
    }
    if (before || own) {
        /* Re-read the entry: asking for the pseudo style may have grown (and retired)
         * the block the first pointer pointed into. */
        css_style *w = (css_style *)cached_element_style_ref(el, sheet, cache);
        pv_cnt_resolve_field(st, el, w->content_before_str);
        pv_cnt_resolve_field(st, el, w->content_str);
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
    cnt_reset(st, depth + 1, aps.cnt_reset, aps.cnt_reset_n);
    cnt_increment(st, depth + 1, aps.cnt_inc, aps.cnt_inc_n);
    cnt_set(st, depth + 1, aps.cnt_set, aps.cnt_set_n);
    css_style *w = (css_style *)cached_element_style_ref(el, sheet, cache);
    pv_cnt_resolve_field(st, el, w->content_after_str);
}

static void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache) {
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

pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                          int prefers_dark, const char *extern_css, size_t extern_len,
                          int viewport_w, pv_view **out) {
    return pv_build_cached(doc, js_enabled, reader, prefers_dark, extern_css, extern_len,
                           viewport_w, NULL, out);
}

/* True when the background a text run takes (resolve_context: the nearest ancestor's) is
 * an INLINE element's: some element strictly between the text and its block declares one.
 * Such a background covers the element's own glyphs, not its block's whole line. */
static int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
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
static int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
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

pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                        int prefers_dark, const char *extern_css, size_t extern_len,
                        int viewport_w, shc_cache *sheets, pv_cq_src *cq,
                        const pv_node_ids *ids, pv_view **out) {
    if (doc == NULL || out == NULL) return PV_ERR_NULL_ARG;
    *out = NULL;
    if (cq != NULL) cq->n = 0;

    pv_view *v = pv_new();
    if (v == NULL) return PV_ERR_OOM;

    lxb_dom_node_t *root = (lxb_dom_node_t *)hp_document_root(doc);
    if (root == NULL) { *out = v; return PV_OK; } /* empty document */

    lxb_dom_node_t *body = find_body(root);
    lxb_dom_node_t *base = (body != NULL) ? body : root;

    /* Keystone (Stage 0): build a document-order element map from the root so that
     * every emitted run can carry the same element id that dom_build assigns. This
     * makes pv_run.node_id agree with dom_node_id even though page_view walks from
     * `base` (usually body) while the DOM index counts from root. */
    pv_node_map node_map;
    if (pv_node_map_build(&node_map, root, ids) != 0) { pv_free(v); return PV_ERR_OOM; }

    /* Parse the document's <style> blocks once into a bounded sheet (pure: it never
     * fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css
     * module, so OOM here degrades to "no author CSS", not a failure. */
    shc_sheet *sheet_ref = acquire_page_sheet(root, extern_css, extern_len, prefers_dark,
                                              viewport_w, sheets);
    const css_sheet *sheet = shc_css(sheet_ref);

    const lxb_dom_node_t *prev_block = NULL;
    const lxb_dom_node_t *prev_li = NULL;  /* last <li> seen, to mark each item once */
    int pending_break = 0;
    /* The pending break came from a <br> in br_block (spec/page_view.md "Saltos
     * de linea"): the run that consumes it in that same block continues it. */
    int br_pending = 0;
    const lxb_dom_node_t *br_block = NULL;
    form_table forms = { NULL, 0, 0 };
    pv_status rc = PV_OK;
    pv_container_reg reg;        /* flex/grid containers + defs */
    pv_container_reg float_reg;  /* floated elements */
    pv_item_track items;         /* per-container item ordinals */
    int reg_oom = cont_reg_init(&reg, PV_MAX_CONTAINERS);
    reg_oom |= cont_reg_init(&float_reg, PV_MAX_FLOATS);
    memset(&items, 0, sizeof items);
    items.node = calloc(PV_MAX_CONTAINERS, sizeof *items.node);
    items.ord = calloc(PV_MAX_CONTAINERS, sizeof *items.ord);
    reg.nodes = &node_map;
    pv_box_reg box_reg = { NULL, NULL, 0, 0 };  /* box-carrying blocks + their defs (heap, grows) */
    int last_was_gap = 0;  /* dedupe for inter-cell separator runs of flowed tables */
    pv_after_pending after_p;        /* the ::after armed for the element being walked */
    pv_style_cache cache;  /* memoized cch_element_style() per element (see above) */
    pv_ptrmap pseudo_memo = { NULL, NULL, 0, 0 };  /* generated-box verdicts */
    memset(&after_p, 0, sizeof after_p);
    after_p.box = -1;
    (void)pv_style_cache_init(&cache);  /* on OOM: cap stays 0, every lookup degrades to uncached */
    pv_style_cache_reserve(&cache, node_map.count);
    cache.cq_on = css_sheet_uses_containers(sheet);
    cache.cq_src = cq;
    cache.cq_nodes = &node_map;
    /* Per-table flow-vs-grid decisions, plus the style context the table role
     * resolution needs (a role is a computed `display`, spec/css.md). Declared
     * after `cache` because it borrows it. */
    pv_ptrmap cell_pos = { NULL, NULL, 0, 0 };
    pv_flow_reg flowreg = { sheet, &cache, NULL, 0, &cell_pos };
    pv_counters_pass(root, sheet, &cache);
    if (reg_oom || items.node == NULL || items.ord == NULL) { rc = PV_ERR_OOM; goto cleanup; }

    /* CSS 2.1 §14.2: the root <html> element's background-color propagates to the
     * canvas (the full viewport). If <html> itself has no background set, <body>'s
     * background becomes the canvas background instead. Store it in canvas_bg so the
     * presentation layer can paint the full page background. Also extract <html>'s
     * layout properties (max-width, margin) for page-level centering. */
    v->canvas_bg = -1;
    v->html_max_width = -1;
    v->html_margin_top = -1;
    v->html_center = 0;
    v->scroll_smooth = 0;
    v->scroll_pad_top = 0;
    v->scroll_pad_bottom = 0;
    /* The document root node is NOT the <html> element — it is a DOCUMENT_NODE.
     * Find the <html> element by scanning from `root`. */
    lxb_dom_node_t *html_node = NULL;
    if (root != NULL) {
        for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
            if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(n) == LXB_TAG_HTML)
            { html_node = n; break; }
        }
    }
    if (html_node != NULL) {
        const css_style *html_cs = cached_element_style_ref(lxb_dom_interface_element(html_node),
                                                  sheet, &cache);
        if (html_cs->background >= 0)
            v->canvas_bg = html_cs->background;
        if (html_cs->max_width > 0)
            v->html_max_width = html_cs->max_width;
        if (html_cs->margin_top != CSS_LEN_UNSET)
            v->html_margin_top = html_cs->margin_top;
        if (html_cs->margin_left == CSS_LEN_AUTO && html_cs->margin_right == CSS_LEN_AUTO)
            v->html_center = 1;
        v->scroll_smooth = (html_cs->scroll_behavior == CSS_SB_SMOOTH) ? 1 : 0;
        if (html_cs->scroll_pad_top > 0) v->scroll_pad_top = html_cs->scroll_pad_top;
        if (html_cs->scroll_pad_bottom > 0) v->scroll_pad_bottom = html_cs->scroll_pad_bottom;
    }
    if (body != NULL) {
        const css_style *body_cs = cached_element_style_ref(lxb_dom_interface_element(body),
                                                  sheet, &cache);
        if (v->canvas_bg < 0 && body_cs->background >= 0)
            v->canvas_bg = body_cs->background;
        if (v->html_margin_top < 0 && body_cs->margin_top != CSS_LEN_UNSET)
            v->html_margin_top = body_cs->margin_top;
        /* The UA `body{margin:8px}` (HTML Rendering 15.3.1), per side. A side the
         * author declared is the author's -- a non-zero one generates the body's
         * box, which applies it like any margin, and `margin:0` means 0. A side
         * left alone is the UA 8px, carried as a ROOT inset the painter lays the
         * page inside (the top one collapses with the first child's margin), so a
         * margin-only body stays box-less. */
        pv_root_insets(body_cs, v->root_m);
    }

    for (lxb_dom_node_t *n = base; n != NULL; n = node_next(n, base)) {
        if (after_p.el != NULL) {
            int inside = 0;
            for (const lxb_dom_node_t *p = n; p != NULL; p = p->parent) {
                if (p == after_p.el) { inside = 1; break; }
            }
            if (!inside) {
                const css_style *acs = cached_element_style_ref(
                    lxb_dom_interface_element((lxb_dom_node_t *)after_p.el),
                    sheet, &cache);
                pv_status st = after_pending_emit(v, &reg, &items, &after_p,
                                                  pv_node_map_id(&node_map, after_p.el),
                                                  acs, &pending_break);
                if (st != PV_OK) { rc = st; goto cleanup; }
            }
        }
        /* A <br> takes the text path: whether it only ends the current line or
         * also leaves an empty line of its own depends on its block and on what
         * came before it, which that path resolves (see `br_line` below). */
        const int br_line = n->type == LXB_DOM_NODE_TYPE_ELEMENT
                            && node_tag(n) == LXB_TAG_BR;
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && !br_line) {
            lxb_tag_id_t t = node_tag(n);
            if (t == LXB_TAG_HR) { pending_break = 1; br_pending = 0; continue; }

            if (t == LXB_TAG_FORM) {
                if (forms_add(&forms, n) != 0) { rc = PV_ERR_OOM; goto cleanup; }
                continue;
            }

            /* Skip elements inside a collapsed <details> (no `open` attribute).
             * The <summary> is always visible, but its children are already text
             * nodes that pass through the filter below. */
            if (in_closed_details_subtree(n, base)) continue;

            /* A table cell of a DATA table becomes one collected text run annotated
             * as a grid item: the table is a grid container (cont_id), its column
             * count is the widest row, and each cell is one column. This reuses the
             * flex/grid layout engine (layout_container/box_tree) so cells align
             * across rows. <th> is bold. The cell's inner text nodes are suppressed
             * below (in_collected_cell) so they are not re-emitted. A cell holding a
             * nested table or any structure (links, controls, blocks) is WALKED
             * instead, each of its runs a member of the table's grid with the cell as
             * the item, so a link keeps its own style and target. */
            if (node_table_role(n, &flowreg) == BX_TROLE_CELL
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_collected_cell(n, base, &flowreg)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                const lxb_dom_node_t *table = nearest_table(n, base, &flowreg);
                /* A rich cell is walked: resolve_context makes each of its runs a
                 * member of the table's grid with this cell as the item. */
                if (cell_is_grid_item(n, base, &flowreg)) continue;
                if (cell_has_nested_table(n, &flowreg)) {
                    /* Walked cell. If it continues the row block already open, emit
                     * one inter-cell gap so cell texts do not fuse ("1."+"Title"). */
                    const lxb_dom_node_t *row = nearest_row(n, base, &flowreg);
                    const lxb_dom_node_t *tblk = (row != NULL) ? row : table;
                    if (!pending_break && tblk != NULL && tblk == prev_block
                        && !last_was_gap) {
                        pv_status st = pv_append(v, PV_TEXT, 0, 0, " ", NULL);
                        if (st != PV_OK) { rc = st; goto cleanup; }
                        last_was_gap = 1;
                    }
                    continue;
                }
                int cols = (table != NULL) ? table_columns(table, &flowreg) : 1;
                int cid = (table != NULL) ? container_id(&reg, table) : -1;

                char *raw = collect_text(n);
                if (raw == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *cell = collapse_ws(raw, strlen(raw));
                free(raw);
                if (cell == NULL) { rc = PV_ERR_OOM; goto cleanup; }

                /* Each table ROW is one block: the first cell of a row breaks from the
                 * prior row, the rest of the row share it. The grid (cont_id on the
                 * table) still aligns columns when it fits the engine; when a table
                 * overflows the engine it degrades to one row per line, not one blob. */
                const lxb_dom_node_t *row = nearest_row(n, base, &flowreg);
                const lxb_dom_node_t *tblk = (row != NULL) ? row : (table != NULL ? table : n);
                int brk = pending_break || (tblk != prev_block);
                pending_break = 0;
                prev_block = tblk;

                /* The collected run carries the cell's author presentation too:
                 * resolve the context AT the cell element (its own td/th rules,
                 * plus row/table inheritance — zebra tr:nth-child backgrounds,
                 * tr:first-child bold...). Geometry stays the table grid's: the
                 * container annotation below overrides the resolved one, and the
                 * author box/block-decoration are not applied to grid items. */
                const char *cu_href = NULL;
                size_t cu_hl = 0;
                const lxb_dom_node_t *cu_block = NULL;
                const lxb_dom_node_t *cu_li = NULL;
                int cu_heading = 0, cfg = -1, cbg = -1, cbold = 0, citalic = 0;
                int calign = 0, cfs = 0, cfs_abs = 0, clh = 0, cdeco = -1;
                int cu_depth = 0, cu_ordered = 0, cu_bdeco = -1;
                pv_cont_info cu_cont;
                pv_box_info cu_box;
                pv_text_ext cext;
                resolve_context(n, base, sheet, &cu_href, &cu_hl, &cu_block,
                                &cu_heading, &cfg, &cbg, &cbold, &citalic,
                                &calign, &cfs, &cfs_abs, &clh, &cdeco,
                                &cu_li, &cu_depth, &cu_ordered,
                                &reg, &cu_cont, &cu_box, &cext,
                                &box_reg, &float_reg, &cu_bdeco, &cache, &flowreg);

                /* An empty cell still occupies its column. */
                pv_status st = pv_append(v, PV_TEXT, 0, brk,
                                         (cell[0] != '\0') ? cell : " ", NULL);
                free(cell);
                if (st != PV_OK) { rc = st; goto cleanup; }
                last_was_gap = 0;
                pv_set_emphasis(v, (t == LXB_TAG_TH) ? 1 : cbold, citalic);
                pv_set_color(v, cfg);
                pv_set_bgcolor(v, cbg);
                /* UA default: a <th> centers its text unless the author says otherwise. */
                pv_set_text_style(v,
                                  (t == LXB_TAG_TH && calign == CSS_ALIGN_UNSET)
                                      ? (int)CSS_ALIGN_CENTER : calign,
                                  cfs, cfs_abs, clh, cdeco);
                pv_set_text_ext(v, &cext);
                pv_set_container(v, cid, BX_DISPLAY_GRID, 0, FX_JUSTIFY_START, cols,
                                 0, -1, CSS_AK_UNSET);
                /* A table's grid container is SYNTHESISED here, not discovered by
                 * resolve_context's display:flex|grid walk, so its descriptor has to
                 * be filled here too -- the presentation layer reads the table, and
                 * an undescribed entry made every table lay out as a single flex row
                 * (all cells on one line) instead of a grid of `cols` columns. */
                if (cid >= 0 && (size_t)cid < reg.count) {
                    reg.def[cid].display = BX_DISPLAY_GRID;
                    reg.def[cid].cols = cols;
                    reg.def[cid].justify = FX_JUSTIFY_START;
                    reg.def[cid].gap = (table != NULL)
                        ? pv_table_spacing(cached_element_style_ref(
                              lxb_dom_interface_element((lxb_dom_node_t *)table), sheet, &cache))
                        : 0;
                    reg.def[cid].row_gap = reg.def[cid].gap;
                    /* Marks the grid as a TABLE so the layout engine sizes its
                     * columns to their content instead of splitting the width
                     * evenly (spec/page_view.md "Tablas: ancho automatico"). */
                    reg.def[cid].is_table = 1;
                    /* The table's box is NOT cu_cont.box_id: that annotation describes
                     * the nearest AUTHOR flex/grid container around the cell, so a table
                     * deeper inside a flex item than the item's root inherited the flex
                     * container's box as its bound, and every cell re-opened the boxes
                     * in between (one padded copy of the wrapper per cell). Left unset,
                     * the layout derives the box the cells really share. */
                }
                /* HTML colspan/rowspan attributes override the CSS grid span for
                 * table cells. Read them from the cell element and forward through
                 * pv_set_grid/pv_set_row_span so the flex layout engine places
                 * spanning cells across the correct columns/rows. */
                {
                    size_t span_len = 0;
                    const lxb_char_t *span_v = lxb_dom_element_get_attribute(
                        lxb_dom_interface_element((lxb_dom_node_t *)n),
                        (const lxb_char_t *)"colspan", 7, &span_len);
                    if (span_v != NULL && span_len > 0) {
                        long sv = strtol((const char *)span_v, NULL, 10);
                        if (sv > 1 && sv <= PV_MAX_GRID_COLS)
                            pv_set_grid(v, NULL, 0, (int)sv);
                    }
                }
                {
                    size_t rs_len = 0;
                    const lxb_char_t *rs_v = lxb_dom_element_get_attribute(
                        lxb_dom_interface_element((lxb_dom_node_t *)n),
                        (const lxb_char_t *)"rowspan", 7, &rs_len);
                    if (rs_v != NULL && rs_len > 0) {
                        long sv = strtol((const char *)rs_v, NULL, 10);
                        if (sv > 1 && sv <= 1000)
                            pv_set_row_span(v, (int)sv);
                    }
                }
                /* Every collected cell is its own grid item (the cell node is the
                 * item identity), so item-grouping downstream never merges cells. */
                pv_set_cont_item(v, item_ordinal(&items, cid, n));
                link_table_cont(&reg, &items, cid, &cu_cont);
                {
                    int trow = -1, tcol = -1;
                    if (table != NULL && table_cell_pos(&flowreg, table, n, &trow, &tcol))
                        pv_set_grid_area(v, trow, tcol);
                    else
                        pv_set_grid_area(v, -1, -1);
                }
                pv_set_float(v, cu_cont.float_side, cu_cont.float_id, cu_cont.float_clear,
                         cu_cont.float_ml, cu_cont.float_ml_pct,
                         cu_cont.float_mr, cu_cont.float_mr_pct,
                         cu_cont.float_oid, cu_cont.float_oside,
                         cu_cont.float_oml, cu_cont.float_oml_pct,
                         cu_cont.float_omr, cu_cont.float_omr_pct);
                pv_set_float_w(v, cu_cont.float_w, cu_cont.float_w_pct, cu_cont.float_box, cu_cont.float_ow, cu_cont.float_ow_pct, cu_cont.float_obox);
                /* The cell's own box (`td { border: 1px solid; padding: 5px }`).
                 * resolve_context registered it, but the id was resolved and then
                 * dropped, so the cell's border/padding/background never reached the
                 * painter -- bordered tables rendered as bare text columns. */
                pv_set_block_id(v, cu_bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                continue;
            }

            if ((t == LXB_TAG_INPUT || t == LXB_TAG_TEXTAREA || t == LXB_TAG_BUTTON
                 || t == LXB_TAG_SELECT)
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                pv_input_type itype;
                char *label = NULL, *name = NULL, *value = NULL;

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info ictl_cont;
                pv_box_info unused_box;
                pv_text_ext ctl_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &ictl_cont, &unused_box, &ctl_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                /* A <button> only ever yields its invisible submit proxy here (its
                 * face is walked as content): the proxy is never laid out, so it
                 * must not consume the pending break or claim the block. */
                int is_btn = (t == LXB_TAG_BUTTON);
                /* Neither does a hidden field (display:none in the UA sheet): its run
                 * exists for submission only. */
                int no_box = is_btn;
                if (t == LXB_TAG_INPUT) {
                    char *ty = attr_dup(el, "type", 4);
                    no_box = (ty != NULL && classify_input(ty) == PV_IN_HIDDEN);
                    free(ty);
                }
                int brk = !no_box && (pending_break || (block != prev_block));
                if (!no_box) {
                    pending_break = 0;
                    prev_block = block;
                }

                int fidx = form_for(&forms, n, base);
                const char *action = (fidx >= 0) ? forms.recs[fidx].action : NULL;
                int method = (fidx >= 0) ? forms.recs[fidx].method : PV_METHOD_GET;

                /* Extract checked and options too for checkbox/radio/select */
                int ictl_checked = -1;
                char *ictl_opts = NULL;
                if (describe_control(el, t, n, &itype, &label, &name, &value,
                                     &ictl_checked, &ictl_opts) != 0) {
                    free(label); free(name); free(value); free(ictl_opts);
                    rc = PV_ERR_OOM; goto cleanup;
                }
                if (is_btn && (itype != PV_IN_SUBMIT_BOX || fidx < 0)) {
                    free(label); free(name); free(value); free(ictl_opts);
                    goto control_done;
                }
                if (is_btn) bdeco = -1;
                pv_status st = pv_append_input(v, heading, brk, itype, label,
                                               name, value, action, fidx, method);
                free(label); free(name); free(value);
                if (st != PV_OK) { free(ictl_opts); rc = st; goto cleanup; }
                /* Form controls need their own box when the author sets
                 * position/opacity/height etc. resolve_context sets bdeco for box-
                 * generating ancestors but may miss the input itself (got_boxdeco
                 * tracks the innermost block-like ancestor, not the input tag).
                 * So register the input's own box directly if needed. */
                if (bdeco < 0 && !is_btn) {
                    const css_style *cs = cached_element_style_ref(el, sheet, &cache);
                    if (css_has_boxdeco(cs))
                        bdeco = box_reg_id_ex(&box_reg, n, cs, pv_cached_font_px(&cache, n), sheet, &cache);
                }
                if (ictl_checked >= 0) pv_set_input_checked(v, ictl_checked);
                if (ictl_opts != NULL) {
                    pv_set_input_select_opts(v, ictl_opts);
                    free(ictl_opts);
                }
                /* A form control inside a flex/grid container is one of its items:
                 * carry the container annotation exactly as text runs and placeholder
                 * leaves do. Without it the control's run had cont_id -1, which BREAKS
                 * the container's maximal run in the top-level layout loop -- a
                 * <select>/<input> mid-column split the flex row into stacked pieces
                 * (jkanime's player column collapsed to one narrow column). */
                pv_set_container(v, ictl_cont.id, ictl_cont.display, ictl_cont.gap,
                                 ictl_cont.justify, ictl_cont.cols, ictl_cont.wrap,
                                 ictl_cont.row_gap, ictl_cont.align_items);
                pv_set_grid(v, ictl_cont.col_w, PV_GRID_TRACKS, ictl_cont.col_span);
                pv_set_grid_rows(v, ictl_cont.grid_rows);
                pv_set_cont_box(v, ictl_cont.box_id);
                pv_set_row_span(v, ictl_cont.row_span);
                pv_set_grid_area(v, ictl_cont.grid_row_start, ictl_cont.grid_col_start);
                pv_set_flex(v, ictl_cont.grow, ictl_cont.shrink, ictl_cont.basis,
                            ictl_cont.order, ictl_cont.direction, ictl_cont.align_self);
                pv_set_flex_mauto(v, ictl_cont.mauto);
                pv_set_justify_self(v, ictl_cont.justify_self);
                pv_set_cont_item(v, item_ordinal(&items, ictl_cont.id, ictl_cont.item));
                link_cont_chain(&reg, &items, &ictl_cont);
                pv_set_float(v, ictl_cont.float_side, ictl_cont.float_id, ictl_cont.float_clear,
                         ictl_cont.float_ml, ictl_cont.float_ml_pct,
                         ictl_cont.float_mr, ictl_cont.float_mr_pct,
                         ictl_cont.float_oid, ictl_cont.float_oside,
                         ictl_cont.float_oml, ictl_cont.float_oml_pct,
                         ictl_cont.float_omr, ictl_cont.float_omr_pct);
                pv_set_float_w(v, ictl_cont.float_w, ictl_cont.float_w_pct, ictl_cont.float_box, ictl_cont.float_ow, ictl_cont.float_ow_pct, ictl_cont.float_obox);
                /* The resolved inherited text extensions ride the input run too:
                 * caret_color tints the caret of the focused control (2026-07-10). */
                pv_set_text_ext(v, &ctl_ext);
                pv_set_block_id(v, bdeco);
                /* The UA identity of the control's BLOCK (a <p>, an <li>...): when the
                 * control opens that block's first line, the block's UA margin is
                 * the one the line takes -- without it a <p> starting with a field
                 * lost its 1em margins. */
                pv_set_ua_tag(v, (int)unused_box.ua);
                /* The control's OWN box (its author decoration), so the painter can
                 * drop the native chrome the way Firefox does once the author
                 * styles the control's background or border. */
                if (bdeco >= 0 && (size_t)bdeco < box_reg.count && box_reg.node[bdeco] == n)
                    pv_set_own_box(v, bdeco);
                if (itype != PV_IN_SUBMIT && itype != PV_IN_BUTTON && itype != PV_IN_SUBMIT_BOX
                    && itype != PV_IN_CHECKBOX && itype != PV_IN_RADIO) {
                    css_style ph = cch_pseudo_style(el, sheet, CSS_PSEUDO_PLACEHOLDER,
                                                    pv_cached_font_px(&cache, n), NULL);
                    pv_set_input_placeholder(v, pv_placeholder_color(&ph));
                    v->runs[v->count - 1].ctl_bare = pv_control_frame_cleared(
                        cached_element_style_ref(el, sheet, &cache));
                    if ((itype == PV_IN_TEXT || itype == PV_IN_PASSWORD || itype == PV_IN_TEXTAREA)
                        && v->runs[v->count - 1].own_box_id == bdeco && bdeco >= 0)
                        ua_field_background(&box_reg.def[bdeco], v->runs[v->count - 1].ctl_bare);
                }
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
            control_done:
                /* A <button> is an ordinary box whose content is walked: an empty one (an icon
                 * button: a size, a background image, a ::before glyph) still has to reach the
                 * empty-box path below, like any other element. */
                if (!is_btn) continue;
            }

            /* <progress> and <meter> — native bar widgets */
            if ((t == LXB_TAG_PROGRESS || t == LXB_TAG_METER)
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
            lxb_dom_element_t *el = lxb_dom_interface_element(n);

            const char *unused_href = NULL;
            size_t unused_hl = 0;
            const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info unused_cont;
                pv_box_info unused_box;
                pv_text_ext ctl_ext;
                int unused_bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &unused_cont, &unused_box, &ctl_ext,
                                &box_reg, &float_reg, &unused_bdeco, &cache, &flowreg);
                int brk = pending_break || (block != prev_block);
                pending_break = 0;
                prev_block = block;

                size_t vl = 0, ml = 0;
                const lxb_char_t *vattr = lxb_dom_element_get_attribute(el,
                    (const lxb_char_t *)"value", 5, &vl);
                const lxb_char_t *mattr = lxb_dom_element_get_attribute(el,
                    (const lxb_char_t *)"max", 3, &ml);

                char *val_str = (vattr != NULL && vl > 0)
                    ? dup_n((const char *)vattr, vl) : dup_n("0", 1);
                char *max_str = (mattr != NULL && ml > 0)
                    ? dup_n((const char *)mattr, ml) : dup_n("1", 1);

                if (t == LXB_TAG_METER) {
                    /* Encode min/max/low/high/optimum as comma-separated */
                    size_t minl = 0, lowl = 0, highl = 0, optl = 0;
                    const lxb_char_t *minattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"min", 3, &minl);
                    const lxb_char_t *lowattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"low", 3, &lowl);
                    const lxb_char_t *highattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"high", 4, &highl);
                    const lxb_char_t *optattr = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"optimum", 7, &optl);
                    char meta[256];
                    int nw = snprintf(meta, sizeof meta, "%s,%s,%s,%s,%s",
                        (minattr && minl > 0) ? (const char *)minattr : "0",
                        max_str,
                        (lowattr && lowl > 0) ? (const char *)lowattr : "",
                        (highattr && highl > 0) ? (const char *)highattr : "",
                        (optattr && optl > 0) ? (const char *)optattr : "");
                    (void)nw;
                    free(max_str);
                    max_str = dup_n(meta, strlen(meta));
                    if (max_str == NULL) { free(val_str); rc = PV_ERR_OOM; goto cleanup; }
                }

                pv_input_type itype = (t == LXB_TAG_METER) ? PV_IN_METER : PV_IN_PROGRESS;
                pv_status st = pv_append_input(v, heading, brk, itype,
                    max_str, NULL, val_str, NULL, -1, 0);
                free(val_str); free(max_str);
                if (st != PV_OK) { rc = st; goto cleanup; }
                pv_set_text_ext(v, &ctl_ext);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                continue;
            }

            /* <legend> inside a <fieldset> */
            if (t == LXB_TAG_LEGEND
                && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                char *legend_text = collect_text(n);
                if (legend_text == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *collapsed = collapse_ws(legend_text, strlen(legend_text));
                free(legend_text);
                if (collapsed == NULL) { rc = PV_ERR_OOM; goto cleanup; }

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info unused_cont;
                pv_box_info unused_box;
                pv_text_ext ctl_ext;
                int unused_bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &unused_cont, &unused_box, &ctl_ext,
                                &box_reg, &float_reg, &unused_bdeco, &cache, &flowreg);
                int brk = pending_break || (block != prev_block);
                pending_break = 0;
                prev_block = block;

                pv_status st = pv_append_input(v, heading, brk, PV_IN_LEGEND,
                    collapsed, NULL, collapsed, NULL, -1, 0);
                free(collapsed);
                if (st != PV_OK) { rc = st; goto cleanup; }
                pv_set_text_ext(v, &ctl_ext);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                continue;
            }

            /* Inline <svg>: emitted WHOLE as one run carrying its serialised
             * markup. Unlike <img> it is not gated by caps.images -- the grammar
             * svg_render accepts has no url form at all, so an inline SVG
             * structurally cannot fetch (spec/svg_render.md §1). Its own subtree
             * is suppressed from the text walk by is_skipped_tag; a NESTED <svg>
             * therefore never reaches here, it travels inside its parent's markup. */
            if (t == LXB_TAG_SVG && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                size_t mlen = 0;
                char *markup = serialize_subtree(n, &mlen);
                if (markup == NULL) { pending_break = 1; continue; }

                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t wl = 0, hl = 0;
                const lxb_char_t *ws =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"width", 5, &wl);
                const lxb_char_t *hs =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"height", 6, &hl);
                int iw = parse_dim(ws, wl);
                int ih = parse_dim(hs, hl);
                apply_css_replaced_size(el, sheet, &cache, &iw, &ih);
                {
                    char pa[96];
                    svg_css_paint_attrs(el, sheet, &cache, pa, sizeof pa);
                    if (pa[0] != '\0') {
                        size_t nl = 0;
                        char *nm = pv_svg_append_root_attrs(markup, mlen, pa, &nl);
                        if (nm != NULL) { free(markup); markup = nm; mlen = nl; }
                    }
                }
                /* A viewBox-only <svg> (no width/height, attr or CSS) has no intrinsic
                 * pixel size: it fills its containing block. Seed the width from the
                 * nearest definite-width ancestor so svg_intrinsic_size derives the
                 * height from the viewBox ratio, instead of the render step mistaking
                 * the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <= 0 && ih <= 0) {
                    int cbw = nearest_ancestor_content_width(n, base, sheet, &cache);
                    if (cbw > 0) iw = cbw;
                }

                const char *unused_href = NULL;
                size_t unused_hl2 = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0;
                int unused_fs = 0, unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info svg_cont;
                pv_box_info svg_box;
                pv_text_ext svg_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl2, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &svg_cont, &svg_box, &svg_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                /* An absolutely positioned <svg> (a decorative overlay: github's tab
                 * selection, every icon badge) is out of flow exactly like an
                 * <img> (CSS 2.1 9.7): no line break, its own box as the anchor,
                 * the oof flag. In flow it split the inline-block row it overlays,
                 * stacking every tab on its own line. */
                int svg_oof = subtree_is_oof(n, sheet, &cache);
                int brk = (pending_break || (block != prev_block)) && !svg_oof;
                pending_break = 0;
                prev_block = block;
                if (svg_oof) {
                    const css_style *ocs = cached_element_style_ref(el, sheet, &cache);
                    if (css_has_boxdeco(ocs))
                        bdeco = box_reg_id_ex(&box_reg, n, ocs, pv_cached_font_px(&cache, n),
                                              sheet, &cache);
                }

                pv_status st = pv_append_svg(v, heading, brk, markup, iw, ih);
                free(markup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                /* The colour that rides the run is the SVG root fill: a CSS `fill`
                 * on the element (the .social svg{fill:#fff} icon-tint pattern) wins,
                 * else the element's own text colour, so an icon drawn with
                 * fill="currentColor" OR with no fill at all takes the intended colour
                 * instead of the SVG default black. The painter seeds both the root
                 * fill and currentColor from it. */
                {
                    const css_style *svg_own = cached_element_style_ref(el, sheet, &cache);
                    int svg_fg = (svg_own->svg_fill != -1 && svg_own->svg_fill != CSS_SVG_PAINT_NONE
                                  && svg_own->svg_fill != CC_COLOR_CURRENT)
                                 ? svg_own->svg_fill : unused_fg;
                    pv_set_color(v, svg_fg);
                }
                pv_set_text_ext(v, &svg_ext);
                pv_set_text_style(v, unused_align, unused_fs, unused_fs_abs, unused_lh, unused_deco);
                pv_set_container(v, svg_cont.id, svg_cont.display, svg_cont.gap,
                                 svg_cont.justify, svg_cont.cols, svg_cont.wrap,
                                 svg_cont.row_gap, svg_cont.align_items);
                pv_set_cont_box(v, svg_cont.box_id);
                pv_set_cont_item(v, item_ordinal(&items, svg_cont.id, svg_cont.item));
                link_cont_chain(&reg, &items, &svg_cont);
                /* An <svg> inside a floated column is content of that float like any other
                 * run: without its float annotation it cut the band (the icon row of a
                 * `float:right` social list became one float of text plus loose icons). */
                pv_set_float(v, svg_cont.float_side, svg_cont.float_id, svg_cont.float_clear,
                             svg_cont.float_ml, svg_cont.float_ml_pct,
                             svg_cont.float_mr, svg_cont.float_mr_pct,
                             svg_cont.float_oid, svg_cont.float_oside,
                             svg_cont.float_oml, svg_cont.float_oml_pct,
                             svg_cont.float_omr, svg_cont.float_omr_pct);
                pv_set_float_w(v, svg_cont.float_w, svg_cont.float_w_pct, svg_cont.float_box,
                               svg_cont.float_ow, svg_cont.float_ow_pct, svg_cont.float_obox);
                pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, svg_oof);
                continue;
            }

            const int is_canvas = (t == LXB_TAG_CANVAS && js_enabled);
            if ((t == LXB_TAG_IMG || pv_frame_marked(n) || is_canvas) && !in_skipped_subtree(n, base, js_enabled)
                && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                && !(reader && in_boilerplate_subtree(n, base))) {
                /* `in_hidden_subtree` IS checked here (display:none is structural,
                 * spec/page_view.md): a thumbnail inside a display:none tab pane must
                 * not be emitted. It used to be skipped on the theory that JS-driven
                 * tabs set display:none on every pane and reveal one client-side; but
                 * with JS off (the default) the author's own `.active{display:block}`
                 * rule is what marks the visible pane, exactly what Firefox-with-
                 * no-JS does. Emitting the hidden panes' images reserved their
                 * broken-image boxes as alt text and inflated a card grid to several
                 * times its height (jkanime's donghuas/ovas panes). */
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t al = 0;
                const lxb_char_t *alt =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"alt", 3, &al);
                size_t wl = 0, hl = 0;
                const lxb_char_t *ws =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"width", 5, &wl);
                const lxb_char_t *hs =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"height", 6, &hl);
                int iw = parse_dim(ws, wl);
                int ih = parse_dim(hs, hl);
                const int is_frame = (t == LXB_TAG_IFRAME);
                if (is_frame) {
                    if (iw <= 0) iw = PV_FRAME_DEF_W;
                    if (ih <= 0) ih = PV_FRAME_DEF_H;
                }
                if (is_canvas) {   /* HTML 4.12.5: 300x150 unless the attributes say otherwise */
                    if (iw < 0) iw = PV_CANVAS_DEF_W;
                    if (ih < 0) ih = PV_CANVAS_DEF_H;
                }
                apply_css_replaced_size(el, sheet, &cache, &iw, &ih);
                size_t sl = 0;
                const lxb_char_t *src =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
                const char *img_src = (const char *)src;
                size_t img_src_len = sl;
                char frame_src[PV_FRAME_URL_MAX + sizeof PV_FRAME_SCHEME + 1];
                char canvas_src[sizeof PV_CANVAS_SCHEME + 16];
                if (is_canvas) {
                    /* The pixels travel with the view (pv_canvas_find): an internal scheme no
                     * <img> can resolve, never fetched (spec/js_canvas.md 4). */
                    int cr = snprintf(canvas_src, sizeof canvas_src, PV_CANVAS_SCHEME "%d",
                                      (int)pv_node_map_id(&node_map, n));
                    if (cr < 0 || (size_t)cr >= sizeof canvas_src) continue;
                    img_src = canvas_src;
                    img_src_len = (size_t)cr;
                    al = 0;
                    alt = NULL;
                } else if (is_frame) {
                    /* The src rides behind an internal scheme no <img> can resolve: the image
                     * pipeline never fetches it (render_doc/the painter look the frame up). */
                    int fr = snprintf(frame_src, sizeof frame_src, PV_FRAME_SCHEME "%.*s",
                                      (int)(sl < PV_FRAME_URL_MAX ? sl : PV_FRAME_URL_MAX), (const char *)src);
                    if (fr < 0 || (size_t)fr >= sizeof frame_src) continue;
                    img_src = frame_src;
                    img_src_len = (size_t)fr;
                    al = 0;
                    alt = NULL;
                }
                if (img_src == NULL || img_src_len == 0) {
                    /* No plain src: select the best srcset candidate for the
                     * viewport width (1000px default for headless/export).
                     * Also parse the sizes attribute for the effective slot
                     * width. Falls back to the first candidate on failure. */
                    size_t ssl = 0;
                    const lxb_char_t *srcset = lxb_dom_element_get_attribute(
                        el, (const lxb_char_t *)"srcset", 6, &ssl);
                    if (srcset != NULL && ssl > 0) {
                        size_t szl = 0;
                        const lxb_char_t *sizes = lxb_dom_element_get_attribute(
                            el, (const lxb_char_t *)"sizes", 5, &szl);
                        int sw = srcset_slot_width(sizes, szl, 1000);
                        srcset_best_url(srcset, ssl, sw, &img_src, &img_src_len);
                    }
                    if (img_src == NULL) {
                        /* Last resort: first candidate. */
                        srcset_first_url(srcset, ssl, &img_src, &img_src_len);
                    }
                    if (img_src == NULL) {
                        /* No usable source: still a broken image (HTML §4.8.3)
                         * when there is something to show -- alt text or a
                         * declared box. The empty src resolves to no fetch
                         * downstream (rp_evaluate rejects it). A bare <img>
                         * with nothing to show keeps the old skip. */
                        if (al == 0 && (iw <= 0 || ih <= 0)) continue;
                        img_src = "";
                        img_src_len = 0;
                    }
                }

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info img_cont;
                pv_box_info unused_box;
                pv_text_ext img_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &img_cont, &unused_box, &img_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                int img_oof = subtree_is_oof(n, sheet, &cache);
                int brk = (pending_break || (block != prev_block)) && !img_oof;
                pending_break = 0;
                prev_block = block;

                char *src_dup = dup_n(img_src, img_src_len);
                if (src_dup == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *alt_dup = (alt != NULL) ? collapse_ws((const char *)alt, al) : dup_n("", 0);
                if (alt_dup == NULL) { free(src_dup); rc = PV_ERR_OOM; goto cleanup; }

                pv_status st = pv_append_image(v, heading, brk, alt_dup, src_dup, iw, ih);
                free(src_dup);
                free(alt_dup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                v->runs[v->count - 1].img_h_css = css_replaced_h_fixed(el, sheet, &cache);
                {
                    size_t ll = 0;
                    const lxb_char_t *lv = lxb_dom_element_get_attribute(
                        el, (const lxb_char_t *)"loading", 7, &ll);
                    v->runs[v->count - 1].img_lazy =
                        (lv != NULL && ll == 4 && strncasecmp((const char *)lv, "lazy", 4) == 0);
                }
                {
                    const css_style *dcs = cached_element_style_ref(el, sheet, &cache);
                    /* A flex/grid item is blockified (CSS Display 3 2.7), so an
                     * <img> that is one keeps its box like a display:block one. */
                    int img_item = img_cont.id >= 0 && (size_t)img_cont.id < reg.count
                                   && n->parent == reg.node[img_cont.id];
                    v->runs[v->count - 1].img_inline =
                        (dcs->display == CSS_DISP_UNSET || dcs->display == CSS_DISP_INLINE)
                        && !is_out_of_flow(dcs) && dcs->float_side != CSS_FLOAT_LEFT
                        && dcs->float_side != CSS_FLOAT_RIGHT && !img_item;
                    /* A float is out of flow (CSS 2.1 9.5): it does not begin the line, so
                     * the break it consumed is still pending for what follows -- white
                     * space after it is at the line's start and generates nothing. */
                    if (brk && (dcs->float_side == CSS_FLOAT_LEFT ||
                                dcs->float_side == CSS_FLOAT_RIGHT))
                        pending_break = 1;
                }
                /* resolve_context tracks the innermost box-generating ANCESTOR, not
                 * the replaced element itself, so an <img> that carries its own box
                 * (a declared width, an aspect-ratio, a border/radius) had no way to
                 * reach the painter with it -- and an unavailable image then lost the
                 * box its author reserved and collapsed to a text-height bar. Same
                 * registration the form-control path above already does, for the same
                 * reason. */
                /* The nearest ANCESTOR box, before the element's own is registered:
                 * an in-flow image is content of that box exactly like a text run,
                 * so the box (a card) opens before the image instead of after it. */
                int img_anc_box = bdeco;
                /* The image's OWN box is its own decoration's (a border, a margin,
                 * a declared width) or none -- never the ancestor's: inside a
                 * decorated <figure> the old fallback handed the image the
                 * figure's box, so its own `border:1px;margin:3px` frame (the
                 * wikipedia thumbnail) was never registered. */
                int img_own_box = -1;
                {
                    const css_style *rcs = cached_element_style_ref(el, sheet, &cache);
                    if (css_has_boxdeco(rcs))
                        img_own_box = box_reg_id_ex(&box_reg, n, rcs,
                                                    pv_cached_font_px(&cache, n), sheet, &cache);
                }
                if (bdeco < 0) bdeco = img_own_box;
                /* The element's OWN width in % is its used width (CSS 2.1
                 * §10.3.2), not a cap: without this half an `img{width:50%}`
                 * keeps its intrinsic bitmap and every responsive thumbnail
                 * mis-sizes (spec/box_engine.md tanda 42). px widths already
                 * ride img_w/img_h via apply_css_replaced_size; only the
                 * symbolic half travels here, like every <length-percentage>.
                 * Memoized by the style cache, so one resolve per element. */
                {
                    const css_style *ics = cached_element_style_ref(el, sheet, &cache);
                    if (ics->pct[CSS_PCT_WIDTH] != 0)
                        pv_set_box_pct(v, ics->pct[CSS_PCT_WIDTH], 0, 0, 0, 0);
                }
                annotate_replaced_run(v, &reg, &items, &img_cont, &img_ext,
                                      unused_align, unused_fs, unused_fs_abs,
                                      unused_lh, unused_deco, img_own_box);
                /* An image inside an out-of-flow subtree carries its nearest
                 * box block_id (spec/float.md §7d, slashdot rail): without an
                 * anchor the layout layer cannot position it and it falls
                 * into flow as a full-width row. Gated on img_oof, so every
                 * in-flow image keeps block_id == -1 byte-identically. */
                if (img_oof) pv_set_block_id(v, bdeco);
                else if (img_anc_box >= 0) pv_set_block_id(v, img_anc_box);
                /* An unavailable image renders its alt as inline text in the
                 * element's colour and emphasis (HTML Rendering 15.4.2). */
                pv_set_color(v, unused_fg);
                pv_set_emphasis(v, unused_bold > 0, unused_italic > 0);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, img_oof);
            } else if ((t == LXB_TAG_VIDEO || t == LXB_TAG_AUDIO) && media_has_source(n)
                       && !in_skipped_subtree(n, base, js_enabled)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t sl = 0;
                const lxb_char_t *src =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
                /* If no direct src, pick a <source> child. Modern pages list
                 * several alternatives; prefer, by the type attribute, the
                 * containers the media pipeline plays natively (HLS playlists
                 * and MPEG-TS/MP4), falling back to the first source found. */
                if ((src == NULL || sl == 0)) {
                    const lxb_char_t *first_src = NULL;
                    size_t first_sl = 0;
                    for (lxb_dom_node_t *ch = n->first_child; ch != NULL; ch = ch->next) {
                        if (ch->type != LXB_DOM_NODE_TYPE_ELEMENT
                            || node_tag(ch) != LXB_TAG_SOURCE)
                            continue;
                        lxb_dom_element_t *sel = lxb_dom_interface_element(ch);
                        size_t ssl = 0;
                        const lxb_char_t *ssrc = lxb_dom_element_get_attribute(sel,
                            (const lxb_char_t *)"src", 3, &ssl);
                        if (ssrc == NULL || ssl == 0) continue;
                        if (first_src == NULL) { first_src = ssrc; first_sl = ssl; }
                        size_t tl = 0;
                        const lxb_char_t *ty = lxb_dom_element_get_attribute(sel,
                            (const lxb_char_t *)"type", 4, &tl);
                        if (ty != NULL && tl > 0
                            && (mem_contains_ci(ty, tl, "mpegurl")
                                || mem_contains_ci(ty, tl, "mp2t")
                                || mem_contains_ci(ty, tl, "mp4"))) {
                            src = ssrc; sl = ssl;
                            break;
                        }
                    }
                    if (src == NULL || sl == 0) { src = first_src; sl = first_sl; }
                }
                if (src == NULL || sl == 0) continue; /* no source: nothing to show */

                size_t al = 0;
                const lxb_char_t *alt =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"alt", 3, &al);
                size_t wl = 0, hl = 0;
                const lxb_char_t *ws =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"width", 5, &wl);
                const lxb_char_t *hs =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"height", 6, &hl);
                int iw = parse_dim(ws, wl);
                int ih = parse_dim(hs, hl);

                size_t pl = 0;
                const lxb_char_t *poster = NULL;
                if (t == LXB_TAG_VIDEO) {
                    poster = lxb_dom_element_get_attribute(el,
                        (const lxb_char_t *)"poster", 6, &pl);
                }

                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info vid_cont;
                pv_box_info unused_box;
                pv_text_ext vid_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &vid_cont, &unused_box, &vid_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                /* A positioned <video> leaves the flow exactly like an <img>
                 * (CSS 2.1 9.7): a break before it would give it a row of its own. */
                int vid_oof = subtree_is_oof(n, sheet, &cache);
                int brk = (pending_break || (block != prev_block)) && !vid_oof;
                pending_break = 0;
                prev_block = block;

                char *src_dup = dup_n((const char *)src, sl);
                if (src_dup == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *alt_dup = (alt != NULL) ? collapse_ws((const char *)alt, al) : dup_n("", 0);
                if (alt_dup == NULL) { free(src_dup); rc = PV_ERR_OOM; goto cleanup; }
                char *poster_dup = (poster != NULL && pl > 0)
                                   ? dup_n((const char *)poster, pl) : NULL;
                if (poster != NULL && pl > 0 && poster_dup == NULL) {
                    free(src_dup); free(alt_dup); rc = PV_ERR_OOM; goto cleanup;
                }

                pv_status st = pv_append_video(v, heading, brk, alt_dup,
                                                src_dup, poster_dup, iw, ih);
                free(src_dup);
                free(alt_dup);
                free(poster_dup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                /* A <video> is a replaced element like an <img>, so it takes part
                 * in its surroundings the same way: it can be a flex/grid item and
                 * it inherits its ancestor <figure>'s float. Emitting it bare gave
                 * it a full-width band of its own. */
                /* resolve_context tracks the innermost box-generating ANCESTOR, not
                 * the replaced element itself, so an <img> that carries its own box
                 * (a declared width, an aspect-ratio, a border/radius) had no way to
                 * reach the painter with it -- and an unavailable image then lost the
                 * box its author reserved and collapsed to a text-height bar. Same
                 * registration the form-control path above already does, for the same
                 * reason. */
                if (bdeco < 0) {
                    const css_style *rcs = cached_element_style_ref(el, sheet, &cache);
                    if (css_has_boxdeco(rcs))
                        bdeco = box_reg_id_ex(&box_reg, n, rcs, pv_cached_font_px(&cache, n), sheet, &cache);
                }
                annotate_replaced_run(v, &reg, &items, &vid_cont, &vid_ext,
                                      unused_align, unused_fs, unused_fs_abs,
                                      unused_lh, unused_deco, bdeco);
                if (vid_oof) pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, vid_oof);
            } else if (t == LXB_TAG_IFRAME
                       && !in_skipped_subtree(n, base, js_enabled)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                /* Embedded frame as a navigable link (2026-09-29, fase captcha):
                 * display-only, no fetch here (the content fetch stays gated by
                 * net in jd_process_iframes). href carries the raw src; the click
                 * path resolves it against the page URL (ln_resolve). */
                lxb_dom_element_t *el = lxb_dom_interface_element(n);
                size_t sl = 0;
                const lxb_char_t *src =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
                if (src == NULL || sl == 0) continue; /* nothing to navigate to */
                /* Label is display text only; truncate a hostile long src (V-004:
                 * snprintf NUL-terminates; truncation keeps a valid prefix). */
                char label[1024];
                int lr = snprintf(label, sizeof label, "Embedded frame: %.*s",
                                  (int)sl, (const char *)src);
                if (lr < 0) continue;
                const char *unused_href = NULL;
                size_t unused_hl = 0;
                const lxb_dom_node_t *block = NULL;
                int heading = 0, unused_fg = -1, unused_bg = -1;
                int unused_bold = 0, unused_italic = 0, unused_align = 0, unused_fs = 0;
                int unused_fs_abs = 0, unused_lh = 0, unused_deco = 0;
                const lxb_dom_node_t *unused_li = NULL;
                int unused_depth = 0, unused_ordered = 0;
                pv_cont_info frame_cont;
                pv_box_info unused_box;
                pv_text_ext frame_ext;
                int bdeco;
                resolve_context(n, base, sheet, &unused_href, &unused_hl, &block, &heading,
                                &unused_fg, &unused_bg, &unused_bold, &unused_italic,
                                &unused_align, &unused_fs, &unused_fs_abs, &unused_lh,
                                &unused_deco,
                                &unused_li, &unused_depth, &unused_ordered,
                                &reg, &frame_cont, &unused_box, &frame_ext,
                                &box_reg, &float_reg, &bdeco, &cache, &flowreg);
                int frame_oof = subtree_is_oof(n, sheet, &cache);
                int brk = (pending_break || (block != prev_block)) && !frame_oof;
                pending_break = 0;
                prev_block = block;

                char *href_dup = dup_n((const char *)src, sl);
                if (href_dup == NULL) { rc = PV_ERR_OOM; goto cleanup; }
                char *label_dup = dup_n(label, strlen(label));
                if (label_dup == NULL) { free(href_dup); rc = PV_ERR_OOM; goto cleanup; }

                pv_status st = pv_append(v, PV_LINK, heading, brk, label_dup, href_dup);
                free(label_dup);
                free(href_dup);
                if (st != PV_OK) { rc = st; goto cleanup; }
                annotate_replaced_run(v, &reg, &items, &frame_cont, &frame_ext,
                                      unused_align, unused_fs, unused_fs_abs,
                                      unused_lh, unused_deco, bdeco);
                if (frame_oof) pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n));
                pv_set_oof(v, frame_oof);
            } else if ((element_is_content_leaf(n, sheet, &cache)
                        || (pv_element_has_before(n, sheet, &cache)
                            && (!subtree_has_own_text(n, base, sheet, &cache,
                                                      js_enabled, reader, 0)
                                || pv_deep_text_oof_before(n, sheet, &cache))))
                       && !in_skipped_subtree(n, base, js_enabled)
                       && !in_hidden_subtree(n, base, sheet, &cache, js_enabled)
                       && !in_closed_details_subtree(n, base)
                       && !(reader && in_boilerplate_subtree(n, base))) {
                /* Empty box-generating leaf (2026-07-26, spec/page_view.md §4
                 * "Cajas vacías"): a decorated element with no content of its own
                 * -- a styled bar, spacer, grid tile, or icon. The text-node walk
                 * never reaches it, so its box would never be registered and it
                 * would vanish, unlike a real browser where an empty <div> with a
                 * background/size paints and reserves space. Emit a zero-content
                 * placeholder run carrying its box block_id and flex/grid
                 * membership so open_box/close_top_box reserve box_h and paint the
                 * decoration through the existing machinery. The box-generation
                 * gate is the SAME as for elements with content (is_block_like +
                 * css_has_boxdeco): whether a box exists is decided by style, not
                 * by content (CSS semantics). */
                const css_style *ecs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, &cache);
                /* An empty, decoration-less flex/grid item that GROWS is a layout
                 * spacer (a nav bar's <span style="flex:1"></span>): it holds no
                 * content of its own yet must reserve the free space so its siblings
                 * distribute correctly (the "Sign in pushed to the far right"
                 * pattern). A flex-grow value only takes effect when the direct
                 * parent is a flex/grid container, so gate on that too -- otherwise a
                 * stray flex-grow on a block-flow element would emit a blank line. */
                int flex_spacer = 0;
                if (ecs->flex_grow > 0 && n->parent != NULL
                    && n->parent->type == LXB_DOM_NODE_TYPE_ELEMENT) {
                    const css_style *pcs = cached_element_style_ref(
                        lxb_dom_interface_element((lxb_dom_node_t *)n->parent), sheet, &cache);
                    if (is_layout_container(n->parent, pcs, sheet, &cache))
                        flex_spacer = 1;
                }
                /* The generated boxes (spec/page_view.md "Cajas generadas"): a
                 * ::before/::after whose `content` generates a box with a style of
                 * its own -- the aspect-ratio spacer, the decorative bar, the icon
                 * tile. Asked only when the cascade said `content` is on. */
                css_style bps, aps;
                memset(&bps, 0, sizeof bps);
                memset(&aps, 0, sizeof aps);
                int bbox_want = 0, abox_want = 0, before_hidden = 0, after_hidden = 0;
                if (ecs->content_before_on) {
                    bps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, &cache,
                                              CSS_PSEUDO_BEFORE);
                    before_hidden = (bps.display == CSS_DISP_NONE);
                    bbox_want = pseudo_generates_box(&bps);
                }
                if (ecs->content_after_on) {
                    aps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, &cache,
                                              CSS_PSEUDO_AFTER);
                    after_hidden = (aps.display == CSS_DISP_NONE);
                    abox_want = pseudo_generates_box(&aps);
                }
                if ((is_block_like_style(node_tag(n), ecs) && css_has_boxdeco(ecs))
                    || flex_spacer
                    || (ecs->content_before_str[0] != '\0' && !before_hidden)
                    || bbox_want || abox_want) {
                    const char *ehref = NULL; size_t ehl = 0;
                    const lxb_dom_node_t *eblock = NULL;
                    int eheading = 0, efg = -1, ebg = -1, ebold = 0, eitalic = 0;
                    int ealign = 0, efs = 0, efs_abs = 0, elh = 0, edeco = -1;
                    const lxb_dom_node_t *eli = NULL;
                    int edepth = 0, eordered = 0, ebdeco = -1;
                    pv_cont_info econt;
                    pv_box_info ebox;
                    pv_text_ext eext;
                    resolve_context(n, base, sheet, &ehref, &ehl, &eblock, &eheading,
                                    &efg, &ebg, &ebold, &eitalic, &ealign, &efs, &efs_abs,
                                    &elh, &edeco,
                                    &eli, &edepth, &eordered, &reg, &econt, &ebox, &eext,
                                    &box_reg, &float_reg, &ebdeco, &cache, &flowreg);
                    /* The placeholder run IS this element's own line content: its own
                     * vertical-align (not inherited, CSS 2.1 10.8.1) places the atom. */
                    if (ecs->valign != CSS_VA_UNSET) eext.valign = ecs->valign;
                    int eleaf_oof = subtree_is_oof(n, sheet, &cache);
                    int ebrk = (pending_break || (eblock != prev_block))
                        && !eleaf_oof;
                    /* Out of flow: the line it sits in, and the break that line owes, are untouched
                     * (Slashdot's absolute search button pushed the Login links a row down). */
                    if (!eleaf_oof) {
                        pending_break = 0;
                        prev_block = eblock;
                    }
                    const char *leaf_text = "";
                    if (ecs->content_str[0] != '\0' && !before_hidden) leaf_text = ecs->content_str;
                    double efpx = pv_cached_font_px(&cache, n);
                    int before_box = bbox_want
                        ? pseudo_box_reg(&box_reg, n, CSS_PSEUDO_BEFORE, &bps, ebdeco, efpx) : -1;
                    int after_box = abox_want
                        ? pseudo_box_reg(&box_reg, n, CSS_PSEUDO_AFTER, &aps, ebdeco, efpx) : -1;
                    /* An in-flow ::before box takes the element's run (its parent is
                     * the element's box, so reconciling it opens both). An
                     * out-of-flow one keeps the element's run and adds its own. */
                    int before_in_flow = (before_box >= 0 && !pseudo_is_oof(&bps));
                    /* Entry emission IS the decision for these pseudos: the blank text
                     * node between the host's tags must find the verdict made, or it
                     * would emit the same generated box a second time. */
                    if (ecs->content_before_on)
                        pv_ptrmap_put(&pseudo_memo, pseudo_key(n, CSS_PSEUDO_BEFORE),
                                      before_hidden ? -2 : before_box);
                    if (ecs->content_after_on)
                        pv_ptrmap_put(&pseudo_memo, pseudo_key(n, CSS_PSEUDO_AFTER),
                                      after_hidden ? -2 : after_box);
                    const char *main_text = (before_box >= 0 && !before_in_flow) ? "" : leaf_text;
                    pv_status st = pv_append(v, PV_TEXT, 0, ebrk, main_text, NULL);
                    if (st != PV_OK) { rc = st; goto cleanup; }
                    pv_set_oof(v, eleaf_oof);
                    if (!eleaf_oof) last_was_gap = 0;   /* out of flow: the space before it is still the last thing */
                    pv_set_emphasis(v, ebold, eitalic);
                    pv_set_indent(v, edepth);
                    pv_set_color(v, efg);
                    pv_set_bgcolor(v, ebg);
                    if (leaf_text[0] != '\0') {
                        int lc = ecs->color >= 0 ? ecs->color : efg;
                        int lb = ecs->bold >= 0 ? (ecs->bold > 0) : ebold;
                        int li = ecs->italic >= 0 ? (ecs->italic > 0) : eitalic;
                        if (ecs->content_before_on)
                            pseudo_text_style(&bps, lc, lb, li, &lc, &lb, &li);
                        if (lc >= 0) pv_set_color(v, lc);
                        if (ecs->background >= 0) pv_set_bgcolor(v, ecs->background);
                        pv_set_emphasis(v, lb, li);
                    }
                    pv_set_text_style(v, ealign, efs, efs_abs, elh, edeco);
                    pv_set_container(v, econt.id, econt.display, econt.gap, econt.justify,
                                     econt.cols, econt.wrap, econt.row_gap, econt.align_items);
                    pv_set_grid(v, econt.col_w, PV_GRID_TRACKS, econt.col_span);
                    pv_set_grid_rows(v, econt.grid_rows);
                    pv_set_cont_box(v, econt.box_id);
                    pv_set_row_span(v, econt.row_span);
                    pv_set_grid_area(v, econt.grid_row_start, econt.grid_col_start);
                    pv_set_flex(v, econt.grow, econt.shrink, econt.basis, econt.order,
                                econt.direction, econt.align_self);
                    pv_set_flex_mauto(v, econt.mauto);
                    pv_set_justify_self(v, econt.justify_self);
                    pv_set_cont_item(v, item_ordinal(&items, econt.id, econt.item));
                    link_cont_chain(&reg, &items, &econt);
                    pv_set_float(v, econt.float_side, econt.float_id, econt.float_clear,
                         econt.float_ml, econt.float_ml_pct,
                         econt.float_mr, econt.float_mr_pct,
                         econt.float_oid, econt.float_oside,
                         econt.float_oml, econt.float_oml_pct,
                         econt.float_omr, econt.float_omr_pct);
                    pv_set_float_w(v, econt.float_w, econt.float_w_pct, econt.float_box, econt.float_ow, econt.float_ow_pct, econt.float_obox);
                    pv_set_box(v, ebox.l, ebox.r, ebox.w, ebox.center, ebox.mt, ebox.mb);
                    pv_set_ua_tag(v, ebox.ua);
                    pv_set_box_pct(v, ebox.w_pct, ebox.l_pct, ebox.r_pct,
                                   ebox.mt_pct, ebox.mb_pct);
                    pv_set_box_maxw(v, ebox.mw, ebox.mw_pct);
                    pv_set_text_ext(v, &eext);
                    pv_set_block_id(v, before_in_flow ? before_box : ebdeco);
                    if (before_in_flow && bps.color >= 0) pv_set_color(v, bps.color);
                    pv_set_node_id(v, pv_node_map_id(&node_map, n));
                    if (before_box >= 0 && !before_in_flow) {
                        pv_status sb = pv_append(v, PV_TEXT, 0, 0, leaf_text, NULL);
                        if (sb != PV_OK) { rc = sb; goto cleanup; }
                        annotate_flow_run(v, &reg, &items, &econt, &ebox);
                        pv_set_text_ext(v, &eext);
                        pv_set_oof(v, 1);
                        pv_set_block_id(v, before_box);
                        if (bps.color >= 0) pv_set_color(v, bps.color);
                        pv_set_node_id(v, pv_node_map_id(&node_map, n));
                    }
                    if ((ecs->content_after_str[0] != '\0' || after_box >= 0) && !after_hidden) {
                        int ablock = (aps.display == CSS_DISP_BLOCK || aps.display == CSS_DISP_FLEX
                                      || aps.display == CSS_DISP_GRID
                                      || aps.display == CSS_DISP_LIST_ITEM);
                        pv_status st2 = pv_append(v, PV_TEXT, 0,
                                                  (after_box >= 0 && ablock) ? 1 : 0,
                                                  ecs->content_after_str, NULL);
                        if (st2 != PV_OK) { rc = st2; goto cleanup; }
                        pv_set_node_id(v, pv_node_map_id(&node_map, n));
                        pv_set_color(v, pv_inherited_color(n, sheet, &cache));
                        if (ecs->background >= 0) pv_set_bgcolor(v, ecs->background);
                        pv_set_emphasis(v, ecs->bold > 0, ecs->italic > 0);
                        if (after_box >= 0) {
                            annotate_flow_run(v, &reg, &items, &econt, &ebox);
                            pv_set_text_ext(v, &eext);
                            pv_set_oof(v, pseudo_is_oof(&aps) || eleaf_oof);
                            pv_set_block_id(v, after_box);
                            if (aps.color >= 0) pv_set_color(v, aps.color);
                        }
                    }
                }
            }
            continue;
        }
        if (n->type != LXB_DOM_NODE_TYPE_TEXT && !br_line) continue;
        if (in_skipped_subtree(n, base, js_enabled)) continue;
        if (in_collected_cell(n, base, &flowreg)) continue; /* emitted as a collected cell run */
        if (in_hidden_subtree(n, base, sheet, &cache, js_enabled)) continue; /* display:none */
        if (in_closed_details_subtree(n, base)) continue; /* collapsed <details> */
        if (reader && in_boilerplate_subtree(n, base)) continue; /* distraction-free */

        const char *raw = "";
        size_t raw_len = 0;
        if (!br_line) {
            lxb_dom_text_t *txt = lxb_dom_interface_text(n);
            raw = (const char *)txt->char_data.data.data;
            raw_len = txt->char_data.data.length;
            if (raw == NULL || raw_len == 0) continue;
        }

        const char *href = NULL;
        size_t href_len = 0;
        const lxb_dom_node_t *block = NULL;
        int heading = 0, fg = -1, bg = -1, bold = 0, italic = 0, align = 0, font_scale = 0;
        int font_abs = 0;
        int line_scale = 0, text_decoration = -1;
        const lxb_dom_node_t *li = NULL;
        int list_depth = 0, ordered = 0;
        pv_cont_info cont;
        pv_box_info box;
        pv_text_ext ext;
        int bdeco;
        resolve_context(n, base, sheet, &href, &href_len, &block, &heading, &fg, &bg,
                        &bold, &italic, &align, &font_scale, &font_abs, &line_scale,
                        &text_decoration,
                        &li, &list_depth, &ordered, &reg, &cont, &box, &ext,
                        &box_reg, &float_reg, &bdeco, &cache, &flowreg);

        /* A <br> ends the current line (HTML Rendering 15.3.6). When that line
         * holds nothing yet -- the <br> is its block's first content, follows a
         * block, or follows another <br> -- the line it ends is an EMPTY line box
         * with the height of its strut (CSS 2.1 9.4.2, 10.8), emitted as an empty
         * run that opens a line; the content after it starts a new one either way.
         * A <br> directly in a flex/grid container or out of flow leaves no line. */
        if (br_line) {
            int br_oof = subtree_is_oof(n->parent, sheet, &cache);
            int br_in_cont = cont.id >= 0 && (size_t)cont.id < reg.count &&
                             n->parent == reg.node[cont.id];
            /* A <br> styled display:block is still a line break, not an empty
             * block (Gecko): it never resolves as its own block here. */
            int opens_line = block != n && (pending_break || block != prev_block);
            if (!opens_line || br_oof || br_in_cont) {
                pending_break = 1; br_pending = 1;
                br_block = (block == n) ? prev_block : block;
                continue;
            }
        }

        /* Pre-like blocks (white-space: pre / pre-wrap / pre-line) preserve
         * whitespace: the HTML parser keeps the source tabs and newlines, and
         * page_view must NOT collapse them. CSS tab-size then expands the tabs
         * at paint time (flow_text). Other blocks collapse runs of any
         * whitespace to a single space (the spec). A <pre> tag's UA default
         * of white-space:pre is honored too (a pre with no CSS still preserves
         * whitespace; otherwise the parser keeps tabs that we then collapse). */
        /* UA-defaults for <pre>: white-space:pre to preserve whitespace,
         * font-family:monospace as required by the HTML spec. Both INHERIT: a
         * `<div class=line>` inside the <pre> (editor-rendered code) keeps them,
         * unless the author's cascade already decided white-space on the way. */
        if (ext.white_space == CSS_WS_UNSET && pre_ancestor(n->parent)) {
            ext.white_space = CSS_WS_PRE;
            if (ext.font_family == CSS_FF_UNSET)
                ext.font_family = CSS_FF_MONO;
        }
        int is_pre_like = (ext.white_space == CSS_WS_PRE ||
                           ext.white_space == CSS_WS_PRE_WRAP ||
                           ext.white_space == CSS_WS_PRE_LINE);
        char *collapsed = is_pre_like ? dup_n(raw, raw_len) : collapse_ws(raw, raw_len);
        if (collapsed == NULL) { rc = PV_ERR_OOM; goto cleanup; }
        if (collapsed[0] == '\0' && !br_line) { free(collapsed); continue; }
        mono_generic_size(&ext, &font_scale);

        /* R8: ::before generated content. Emit once per element: check if the
         * text node's parent element has non-empty content_str in its resolved
         * style (the ::before content). We compare directly against the block
         * (most common) and also check the parent inline element. The subtree
         * gate matters: whitespace between block children would otherwise arm
         * markers (and pending ::after) for elements whose only text is gaps --
         * a clearfix `content:"."` firing once per gap shattered float bands.
         * With real text anywhere under the parent the first text node (even a
         * leading gap) still triggers, so position is preserved; fully textless
         * subtrees belong to the entry emission, never here. */
        if (!br_line && n->parent != NULL && n->parent->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *pel = lxb_dom_interface_element(n->parent);
            const css_style *pcs = cached_element_style_ref(pel, sheet, &cache);
            /* A ::before / ::after with a generated BOX of its own (spec/page_view.md
             * "Cajas generadas"): decided once per element (pseudo_memo), and the
             * ::before box is emitted at the element's first text, before it. */
            int pbefore_done = 0, pafter_box = -1, pafter_hidden = 0, pafter_blk = 0;
            if (pcs->content_before_on || pcs->content_after_on) {
                for (int which = CSS_PSEUDO_BEFORE; which <= CSS_PSEUDO_AFTER; ++which) {
                    if (which == CSS_PSEUDO_BEFORE ? !pcs->content_before_on
                                                   : !pcs->content_after_on) continue;
                    const void *pk = pseudo_key(n->parent, which);
                    int verdict;
                    int fresh_pseudo = !pv_ptrmap_get(&pseudo_memo, pk, &verdict);
                    css_style pps;
                    memset(&pps, 0, sizeof pps);
                    if (fresh_pseudo) {
                        pps = cached_pseudo_style(pel, sheet, &cache, which);
                        if (pps.display == CSS_DISP_NONE) verdict = -2;
                        else if (pseudo_generates_box(&pps)) {
                            verdict = pseudo_box_reg(&box_reg, n->parent, which, &pps, bdeco,
                                                     pv_cached_font_px(&cache, n->parent));
                            /* The generated text rides the pseudo's own run (below): the
                             * host's box keeping it too painted a second copy (an absolute
                             * list marker drawn twice). */
                            if (verdict >= 0 && which == CSS_PSEUDO_BEFORE) {
                                box_reg.def[verdict].content_str[0] = '\0';
                                box_reg.def[verdict].content_before_str[0] = '\0';
                                for (size_t bi = 0; bi < box_reg.count; ++bi)
                                    if (box_reg.node[bi] == n->parent) {
                                        box_reg.def[bi].content_str[0] = '\0';
                                        box_reg.def[bi].content_before_str[0] = '\0';
                                        break;
                                    }
                            }
                        }
                        else if (which == CSS_PSEUDO_BEFORE && pcs->content_str[0] != '\0'
                                 && pseudo_inline_box(&pps)) {
                            verdict = pseudo_box_reg(&box_reg, n->parent, which, &pps, bdeco,
                                                     pv_cached_font_px(&cache, n->parent));
                            if (verdict >= 0) {
                                /* The generated text rides the run, as any inline box's
                                 * text does; left on the def too, the painter drew it a
                                 * second time inside the box. */
                                pv_box_def *gd = &box_reg.def[verdict];
                                gd->display = CSS_DISP_INLINE_BOX;
                                gd->content_str[0] = '\0';
                                gd->content_before_str[0] = '\0';
                                gd->content_after_str[0] = '\0';
                                /* Same for the element's own box, if it has one. */
                                for (size_t bi = 0; bi < box_reg.count; ++bi)
                                    if (box_reg.node[bi] == n->parent) {
                                        box_reg.def[bi].content_str[0] = '\0';
                                        box_reg.def[bi].content_before_str[0] = '\0';
                                        break;
                                    }
                            }
                        }
                        else verdict = -1;
                        pv_ptrmap_put(&pseudo_memo, pk, verdict);
                    }
                    if (which == CSS_PSEUDO_AFTER) {
                        pafter_hidden = (verdict == -2);
                        pafter_box = verdict;
                        if (fresh_pseudo) pafter_blk = pseudo_is_block(&pps);
                        continue;
                    }
                    if (verdict == -2) { pbefore_done = 1; continue; }
                    if (verdict < 0) continue;
                    pbefore_done = 1;
                    if (!fresh_pseudo) continue;   /* emitted with the first text */
                    int pblk = pseudo_is_block(&pps), poof = pseudo_is_oof(&pps);
                    int pbrk = (pblk || pending_break || block != prev_block) && !poof;
                    pv_status pst = pv_append(v, PV_TEXT, heading, pbrk, pcs->content_str, NULL);
                    if (pst != PV_OK) { free(collapsed); rc = pst; goto cleanup; }
                    pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                    pv_set_oof(v, poof || subtree_is_oof(n->parent, sheet, &cache));
                    {
                        int gc, gb, gi;
                        pseudo_text_style(&pps, pv_inherited_color(n->parent, sheet, &cache),
                                          bold, italic, &gc, &gb, &gi);
                        pv_set_color(v, gc);
                        pv_set_emphasis(v, gb, gi);
                    }
                    pv_set_indent(v, list_depth);
                    pv_set_text_style(v, align, font_scale, font_abs, line_scale,
                                      text_decoration);
                    annotate_flow_run(v, &reg, &items, &cont, &box);
                    pv_set_text_ext(v, &ext);
                    pv_set_block_id(v, verdict);
                    if (!poof) {
                        /* A block-level generated box ends its line: the element's
                         * own text starts below it. An inline one shares it. */
                        pending_break = pblk;
                        prev_block = block;
                    }
                }
            }
            /* Cheap content check first: the subtree walk below is linear, so it
             * only runs for elements that actually carry generated content. */
            if (((pcs->content_str[0] != '\0' && !pbefore_done)
                 || (pcs->content_after_str[0] != '\0' && !pafter_hidden)
                 || pafter_box >= 0)
                && subtree_has_own_text(n->parent, base, sheet, &cache,
                                        js_enabled, reader, 0)) {
            if (pcs->content_str[0] != '\0' && !pbefore_done) {
                int fresh = 1;
                for (size_t bi = 0; bi < box_reg.count; ++bi) {
                    if (box_reg.node[bi] == n->parent) {
                        if (box_reg.def[bi].content_str[0] == '\0') fresh = 0;
                        else box_reg.def[bi].content_str[0] = '\0';
                        break;
                    }
                }
                if (fresh) {
                    char *content_dup = dup_n(pcs->content_str, strlen(pcs->content_str));
                    if (content_dup == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
                    /* ::before content is the FIRST INLINE CONTENT of its element
                     * (CSS 2.1 12.1), not a block of its own: the marker and the text
                     * it marks share a line. So the generated run takes the block
                     * break -- it is what opens the element's first line -- and the
                     * element's own text must NOT take another, which is what
                     * `prev_block = block` below says. Emitting it as a standalone
                     * block gave every generated marker a row of its own; on
                     * Wikipedia's reference list, where each entry is prefixed by a
                     * `^` backlink marker, that doubled the height of the whole
                     * section. It must also ride the SAME box, indent, container and
                     * text style as the element's text, or the painter reconciles
                     * boxes between the two runs and flushes the line anyway --
                     * splitting them right back apart. */
                    int before_brk = (pending_break || block != prev_block) ? 1 : 0;
                    int before_oof = subtree_is_oof(n->parent, sheet, &cache);
                    before_brk = before_brk && !before_oof;
                    pv_status st = pv_append(v, PV_TEXT, heading, before_brk,
                                             content_dup, NULL);
                    free(content_dup);
                    if (st != PV_OK) { free(collapsed); rc = st; goto cleanup; }
                    pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                    pv_set_oof(v, before_oof);
                    {
                        css_style gps = cached_pseudo_style(pel, sheet, &cache,
                                                            CSS_PSEUDO_BEFORE);
                        int gc, gb, gi;
                        pseudo_text_style(&gps, pv_inherited_color(n->parent, sheet, &cache),
                                          bold, italic, &gc, &gb, &gi);
                        pv_set_color(v, gc);
                        pv_set_emphasis(v, gb, gi);
                    }
                    pv_set_bgcolor(v, pcs->background);
                    pv_set_indent(v, list_depth);
                    pv_set_text_style(v, align, font_scale, font_abs, line_scale,
                                      text_decoration);
                    annotate_flow_run(v, &reg, &items, &cont, &box);
                    pv_set_text_ext(v, &ext);
                    pv_set_block_id(v, bdeco);
                    pending_break = 0;
                    prev_block = block;
                }
            }
                if (after_p.el == NULL && !pafter_hidden
                    && (pcs->content_after_str[0] != '\0' || pafter_box >= 0)) {
                    after_p.text = dup_n(pcs->content_after_str,
                                         strlen(pcs->content_after_str));
                    if (after_p.text == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
                    after_p.el = n->parent;
                    after_p.heading = heading;
                    after_p.box = pafter_box;
                    after_p.brk = pafter_blk;
                    after_p.bdeco = bdeco;
                    after_p.indent = list_depth;
                    after_p.align = align;
                    after_p.font_scale = font_scale;
                    after_p.font_abs = font_abs;
                    after_p.line_scale = line_scale;
                    after_p.text_decoration = text_decoration;
                    {
                        css_style gps = cached_pseudo_style(pel, sheet, &cache,
                                                            CSS_PSEUDO_AFTER);
                        pseudo_text_style(&gps, pv_inherited_color(n->parent, sheet, &cache),
                                          bold, italic, &after_p.color, &after_p.bold,
                                          &after_p.italic);
                    }
                    after_p.cont = cont;
                    after_p.boxinfo = box;
                    after_p.ext = ext;
                }
            }
            }

        /* An out-of-flow text run never breaks the line (spec/page_view.md):
         * it is removed from flow (CSS 2.1 9.7), so neither a block change nor
         * a pending break may flush the band through it. Subtree-wide: the run
         * may sit deep inside an undecorated abspos wrapper, where no box
         * marks the out-of-flow region. */
        int own_oof = subtree_is_oof(n->parent, sheet, &cache);
        /* Whether the run STARTS a block, oof or not: the out-of-flow subtree is laid
         * out on its own, and there blank text that opens a block is no box either. */
        int starts_block = pending_break || (block != prev_block);
        int brk = starts_block && !own_oof;
        int br_cont = brk && pending_break && br_pending
                      && block == br_block && block == prev_block;
        pending_break = 0;
        prev_block = block;

        /* <pre> elements split each source newline into its own run with a
         * block_break, so ASCII art and code blocks render line-by-line.
         * The UA white-space:pre preserves the raw \n chars; here they become
         * structural breaks instead of flowing as one long nowrap line. */
        int is_pre_tag = !br_line && is_pre_like && block != NULL;
        if (is_pre_tag) {
            char *start = collapsed;
            int first = 1;
            while (*start != '\0') {
                char *nl = strchr(start, '\n');
                size_t len = nl ? (size_t)(nl - start) : strlen(start);
                if (len > 0 && start[len - 1] == '\r') --len;

                char *href_dup2 = NULL;
                if (href != NULL) {
                    href_dup2 = dup_n(href, href_len);
                    if (href_dup2 == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
                }
                char *line = dup_n(start, len);
                if (line == NULL) { free(href_dup2); free(collapsed); rc = PV_ERR_OOM; goto cleanup; }

                int line_brk = first ? brk : (brk || !own_oof);
                /* A source newline is a forced break inside the <pre>, not a new block:
                 * only the first line opens it (and collapses its margins). A first
                 * line that follows a newline ending the previous text node of the
                 * same <pre> continues it the same way (br_cont). */
                int line_cont = (!first && line_brk) || (first && br_cont);
                first = 0;
                pv_status st = pv_append(v, href_dup2 != NULL ? PV_LINK : PV_TEXT,
                                         heading, line_brk, line, href_dup2);
                free(line);
                free(href_dup2);
                if (st != PV_OK) { free(collapsed); rc = st; goto cleanup; }

                pv_set_emphasis(v, bold, italic);
                pv_set_indent(v, list_depth);
                pv_set_color(v, fg);
                pv_set_bgcolor(v, bg);
                if (bg >= 0) v->runs[v->count - 1].bg_inline =
                                 bg_from_inline(n->parent, block, sheet, &cache);
                pv_set_text_style(v, align, font_scale, font_abs, line_scale, text_decoration);
                pv_set_container(v, cont.id, cont.display, cont.gap, cont.justify, cont.cols,
                                 cont.wrap, cont.row_gap, cont.align_items);
                pv_set_grid(v, cont.col_w, PV_GRID_TRACKS, cont.col_span);
                pv_set_grid_rows(v, cont.grid_rows);
                pv_set_grid_area(v, cont.grid_row_start, cont.grid_col_start);
                pv_set_cont_box(v, cont.box_id);
                pv_set_flex(v, cont.grow, cont.shrink, cont.basis, cont.order, cont.direction,
                           cont.align_self);
                pv_set_flex_mauto(v, cont.mauto);
                pv_set_justify_self(v, cont.justify_self);
                pv_set_cont_item(v, item_ordinal(&items, cont.id, cont.item));
                link_cont_chain(&reg, &items, &cont);
                pv_set_float(v, cont.float_side, cont.float_id, cont.float_clear,
                         cont.float_ml, cont.float_ml_pct,
                         cont.float_mr, cont.float_mr_pct,
                         cont.float_oid, cont.float_oside,
                         cont.float_oml, cont.float_oml_pct,
                         cont.float_omr, cont.float_omr_pct);
                pv_set_float_w(v, cont.float_w, cont.float_w_pct, cont.float_box, cont.float_ow, cont.float_ow_pct, cont.float_obox);
                pv_set_box(v, box.l, box.r, box.w, box.center, box.mt, box.mb);
                pv_set_ua_tag(v, box.ua);
                pv_set_box_pct(v, box.w_pct, box.l_pct, box.r_pct,
                               box.mt_pct, box.mb_pct);
                pv_set_box_maxw(v, box.mw, box.mw_pct);
                pv_set_block_node(v, box.block_node);
                pv_set_text_ext(v, &ext);
                pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                pv_set_oof(v, own_oof);
                /* A blank source line is an empty line box one strut high (9.4.2); the
                 * empty tail after the last newline is not a line. */
                if (line_cont || len == 0)
                    pv_set_br_line(v, (line_cont ? PV_BR_CONT : 0) |
                                      ((len == 0 && nl != NULL) ? PV_BR_EMPTY : 0));

                if (nl == NULL) break;
                start = nl + 1;
            }
            /* A newline that ENDS the node is still a forced break: the next run of
             * this <pre> (an inline element right after it) starts a new line,
             * exactly like content after a <br>. */
            size_t clen = strlen(collapsed);
            if (clen > 0 && collapsed[clen - 1] == '\n') {
                pending_break = 1; br_pending = 1;
                br_block = block;
            }
            last_was_gap = 0;
            free(collapsed);
            continue;
        }

        /* Prepend the list marker ("* "/"N. ") to the first text run of each <li>,
         * once per item. The marker is plain ASCII text, so it inherits the run's
         * style and needs no special painting; the GUI indents the whole item by
         * list_depth. A run that is only whitespace (e.g. between a nested </ul> and
         * its </li>) carries no content, so it never claims the marker. */
        int has_content = br_line;
        for (const char *c = collapsed; *c != '\0'; ++c) {
            if (*c != ' ') { has_content = 1; break; }
        }
        /* Preserved spaces are not collapsible (CSS Text 3 4.1.1): under pre/pre-wrap
         * a line that opens with indentation keeps it. */
        int ws_kept = (ext.white_space == CSS_WS_PRE || ext.white_space == CSS_WS_PRE_WRAP);
        /* Whitespace-only text inside a heading is source formatting, never content:
         * a heading's visual identity comes from its child elements (links, spans).
         * Emitting an empty heading block for a \n between <h2> and <a> creates
         * a gap equal to the heading's font size + margins that has no text in it,
         * and on article-heavy sites that means dozens of blank lines. */
        if (heading != 0 && !has_content) {
            free(collapsed);
            continue;
        }
        /* CSS 2.1 §17.2.1: whitespace directly inside table structure (between two
         * cells or two rows -- its parent is <table>/<tbody>/<tr>/...) generates no
         * box. HTML routinely puts a newline between </td> and <td>; emitting it as a
         * run splits the table's synthesised grid container item sequence, so the
         * layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-column data table collapses to a 1-column vertical list. Non-whitespace
         * text there is rare (foster-parented by real browsers) and left untouched. */
        if (!has_content && parent_is_table_internal(n, &flowreg)) {
            free(collapsed);
            continue;
        }
        /* CSS anonymous-box rules for whitespace-only text: (a) one that would START
         * a block generates no box at all — each source newline between <div>s used
         * to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);
         * the break stays pending so the block's first real content still opens it.
         * (b) One directly inside a flex/grid container creates no anonymous item
         * even mid-block (source newlines between items must not become columns).
         * A mid-block separator space between two inlines is content and IS emitted;
         * the flowed-table inter-cell separator is appended elsewhere (no break). */
        if (!has_content) {
            int direct_in_cont = cont.id >= 0 && (size_t)cont.id < reg.count &&
                                  n->parent == reg.node[cont.id];
            if (direct_in_cont || ((brk || (own_oof && starts_block)) && !ws_kept)) {
                if (brk) pending_break = 1;
                free(collapsed);
                continue;
            }
        }
        char *marked = NULL;
        if (li != NULL && li != prev_li && has_content && ext.list_style != CSS_LS_NONE
            && li_is_list_item(li, sheet, &cache)) {
            char mk[32];
            list_marker(ordered, li, ext.list_style, mk, sizeof mk);
            size_t ml = strlen(mk), cl = strlen(collapsed);
            if (ml == (size_t)-1 || cl == (size_t)-1) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
            marked = (char *)malloc(ml + cl + 1);
            if (marked == NULL) { free(collapsed); rc = PV_ERR_OOM; goto cleanup; }
            memcpy(marked, mk, ml);
            memcpy(marked + ml, collapsed, cl + 1);
        }
        if (has_content) prev_li = li;
        const char *text_for_run = (marked != NULL) ? marked : collapsed;

        char *href_dup = NULL;
        if (href != NULL) {
            href_dup = dup_n(href, href_len);
            if (href_dup == NULL) { free(collapsed); free(marked); rc = PV_ERR_OOM; goto cleanup; }
        }

        pv_status st = pv_append(v, href_dup != NULL ? PV_LINK : PV_TEXT,
                                 heading, brk, text_for_run, href_dup);
        free(collapsed);
        free(marked);
        free(href_dup);
        if (st != PV_OK) { rc = st; goto cleanup; }
        last_was_gap = 0;
        /* No block break is suppressed inside a float: float_id names ONE floated
         * element, so the blocks inside it (paragraphs, a quote, a trailing <br>
         * line) keep breaking exactly as in flow -- dropping them folded every
         * paragraph of a floated column into one line. Sibling floats are kept
         * side by side by the band layout, not by erasing breaks. */
        pv_set_emphasis(v, bold, italic);
        pv_set_indent(v, list_depth);
        pv_set_color(v, fg);
        pv_set_bgcolor(v, bg);
        if (bg >= 0) v->runs[v->count - 1].bg_inline =
                         bg_from_inline(n->parent, block, sheet, &cache);
        pv_set_text_style(v, align, font_scale, font_abs, line_scale, text_decoration);
        annotate_flow_run(v, &reg, &items, &cont, &box);
                pv_set_text_ext(v, &ext);
                pv_set_block_id(v, bdeco);
                pv_set_node_id(v, pv_node_map_id(&node_map, n->parent));
                pv_set_oof(v, own_oof);
                pv_set_br_line(v, (br_line ? PV_BR_EMPTY : 0) | (br_cont ? PV_BR_CONT : 0));
                br_pending = 0;
                if (br_line) { pending_break = 1; br_pending = 1; br_block = block; }
            }

    /* Box engine (Step D): publish the box tree. box_reg holds one def per
     * box-carrying block in document order (id == index) with parent links resolved
     * during the ancestor walks; copy them into the view in id order. */
    /* A mask covers its element's whole SUBTREE (CSS Masking 1 3): every box below a masked
     * box that declares none of its own inherits it, remembering which box owns the geometry. */
    for (size_t bi = 0; bi < box_reg.count; ++bi) {
        if (box_reg.def[bi].mask_n > 0) continue;
        int up = box_reg.def[bi].parent_id;
        for (int guard = 0; up >= 0 && (size_t)up < box_reg.count && guard < 64; ++guard) {
            const pv_box_def *ad = &box_reg.def[up];
            if (ad->mask_n > 0 && ad->mask_ref1 == 0) {
                box_reg.def[bi].mask_n = ad->mask_n;
                box_reg.def[bi].mask_comp = ad->mask_comp;
                box_reg.def[bi].mask_clip = ad->mask_clip;
                for (int mk = 0; mk < 6; ++mk) box_reg.def[bi].mask_w[mk] = ad->mask_w[mk];
                memcpy(box_reg.def[bi].mask_url, ad->mask_url, PV_BG_URL_MAX);
                for (int mk = 0; mk < PV_MASK_GEO_N; ++mk) box_reg.def[bi].mask_geo[mk] = ad->mask_geo[mk];
                box_reg.def[bi].mask_ref1 = up + 1;
                break;
            }
            up = ad->parent_id;
        }
    }
    for (size_t bi = 0; bi < box_reg.count; ++bi) {
        box_reg.def[bi].node_id = pv_node_map_id(&node_map, box_reg.node[bi]);
        pv_status st = pv_add_box_def(v, &box_reg.def[bi]);
        if (st != PV_OK) { rc = st; goto cleanup; }
    }

    /* Container table (2026-07-31): one def per flex/grid container in document
     * order (id == index == a run's cont_id), with parent_id/parent_item resolved
     * during the ancestor walks. This is what lets the presentation layer lay a
     * nested container out as one item of its parent. */
    for (size_t ci = 0; ci < reg.count; ++ci) {
        pv_status st = pv_add_cont_def(v, &reg.def[ci]);
        if (st != PV_OK) { rc = st; goto cleanup; }
    }

    /* Per-atom word space of MIXED anonymous rows (spec/page_view.md "El espacio entre
     * atomos"): the first run of each recorded item, when its own container is an
     * anonymous row whose gap stayed 0. spaced[] is in emission order, so one forward
     * sweep pairs it with the runs. */
    for (size_t sp = 0, ri = 0; sp < items.nspaced; ++sp) {
        int cid = items.spaced[sp][0], ord = items.spaced[sp][1];
        if (cid < 0 || (size_t)cid >= reg.count || !reg.def[cid].anon_row ||
            reg.def[cid].gap != 0)
            continue;
        size_t k = ri;
        while (k < v->count && !(v->runs[k].cont_id == cid && v->runs[k].cont_item == ord)) ++k;
        if (k == v->count) continue;      /* the item emitted no run of its own level */
        v->runs[k].br_line |= PV_BR_ATOM_SPACE;
        ri = k;
    }

    if (after_p.el != NULL && after_p.text != NULL) {
        const css_style *acs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)after_p.el), sheet, &cache);
        pv_status st = after_pending_emit(v, &reg, &items, &after_p,
                                          pv_node_map_id(&node_map, after_p.el), acs, NULL);
        if (st != PV_OK) { rc = st; goto cleanup; }
    }

    if (forms.count > 0 && append_hidden_controls(v, base, sheet, &cache, &forms, &node_map, js_enabled) != 0) {
        rc = PV_ERR_OOM;
        goto cleanup;
    }

    *out = v;
    forms_free(&forms);
    shc_release(sheet_ref);
    pv_node_map_free(&node_map);
    pv_style_cache_free(&cache);
    pv_ptrmap_free(&pseudo_memo);
    pv_ptrmap_free(&cell_pos);
    box_reg_free(&box_reg);
    cont_reg_free(&reg);
    cont_reg_free(&float_reg);
    free(items.node); free(items.ord); free(items.spaced);
    return PV_OK;

cleanup:
    free(after_p.text);
    forms_free(&forms);
    shc_release(sheet_ref);
    pv_node_map_free(&node_map);
    pv_style_cache_free(&cache);
    pv_ptrmap_free(&pseudo_memo);
    pv_ptrmap_free(&cell_pos);
    box_reg_free(&box_reg);
    cont_reg_free(&reg);
    cont_reg_free(&float_reg);
    free(items.node); free(items.ord); free(items.spaced);
    pv_free(v);
    return rc;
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
    char *style_text = collect_page_css(root, extern_css, extern_len, &style_len);

    int media_w = (viewport_w > 0) ? viewport_w : CSS_MEDIA_DEFAULT_WIDTH;
    pv_root_els roots = find_root_els(root);
    css_media media = { prefers_dark ? 1 : 0, 0, media_w, root_els_match, &roots };
    char *root_scope = collect_root_scope(root);

    css_sheet *sheet = NULL;
    (void)css_parse_logged(style_text, style_len, &media, root_scope, &sheet, log);

    css_free(sheet);
    free(root_scope);
    free(style_text);
    return PV_OK;
}

/* --- getComputedStyle bridge (spec/js_computed_style.md) --- */

struct pv_computed {
    shc_sheet       *sheet_ref;
    const css_sheet *sheet;
};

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
    pc->sheet_ref = acquire_page_sheet(root, extern_css, extern_len, prefers_dark,
                                       viewport_w, sheets);
    pc->sheet = shc_css(pc->sheet_ref);
    return pc;
}

int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    double *font_px, int *inherited_color) {
    if (pc == NULL || native_el == NULL || st == NULL) return -1;
    const lxb_dom_node_t *node = (const lxb_dom_node_t *)native_el;
    if (node->type != LXB_DOM_NODE_TYPE_ELEMENT) return -1;
    pv_style_cache cache;
    if (pv_style_cache_init(&cache) != 0) return -1;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node);
    *st = cached_element_style(el, pc->sheet, &cache);
    if (font_px != NULL) {
        double f = pv_cached_font_px(&cache, node);
        *font_px = (f > 0.0) ? f : CL_INITIAL_FONT_SIZE;
    }
    if (inherited_color != NULL) {
        lxb_dom_element_t *par = pv_parent_element(el);
        *inherited_color = (par != NULL)
            ? inherited_text_color((const lxb_dom_node_t *)par, pc->sheet, &cache) : -1;
    }
    pv_style_cache_free(&cache);
    return 0;
}

void pv_computed_free(pv_computed *pc) {
    if (pc == NULL) return;
    shc_release(pc->sheet_ref);
    free(pc);
}
