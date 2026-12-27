/*
 * dom — implementation: a queryable index over the Lexbor tree owned by an
 * hp_document. Built once, in document order, into integer-addressable node
 * handles plus O(1) by-id/tag/class hash indices and a node->id reverse map.
 *
 * Read-only: queries never execute script and never mutate the tree. The walk
 * is iterative (child/sibling/parent), so attacker-controlled nesting cannot
 * overflow the stack. The index does not own the tree (hp_document does).
 */

#define _POSIX_C_SOURCE 200809L

#include "dom.h"
#include "flat_tree.h"
#include "html_parse.h"
#include "css_chain.h"
#include "css_select.h"
#include "util.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include <lexbor/dom/dom.h>
#include <lexbor/html/html.h>

/* --- small character helpers (no locale dependence) --- */

static int is_ws(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\f' || c == '\r';
}

/* Lowercase s[0..n) into out (NUL-terminated). Fails if it would not fit. */
static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap) {
    if (n + 1 > outcap) return -1;
    for (size_t i = 0; i < n; ++i) {
        int c = (unsigned char)s[i];
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        out[i] = (char)c;
    }
    out[n] = '\0';
    return 0;
}


static size_t ptr_hash(const void *p) {
    uintptr_t x = (uintptr_t)p;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    return (size_t)x;
}

/* --- string multimap: key -> ascending list of node ids --- */

typedef struct sm_entry {
    char        *key;     /* owned */
    size_t       key_len;
    dom_node_id *ids;     /* owned, ascending (document order) */
    size_t       count;
    size_t       cap;
    int          used;
} sm_entry;

typedef struct strmap {
    sm_entry *buckets;
    size_t    cap;        /* power of two, or 0 */
    size_t    size;
} strmap;

static int sm_entry_append(sm_entry *e, dom_node_id id) {
    if (e->count == e->cap) {
        size_t ncap = e->cap ? e->cap * 2 : 4;
        dom_node_id *grown = (dom_node_id *)realloc(e->ids, ncap * sizeof *grown);
        if (grown == NULL) return -1;
        e->ids = grown;
        e->cap = ncap;
    }
    e->ids[e->count++] = id;
    return 0;
}

static int sm_grow(strmap *m) {
    size_t ncap = m->cap ? m->cap * 2 : 16;
    sm_entry *nb = (sm_entry *)calloc(ncap, sizeof *nb);
    if (nb == NULL) return -1;
    size_t nmask = ncap - 1;
    for (size_t k = 0; k < m->cap; ++k) {
        if (!m->buckets[k].used) continue;
        size_t i = (size_t)fnv1a(m->buckets[k].key, m->buckets[k].key_len) & nmask;
        while (nb[i].used) i = (i + 1) & nmask;
        nb[i] = m->buckets[k];
    }
    free(m->buckets);
    m->buckets = nb;
    m->cap = ncap;
    return 0;
}

static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id) {
    if ((m->size + 1) * 4 >= m->cap * 3) {
        if (sm_grow(m) != 0) return -1;
    }
    size_t mask = m->cap - 1;
    size_t i = (size_t)fnv1a(key, klen) & mask;
    while (m->buckets[i].used) {
        sm_entry *e = &m->buckets[i];
        if (e->key_len == klen && memcmp(e->key, key, klen) == 0) {
            return sm_entry_append(e, id);
        }
        i = (i + 1) & mask;
    }
    sm_entry *e = &m->buckets[i];
    if (klen == (size_t)-1) return -1;
    e->key = (char *)malloc(klen + 1);
    if (e->key == NULL) return -1;
    memcpy(e->key, key, klen);
    e->key[klen] = '\0';
    e->key_len = klen;
    e->ids = NULL;
    e->count = 0;
    e->cap = 0;
    e->used = 1;
    m->size++;
    return sm_entry_append(e, id);
}

static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen) {
    if (m->cap == 0) return NULL;
    size_t mask = m->cap - 1;
    size_t i = (size_t)fnv1a(key, klen) & mask;
    while (m->buckets[i].used) {
        const sm_entry *e = &m->buckets[i];
        if (e->key_len == klen && memcmp(e->key, key, klen) == 0) return e;
        i = (i + 1) & mask;
    }
    return NULL;
}

static void sm_free(strmap *m) {
    for (size_t i = 0; i < m->cap; ++i) {
        if (m->buckets[i].used) {
            free(m->buckets[i].key);
            free(m->buckets[i].ids);
        }
    }
    free(m->buckets);
    m->buckets = NULL;
    m->cap = 0;
    m->size = 0;
}

/* --- pointer map: node pointer -> node id --- */

typedef struct pm_entry {
    const void *key;
    dom_node_id id;
    int         used;
} pm_entry;

typedef struct ptrmap {
    pm_entry *buckets;
    size_t    cap;
    size_t    size;
} ptrmap;

static int pm_grow(ptrmap *m) {
    size_t ncap = m->cap ? m->cap * 2 : 16;
    pm_entry *nb = (pm_entry *)calloc(ncap, sizeof *nb);
    if (nb == NULL) return -1;
    size_t nmask = ncap - 1;
    for (size_t k = 0; k < m->cap; ++k) {
        if (!m->buckets[k].used) continue;
        size_t i = ptr_hash(m->buckets[k].key) & nmask;
        while (nb[i].used) i = (i + 1) & nmask;
        nb[i] = m->buckets[k];
    }
    free(m->buckets);
    m->buckets = nb;
    m->cap = ncap;
    return 0;
}

static int pm_put(ptrmap *m, const void *key, dom_node_id id) {
    if ((m->size + 1) * 4 >= m->cap * 3) {
        if (pm_grow(m) != 0) return -1;
    }
    size_t mask = m->cap - 1;
    size_t i = ptr_hash(key) & mask;
    while (m->buckets[i].used) {
        if (m->buckets[i].key == key) { m->buckets[i].id = id; return 0; }
        i = (i + 1) & mask;
    }
    m->buckets[i].key = key;
    m->buckets[i].id = id;
    m->buckets[i].used = 1;
    m->size++;
    return 0;
}

static int pm_get(const ptrmap *m, const void *key, dom_node_id *out) {
    if (m->cap == 0) return 0;
    size_t mask = m->cap - 1;
    size_t i = ptr_hash(key) & mask;
    while (m->buckets[i].used) {
        if (m->buckets[i].key == key) { *out = m->buckets[i].id; return 1; }
        i = (i + 1) & mask;
    }
    return 0;
}

static void pm_free(ptrmap *m) {
    free(m->buckets);
    m->buckets = NULL;
    m->cap = 0;
    m->size = 0;
}

/* --- the index --- */

struct dom_index {
    lxb_dom_node_t      **nodes;    /* arena: id -> element node, in document order */
    size_t                count;
    size_t                cap;      /* capacity of nodes[] (grows when JS creates nodes) */
    lxb_dom_document_t   *document; /* owning document (for title / text-node creation) */
    strmap                by_id;
    strmap                by_tag;
    strmap                by_class;
    ptrmap                rev;      /* node pointer -> id */
    size_t                built;    /* elements of the parsed document; later ids are not in order */
    uint64_t              mutations; /* dom_mutation_count: moved by every tree-changing call */
    lxb_char_t           *text_scratch;     /* last dom_text_content copy, in its doc's pool */
    lxb_dom_document_t   *text_scratch_doc; /* the pool it lives in (the node's owner document) */
    dom_style_ok_fn       style_ok;         /* dom_set_style_gate */
    void                 *style_ctx;
};

/* Iterative pre-order successor within the subtree rooted at root. */
static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root) {
    if (node->first_child != NULL) return node->first_child;
    while (node != root && node->next == NULL) {
        if (node->parent == NULL) return NULL;
        node = node->parent;
    }
    if (node == root) return NULL;
    return node->next;
}

static int valid(const dom_index *idx, dom_node_id n) {
    return idx != NULL && n < idx->count;
}

/* A handle that is an ELEMENT: every element-only operation (tag, attributes,
 * selectors, innerHTML, being a parent) checks this, so a text handle is never
 * cast to an element (spec/dom.md 9). */
static int valid_el(const dom_index *idx, dom_node_id n) {
    return valid(idx, n) && idx->nodes[n]->type == LXB_DOM_NODE_TYPE_ELEMENT;
}

/* Index a single element's id, class tokens and tag name. */
static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id) {
    size_t len = 0;

    const lxb_char_t *idv =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"id", 2, &len);
    if (idv != NULL && len > 0) {
        if (sm_put(&idx->by_id, (const char *)idv, len, id) != 0) return -1;
    }

    const lxb_char_t *cls =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"class", 5, &len);
    if (cls != NULL && len > 0) {
        const char *s = (const char *)cls;
        size_t i = 0;
        while (i < len) {
            while (i < len && is_ws((unsigned char)s[i])) ++i;
            size_t start = i;
            while (i < len && !is_ws((unsigned char)s[i])) ++i;
            if (i > start) {
                if (sm_put(&idx->by_class, s + start, i - start, id) != 0) return -1;
            }
        }
    }

    size_t tlen = 0;
    const lxb_char_t *tag = lxb_dom_element_qualified_name(el, &tlen);
    if (tag != NULL && tlen > 0) {
        char lower[256];
        if (to_lower_buf((const char *)tag, tlen, lower, sizeof lower) == 0) {
            if (sm_put(&idx->by_tag, lower, tlen, id) != 0) return -1;
        }
    }
    return 0;
}

/* --- public: build / free --- */

dom_status dom_build(const hp_document *doc, dom_index **out) {
    if (doc == NULL || out == NULL) return DOM_ERR_NULL_ARG;
    *out = NULL;

    lxb_dom_node_t *root = (lxb_dom_node_t *)hp_document_root(doc);
    if (root == NULL) return DOM_ERR_NULL_ARG;

    size_t n = 0;
    for (lxb_dom_node_t *node = root; node != NULL; node = node_next(node, root)) {
        if (node->type == LXB_DOM_NODE_TYPE_ELEMENT) ++n;
    }

    dom_index *idx = (dom_index *)calloc(1, sizeof *idx);
    if (idx == NULL) return DOM_ERR_OOM;

    idx->count = n;
    idx->cap = n;
    idx->built = n;
    idx->nodes = (n > 0) ? (lxb_dom_node_t **)calloc(n, sizeof *idx->nodes) : NULL;
    if (n > 0 && idx->nodes == NULL) {
        free(idx);
        return DOM_ERR_OOM;
    }

    dom_node_id id = 0;
    for (lxb_dom_node_t *node = root; node != NULL; node = node_next(node, root)) {
        if (node->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (idx->document == NULL) idx->document = node->owner_document;
        idx->nodes[id] = node;
        if (pm_put(&idx->rev, node, id) != 0) goto oom;
        if (index_element(idx, lxb_dom_interface_element(node), id) != 0) goto oom;
        ++id;
    }

    *out = idx;
    return DOM_OK;

oom:
    dom_free(idx);
    return DOM_ERR_OOM;
}

void dom_free(dom_index *idx) {
    if (idx == NULL) return;
    free(idx->nodes);
    sm_free(&idx->by_id);
    sm_free(&idx->by_tag);
    sm_free(&idx->by_class);
    pm_free(&idx->rev);
    free(idx);
}

/* --- public: queries --- */

int dom_quirks(const dom_index *idx) {
    return idx != NULL && idx->document != NULL && idx->document->compat_mode == LXB_DOM_DOCUMENT_CMODE_QUIRKS;
}

uint64_t dom_mutation_count(const dom_index *idx) {
    return (idx != NULL) ? idx->mutations : 0;
}

void dom_set_focus(dom_index *idx, dom_node_id node, int visible) {
    cch_state *s = (idx != NULL) ? cch_state_of(lxb_dom_interface_node(idx->document)) : NULL;
    const void *el = valid(idx, node) ? (const void *)idx->nodes[node] : NULL;
    if (s == NULL || (s->focus == el && s->focus_visible == (visible != 0))) return;
    s->focus = el;
    s->focus_visible = visible != 0;
    ++s->serial;
}

int dom_is_shadow_top(const dom_index *idx, dom_node_id node) { return valid(idx, node) && ft_is_top(idx->nodes[node]); }

void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on) {
    if (!valid(idx, node) || ft_is_top(idx->nodes[node]) == (on != 0)) return;
    ft_mark_top(idx->nodes[node], on);
    idx->mutations++;
}

void dom_note_repaint(dom_index *idx) {
    if (idx != NULL) idx->mutations++;
}

void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off) {
    if (!valid(idx, node) || ft_sheet_off(idx->nodes[node]) == (off != 0)) return;
    size_t tl = 0;
    const char *tag = dom_tag_name(idx, node, &tl);
    if (tag == NULL || !((tl == 5 && memcmp(tag, "style", 5) == 0) || (tl == 4 && memcmp(tag, "link", 4) == 0))) return;
    ft_set_sheet_off(idx->nodes[node], off);
    idx->mutations++;
}

int dom_sheet_off(const dom_index *idx, dom_node_id node) {
    return valid(idx, node) && ft_sheet_off(idx->nodes[node]);
}

size_t dom_node_count(const dom_index *idx) {
    return (idx != NULL) ? idx->count : 0;
}

static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node);

/* 1 when `node` is in the document tree (its topmost ancestor is the document node). The index
 * only ever grows, so a node removed by a script is still registered but must not be found. */
static int node_in_document(const lxb_dom_node_t *node) {
    size_t guard = 0;
    while (node != NULL && node->parent != NULL && guard++ < 1000000u) node = node->parent;
    return node != NULL && node->type == LXB_DOM_NODE_TYPE_DOCUMENT;
}

dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id) {
    if (idx == NULL || id == NULL) return DOM_NODE_NONE;
    const sm_entry *e = sm_find(&idx->by_id, id, strlen(id));
    return (e != NULL && e->count > 0) ? e->ids[0] : DOM_NODE_NONE;
}

int dom_is_connected(const dom_index *idx, dom_node_id node) {
    return idx != NULL && valid_el(idx, node) && node_in_document(idx->nodes[node]);
}

static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only);

dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id) {
    return connected_by_id(idx, id, 0);
}

dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id) {
    return connected_by_id(idx, id, 1);
}

static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only) {
    if (idx == NULL || id == NULL) return DOM_NODE_NONE;
    const sm_entry *e = sm_find(&idx->by_id, id, strlen(id));
    if (e == NULL) return DOM_NODE_NONE;
    dom_node_id first = DOM_NODE_NONE;
    size_t live = 0;
    for (size_t i = 0; i < e->count; ++i) {
        dom_node_id h = e->ids[i];
        if (!valid_el(idx, h) || !node_in_document(idx->nodes[h])) continue;
        if (tree_only && dom_in_shadow_tree(idx, h)) continue;
        if (live++ == 0) first = h;
    }
    if (live <= 1) return first;
    /* Several live elements share the id (invalid HTML, but pages do it): tree order decides. */
    for (lxb_dom_node_t *w = idx->nodes[0]; w != NULL; w = node_next(w, idx->nodes[0])) {
        if (w->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        dom_node_id h = id_of(idx, w);
        if (h == DOM_NODE_NONE) continue;
        for (size_t i = 0; i < e->count; ++i)
            if (e->ids[i] == h && node_in_document(w) && !(tree_only && dom_in_shadow_tree(idx, h))) return h;
    }
    return first;
}

static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap) {
    if (e == NULL) return 0;
    size_t n = e->count < cap ? e->count : cap;
    for (size_t i = 0; i < n; ++i) out[i] = e->ids[i];
    return e->count;
}

size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap) {
    if (idx == NULL || tag == NULL || out == NULL) return 0;
    size_t n = dom_get_by_tag(idx, tag, out, cap), kept = 0;
    if (n > cap) n = cap;
    int moved = 0;
    for (size_t i = 0; i < n; ++i) {
        if (!dom_is_connected(idx, out[i])) continue;
        if (out[i] >= idx->built) moved = 1;
        out[kept++] = out[i];
    }
    /* A script put elements in: tree order is only known by walking it. */
    if (moved && strcspn(tag, " .#[]:>+~,*\\") == strlen(tag)) {
        size_t m = dom_query_selector_all(idx, DOM_NODE_NONE, tag, out, cap);
        if (m <= cap && m > 0) return m;
    }
    return kept;
}

size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *out, size_t cap) {
    if (idx == NULL || tag == NULL) return 0;
    char lower[256];
    size_t tlen = strlen(tag);
    if (to_lower_buf(tag, tlen, lower, sizeof lower) != 0) return 0;
    return copy_ids(sm_find(&idx->by_tag, lower, tlen), out, cap);
}

size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_id *out, size_t cap) {
    if (idx == NULL || cls == NULL) return 0;
    return copy_ids(sm_find(&idx->by_class, cls, strlen(cls)), out, cap);
}

/* --- CSS-selector queries (querySelector / matches / closest) --- */

/* Complex selectors of one list kept on the stack; a longer list goes to the heap, up to the
 * anti-DoS cap (a page's own query never reaches it). */
#define DOM_QS_INLINE_SELECTORS 16
#define DOM_QS_MAX_SELECTORS    4096

/* Reverse lookup: node pointer -> handle, or DOM_NODE_NONE if unindexed. */
static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node) {
    dom_node_id id;
    return pm_get(&idx->rev, node, &id) ? id : DOM_NODE_NONE;
}

/* Parses a selector list "a, b, c" into up to cap css_sel. Splits only on
 * TOP-LEVEL commas (respecting [], () and quotes so `[a="x,y"]` and `:not(a,b)`
 * do not split); each complex selector goes through csel_parse and an
 * unsupported/malformed one is dropped (fail closed) while the rest survive.
 * Returns the number parsed. */
static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap) {
    if (sel == NULL) return 0;
    size_t len = strlen(sel), start = 0, n = 0;
    int br = 0, par = 0;
    char quote = 0;
    for (size_t i = 0; i <= len; ++i) {
        char c = (i < len) ? sel[i] : ',';  /* virtual trailing comma flushes the last */
        if (quote) { if (c == quote) quote = 0; continue; }
        switch (c) {
            case '"': case '\'': quote = c; break;
            case '[': ++br; break;
            case ']': if (br) --br; break;
            case '(': ++par; break;
            case ')': if (par) --par; break;
            case ',':
                if (br == 0 && par == 0) {
                    if (n < cap) {
                        css_sel s;
                        csel_is_alt alts[CSEL_IS_MAX_ALT];
                        size_t nalt = 0;
                        if (csel_expand_is(sel, start, i, alts, CSEL_IS_MAX_ALT, &nalt)) {
                            for (size_t k = 0; k < nalt && n < cap; ++k) {
                                if (!csel_parse(alts[k].text, 0, strlen(alts[k].text), &s))
                                    continue;
                                s.order = (int)n; s.rule = 0;
                                out[n++] = s;
                            }
                        } else if (csel_parse(sel, start, i, &s)) {
                            s.order = (int)n; s.rule = 0;
                            out[n++] = s;
                        }
                    }
                    start = i + 1;
                }
                break;
            default: break;
        }
    }
    return n;
}

/* Nonzero iff element node `cn` matches any selector in the parsed list. */
static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
                            const lxb_dom_node_t *scope) {
    return cch_element_matches_any_in(lxb_dom_interface_element((lxb_dom_node_t *)cn), sels, nsel,
                                      scope != NULL ? lxb_dom_interface_element((lxb_dom_node_t *)scope) : NULL);
}

/* Walks candidate elements under `root` (DOM_NODE_NONE = whole document) in
 * document order, matching against the parsed list. When find_first, returns the
 * first matching handle; otherwise fills out[] up to cap, sets *total to the full
 * count (may exceed cap), and returns DOM_NODE_NONE. */
/* node_next, without entering a shadow root's top-level node below root (it and its subtree are
 * another tree). */
static lxb_dom_node_t *node_next_tree(lxb_dom_node_t *node, const lxb_dom_node_t *root) {
    if (node->first_child != NULL) {
        lxb_dom_node_t *c = node->first_child;
        while (c != NULL && ft_is_top(c)) c = c->next;
        if (c != NULL) return c;
    }
    for (;;) {
        while (node != root && node->next == NULL) {
            if (node->parent == NULL) return NULL;
            node = node->parent;
        }
        if (node == root) return NULL;
        node = node->next;
        if (!ft_is_top(node)) return node;
    }
}

static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,
                           const css_sel *sels, size_t nsel,
                           dom_node_id *out, size_t cap, size_t *total,
                           int find_first, int tree_only) {
    if (total != NULL) *total = 0;
    lxb_dom_node_t *walk_root, *start;
    if (root == DOM_NODE_NONE) {
        if (idx->count == 0) return DOM_NODE_NONE;
        walk_root = idx->nodes[0];                 /* topmost element */
        start = walk_root;                         /* document scope: include it */
    } else {
        if (!valid_el(idx, root)) return DOM_NODE_NONE;
        walk_root = idx->nodes[root];
        start = tree_only ? node_next_tree(walk_root, walk_root)   /* element scope: descendants only */
                          : node_next(walk_root, walk_root);
    }
    size_t cnt = 0;
    for (lxb_dom_node_t *cn = start; cn != NULL;
         cn = tree_only ? node_next_tree(cn, walk_root) : node_next(cn, walk_root)) {
        if (cn->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (!node_matches_any(cn, sels, nsel, root == DOM_NODE_NONE ? NULL : walk_root)) continue;
        dom_node_id id = id_of(idx, cn);
        if (id == DOM_NODE_NONE) continue;         /* unindexed: no handle to expose */
        if (find_first) return id;
        if (cnt < cap) out[cnt] = id;
        ++cnt;
    }
    if (total != NULL) *total = cnt;
    return DOM_NODE_NONE;
}

typedef struct {
    css_sel  small[DOM_QS_INLINE_SELECTORS];
    css_sel *v;
    size_t   n;
} qs_list;

static void qs_list_parse(qs_list *q, const char *selector) {
    q->v = q->small;
    q->n = parse_selector_list(selector, q->small, DOM_QS_INLINE_SELECTORS);
    for (size_t cap = DOM_QS_INLINE_SELECTORS; q->n == cap && cap < DOM_QS_MAX_SELECTORS; ) {
        cap *= 4;
        css_sel *g = (css_sel *)calloc(cap, sizeof *g);
        if (g == NULL) return;
        if (q->v != q->small) free(q->v);
        q->v = g;
        q->n = parse_selector_list(selector, g, cap);
    }
}

static void qs_list_done(qs_list *q) {
    if (q->v != q->small) free(q->v);
}

dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                               const char *selector) {
    if (idx == NULL || selector == NULL) return DOM_NODE_NONE;
    qs_list q;
    qs_list_parse(&q, selector);
    dom_node_id hit = (q.n != 0) ? qs_walk(idx, root, q.v, q.n, NULL, 0, NULL, 1, 0) : DOM_NODE_NONE;
    qs_list_done(&q);
    return hit;
}

dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector) {
    if (idx == NULL || selector == NULL) return DOM_NODE_NONE;
    qs_list q;
    qs_list_parse(&q, selector);
    dom_node_id hit = (q.n != 0) ? qs_walk(idx, root, q.v, q.n, NULL, 0, NULL, 1, 1) : DOM_NODE_NONE;
    qs_list_done(&q);
    return hit;
}

size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,
                                   const char *selector, dom_node_id *out, size_t cap) {
    if (idx == NULL || selector == NULL) return 0;
    qs_list q;
    qs_list_parse(&q, selector);
    size_t total = 0;
    if (q.n != 0) (void)qs_walk(idx, root, q.v, q.n, out, cap, &total, 0, 1);
    qs_list_done(&q);
    return total;
}

int dom_in_shadow_tree(const dom_index *idx, dom_node_id node) {
    if (!valid(idx, node)) return 0;
    for (const lxb_dom_node_t *n = idx->nodes[node]; n != NULL; n = n->parent)
        if (ft_is_top(n)) return 1;
    return 0;
}

size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                              const char *selector, dom_node_id *out, size_t cap) {
    if (idx == NULL || selector == NULL) return 0;
    qs_list q;
    qs_list_parse(&q, selector);
    size_t total = 0;
    if (q.n != 0) (void)qs_walk(idx, root, q.v, q.n, out, cap, &total, 0, 0);
    qs_list_done(&q);
    return total;
}

int dom_matches(const dom_index *idx, dom_node_id node, const char *selector) {
    if (!valid_el(idx, node) || selector == NULL) return 0;
    lxb_dom_node_t *n = idx->nodes[node];
    if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    qs_list q;
    qs_list_parse(&q, selector);
    int hit = node_matches_any(n, q.v, q.n, n);
    qs_list_done(&q);
    return hit;
}

dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const char *selector) {
    if (!valid_el(idx, node) || selector == NULL) return DOM_NODE_NONE;
    qs_list q;
    qs_list_parse(&q, selector);
    dom_node_id hit = DOM_NODE_NONE;
    for (lxb_dom_node_t *p = idx->nodes[node];
         hit == DOM_NODE_NONE && q.n != 0 && p != NULL && p->type == LXB_DOM_NODE_TYPE_ELEMENT; p = p->parent) {
        if (node_matches_any(p, q.v, q.n, idx->nodes[node])) hit = id_of(idx, p);
    }
    qs_list_done(&q);
    return hit;
}

size_t dom_document_position(const dom_index *idx, dom_node_id node) {
    /* Ids are assigned in document order in this read-only build. */
    return valid(idx, node) ? (size_t)node : 0;
}

int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b) {
    if (!valid(idx, a) || !valid(idx, b)) return 0;
    return a < b;
}

dom_node_id dom_node_at(const dom_index *idx, size_t position) {
    if (idx == NULL || position >= idx->count) return DOM_NODE_NONE;
    return (dom_node_id)position;
}

dom_node_id dom_parent(const dom_index *idx, dom_node_id node) {
    if (!valid(idx, node)) return DOM_NODE_NONE;
    lxb_dom_node_t *p = idx->nodes[node]->parent;
    dom_node_id pid;
    if (p != NULL && p->type == LXB_DOM_NODE_TYPE_ELEMENT && pm_get(&idx->rev, p, &pid)) {
        return pid;
    }
    return DOM_NODE_NONE;
}

dom_node_id dom_first_child(const dom_index *idx, dom_node_id node) {
    if (!valid(idx, node)) return DOM_NODE_NONE;
    lxb_dom_node_t *c = idx->nodes[node]->first_child;
    while (c != NULL && c->type != LXB_DOM_NODE_TYPE_ELEMENT) c = c->next;
    dom_node_id cid;
    return (c != NULL && pm_get(&idx->rev, c, &cid)) ? cid : DOM_NODE_NONE;
}

dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node) {
    if (!valid(idx, node)) return DOM_NODE_NONE;
    lxb_dom_node_t *s = idx->nodes[node]->next;
    while (s != NULL && s->type != LXB_DOM_NODE_TYPE_ELEMENT) s = s->next;
    dom_node_id sid;
    return (s != NULL && pm_get(&idx->rev, s, &sid)) ? sid : DOM_NODE_NONE;
}

const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len) {
    if (len != NULL) *len = 0;
    if (!valid_el(idx, node)) return NULL;
    size_t tlen = 0;
    const lxb_char_t *tag =
        lxb_dom_element_qualified_name(lxb_dom_interface_element(idx->nodes[node]), &tlen);
    if (tag == NULL) return NULL;
    if (len != NULL) *len = tlen;
    return (const char *)tag;
}

const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                              const char *name, size_t *len) {
    if (len != NULL) *len = 0;
    if (!valid_el(idx, node) || name == NULL) return NULL;
    lxb_dom_element_t *el = lxb_dom_interface_element(idx->nodes[node]);
    size_t vlen = 0;
    const lxb_char_t *val = lxb_dom_element_get_attribute(el,
        (const lxb_char_t *)name, strlen(name), &vlen);
    if (val != NULL) {
        if (len != NULL) *len = vlen;
        return (const char *)val;
    }
    /* Boolean HTML attributes (checked, disabled, selected, readonly, etc.) are
     * stored by Lexbor with a NULL value pointer (valueless). Check existence via
     * has_attribute and return "" so the caller sees the attribute IS present. */
    if (lxb_dom_element_has_attribute(el, (const lxb_char_t *)name, strlen(name))) {
        if (len != NULL) *len = 0;
        return "";
    }
    return NULL;
}

/* The engine keeps notes about shadow scopes in attributes of this prefix (spec/js_dom.md 7k.1). The
 * page did not write them and is never shown them. */
static const char HOST_MARK[] = "data-fz";

/* Takes ` data-fz?="..."` out of serialized markup, in place; the new length. */
static size_t drop_host_marks(char *s, size_t n) {
    const size_t ml = sizeof HOST_MARK - 1;
    size_t w = 0;
    for (size_t i = 0; i < n;) {
        if (s[i] == ' ' && n - i > ml + 4 && memcmp(s + i + 1, HOST_MARK, ml) == 0 && s[i + ml + 2] == '=' && s[i + ml + 3] == '"') {
            const char *q = memchr(s + i + ml + 4, '"', n - i - ml - 4);
            if (q != NULL) { i = (size_t)(q - s) + 1; continue; }
        }
        s[w++] = s[i++];
    }
    s[w] = '\0';
    return w;
}

size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           const char **names, size_t *lens, size_t cap) {
    if (!valid_el(idx, node)) return 0;
    lxb_dom_element_t *el = lxb_dom_interface_element(idx->nodes[node]);
    size_t count = 0;
    for (lxb_dom_attr_t *attr = lxb_dom_element_first_attribute(el);
         attr != NULL; attr = lxb_dom_element_next_attribute(attr)) {
        size_t nlen = 0;
        const lxb_char_t *nm = lxb_dom_attr_qualified_name(attr, &nlen);
        if (nm != NULL && nlen >= sizeof HOST_MARK - 1 && memcmp(nm, HOST_MARK, sizeof HOST_MARK - 1) == 0) continue;
        if (nm != NULL && count < cap) {
            names[count] = (const char *)nm;
            if (lens != NULL) lens[count] = nlen;
        }
        count++;
    }
    return count;
}

/* Shadow content mirrored under a host (flat_tree.h) is another tree: a host's text and markup are
 * its light tree's (DOM 4.4, HTML 8.5). The mirrored top-level nodes of the subtree are taken out,
 * the ordinary Lexbor path runs, and they go back where they were (reverse order, so each one's
 * recorded next sibling is already back). A subtree without them is untouched. */
typedef struct { lxb_dom_node_t *n, *parent, *next; } top_slot;

static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count) {
    *out = NULL;
    *count = 0;
    size_t cap = 0;
    lxb_dom_node_t *c = root->first_child;
    while (c != NULL) {
        if (ft_is_top(c)) {
            if (*count == cap) {
                size_t ncap = cap ? cap * 2 : 8;
                if (ncap > SIZE_MAX / sizeof **out) return -1;
                top_slot *g = (top_slot *)realloc(*out, ncap * sizeof **out);
                if (g == NULL) return -1;
                *out = g;
                cap = ncap;
            }
            (*out)[(*count)++] = (top_slot){ c, c->parent, c->next };
            lxb_dom_node_t *skip = c;               /* its subtree goes with it */
            while (skip != root && skip->next == NULL) skip = skip->parent;
            c = (skip == root) ? NULL : skip->next;
            continue;
        }
        c = node_next(c, root);
        if (c == root) c = NULL;
    }
    for (size_t i = 0; i < *count; ++i) lxb_dom_node_remove((*out)[i].n);
    return 0;
}

static void tops_restore(top_slot *t, size_t count) {
    for (size_t i = count; i-- > 0;) {
        if (t[i].next != NULL) lxb_dom_node_insert_before(t[i].next, t[i].n);
        else lxb_dom_node_insert_child(t[i].parent, t[i].n);
    }
    free(t);
}

const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len) {
    if (len != NULL) *len = 0;
    if (!valid(idx, node)) return NULL;
    top_slot *t = NULL;
    size_t n = 0;
    if (tops_take(idx->nodes[node], &t, &n) != 0) { free(t); return NULL; }
    if (n == 0) { free(t); return dom_text_content(idx, node, len); }
    /* Either a copy in the scratch or a borrowed text child: both outlive the restore (nothing is freed). */
    const char *r = dom_text_content(idx, node, len);
    tops_restore(t, n);
    return r;
}

const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len) {
    if (len != NULL) *len = 0;
    if (!valid(idx, node)) return NULL;
    lxb_dom_node_t *n = idx->nodes[node];
    /* A lone text child is the whole answer: borrow it, no copy (every <style>, most leaves). */
    lxb_dom_node_t *c = n->first_child;
    if (c != NULL && c->next == NULL && c->type == LXB_DOM_NODE_TYPE_TEXT) {
        const lexbor_str_t *d = &lxb_dom_interface_text(c)->char_data.data;
        if (len != NULL) *len = d->length;
        return (d->data != NULL) ? (const char *)d->data : "";
    }
    /* Lexbor copies the text into the owner document's pool on every call: release the previous
     * copy first, or each read leaks one (spec/dom.md 12). */
    if (idx->text_scratch != NULL && idx->text_scratch_doc != NULL)
        lxb_dom_document_destroy_text(idx->text_scratch_doc, idx->text_scratch);
    idx->text_scratch = NULL;
    idx->text_scratch_doc = NULL;
    size_t tl = 0;
    lxb_char_t *t = lxb_dom_node_text_content(n, &tl);
    if (t == NULL) return NULL;
    idx->text_scratch = t;
    idx->text_scratch_doc = n->owner_document;
    if (len != NULL) *len = tl;
    return (const char *)t;
}

const char *dom_document_title(const dom_index *idx, size_t *len) {
    if (len != NULL) *len = 0;
    if (idx == NULL || idx->document == NULL) return NULL;
    size_t tl = 0;
    const lxb_char_t *t =
        lxb_html_document_title((lxb_html_document_t *)idx->document, &tl);
    if (t == NULL) return NULL;
    if (len != NULL) *len = tl;
    return (const char *)t;
}

/* --- mutation (live JS) --- */

dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                                const char *text, size_t len) {
    if (idx != NULL) idx->mutations++;
    if (!valid(idx, node)) return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *el = idx->nodes[node];
    if (el->type == LXB_DOM_NODE_TYPE_TEXT || el->type == LXB_DOM_NODE_TYPE_COMMENT
        || el->type == LXB_DOM_NODE_TYPE_CDATA_SECTION) {
        lxb_dom_character_data_t *cd = lxb_dom_interface_character_data(el);
        lxb_status_t st = lxb_dom_character_data_replace(cd,
            (const lxb_char_t *)(text != NULL ? text : ""), text != NULL ? len : 0,
            0, cd->data.length);
        return (st == LXB_STATUS_OK) ? DOM_OK : DOM_ERR_OOM;
    }
    if (el->type != LXB_DOM_NODE_TYPE_ELEMENT) return DOM_ERR_NULL_ARG;

    /* Detach (not destroy) every child so any index handle into the removed subtree
     * stays a valid pointer (it just leaves the rendered tree). A mirrored shadow node is not a
     * child of the host (flat_tree.h): it stays, and the new text goes before it. */
    lxb_dom_node_t *c = el->first_child, *first_top = NULL;
    while (c != NULL) {
        lxb_dom_node_t *next = c->next;
        if (ft_is_top(c)) { if (first_top == NULL) first_top = c; }
        else lxb_dom_node_remove(c);
        c = next;
    }

    if (text != NULL && len > 0) {
        if (el->owner_document == NULL) return DOM_ERR_INTERNAL;
        lxb_dom_text_t *t =
            lxb_dom_document_create_text_node(el->owner_document,
                                              (const lxb_char_t *)text, len);
        if (t == NULL) return DOM_ERR_OOM;
        if (first_top != NULL) lxb_dom_node_insert_before(first_top, lxb_dom_interface_node(t));
        else lxb_dom_node_insert_child(el, lxb_dom_interface_node(t));
    }
    return DOM_OK;
}

dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len) {
    if (idx != NULL) idx->mutations++;
    if (idx == NULL || idx->document == NULL) return DOM_ERR_NULL_ARG;
    lxb_status_t s =
        lxb_html_document_title_set((lxb_html_document_t *)idx->document,
                                    (const lxb_char_t *)(text != NULL ? text : ""), len);
    return (s == LXB_STATUS_OK) ? DOM_OK : DOM_ERR_INTERNAL;
}

/* --- DOM construction (live JS) --- */

/* Appends an element node to the index, assigning the next handle. */
static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id) {
    if (idx->count >= DOM_MAX_HANDLES) return DOM_ERR_OOM;   /* fail closed (spec 9) */
    if (idx->count == idx->cap) {
        size_t ncap = idx->cap ? idx->cap * 2 : 8;
        lxb_dom_node_t **grown =
            (lxb_dom_node_t **)realloc(idx->nodes, ncap * sizeof *grown);
        if (grown == NULL) return DOM_ERR_OOM;
        idx->nodes = grown;
        idx->cap = ncap;
    }
    dom_node_id id = (dom_node_id)idx->count;
    idx->nodes[id] = node;
    if (pm_put(&idx->rev, node, id) != 0) return DOM_ERR_OOM;
    idx->count++;
    *out_id = id;
    return DOM_OK;
}

static dom_status created(dom_index *idx, lxb_dom_element_t *el, const char *lower, size_t tlen, dom_node_id *out_id) {
    if (el == NULL) return DOM_ERR_OOM;
    dom_node_id id;
    dom_status s = idx_push(idx, lxb_dom_interface_node(el), &id);
    if (s != DOM_OK) return s;
    (void)sm_put(&idx->by_tag, lower, tlen, id); /* queryable via getByTag */
    *out_id = id;
    return DOM_OK;
}

dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id) {
    return dom_create_element_ns(idx, DOM_NS_HTML, tag, out_id);
}

dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id) {
    static const char SVG[] = "http://www.w3.org/2000/svg", MATHML[] = "http://www.w3.org/1998/Math/MathML";
    if (idx == NULL || tag == NULL || out_id == NULL || idx->document == NULL)
        return DOM_ERR_NULL_ARG;
    size_t tlen = strlen(tag);
    char lower[256];
    if (tlen == 0 || to_lower_buf(tag, tlen, lower, sizeof lower) != 0)
        return DOM_ERR_NULL_ARG;
    if (ns == DOM_NS_HTML)
        return created(idx, lxb_dom_document_create_element(idx->document, (const lxb_char_t *)lower, tlen, NULL),
                       lower, tlen, out_id);
    const char *uri = ns == DOM_NS_SVG ? SVG : MATHML;
    return created(idx, lxb_dom_element_create(idx->document, (const lxb_char_t *)tag, tlen,
                                               (const lxb_char_t *)uri, strlen(uri), NULL, 0, NULL, 0, false),
                   lower, tlen, out_id);
}

dom_ns dom_namespace(const dom_index *idx, dom_node_id node) {
    if (!valid_el(idx, node)) return DOM_NS_HTML;
    uintptr_t ns = idx->nodes[node]->ns;
    return ns == LXB_NS_SVG ? DOM_NS_SVG : ns == LXB_NS_MATH ? DOM_NS_MATHML : DOM_NS_HTML;
}

dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, parent) || !valid(idx, child) || parent == child)
        return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *p = idx->nodes[parent];
    lxb_dom_node_t *c = idx->nodes[child];
    /* Reject a cycle: child must not be an ancestor of parent (would loop the walk). */
    for (lxb_dom_node_t *a = p; a != NULL; a = a->parent) {
        if (a == c) return DOM_ERR_NULL_ARG;
    }
    lxb_dom_node_remove(c);          /* detach from any current position */
    lxb_dom_node_insert_child(p, c); /* append as last child */
    return DOM_OK;
}

dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, parent) || !valid(idx, child)) return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *c = idx->nodes[child];
    if (c->parent != idx->nodes[parent]) return DOM_ERR_NULL_ARG;
    lxb_dom_node_remove(c); /* detach; node stays valid in the index */
    return DOM_OK;
}

dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const char *name, const char *value) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, node) || name == NULL) return DOM_ERR_NULL_ARG;
    const char *v = (value != NULL) ? value : "";
    size_t nl = strlen(name), vl = strlen(v);

    lxb_dom_attr_t *a =
        lxb_dom_element_set_attribute(lxb_dom_interface_element(idx->nodes[node]),
                                      (const lxb_char_t *)name, nl,
                                      (const lxb_char_t *)v, vl);
    if (a == NULL) return DOM_ERR_OOM;

    /* Keep id/class lookups working for dynamically-set attributes. */
    if (nl == 2 && (name[0] | 0x20) == 'i' && (name[1] | 0x20) == 'd' && vl > 0) {
        (void)sm_put(&idx->by_id, v, vl, node);
    } else if (nl == 5 && (name[0] | 0x20) == 'c' && (name[1] | 0x20) == 'l' &&
               (name[2] | 0x20) == 'a' && (name[3] | 0x20) == 's' &&
               (name[4] | 0x20) == 's') {
        size_t i = 0;
        while (i < vl) {
            while (i < vl && is_ws((unsigned char)v[i])) ++i;
            size_t start = i;
            while (i < vl && !is_ws((unsigned char)v[i])) ++i;
            if (i > start) (void)sm_put(&idx->by_class, v + start, i - start, node);
        }
    }
    return DOM_OK;
}

dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, node) || name == NULL) return DOM_ERR_NULL_ARG;
    lxb_status_t st =
        lxb_dom_element_remove_attribute(lxb_dom_interface_element(idx->nodes[node]),
                                         (const lxb_char_t *)name, strlen(name));
    return (st == LXB_STATUS_OK) ? DOM_OK : DOM_ERR_INTERNAL;
}

/* Indexes the element subtree rooted at sub (sub included), in pre-order. */
static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub) {
    for (lxb_dom_node_t *w = sub; w != NULL; w = node_next(w, sub)) {
        if (w->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        dom_node_id id;
        if (idx_push(idx, w, &id) != DOM_OK) return DOM_ERR_OOM;
        if (index_element(idx, lxb_dom_interface_element(w), id) != 0) return DOM_ERR_OOM;
    }
    return DOM_OK;
}

void dom_set_style_gate(dom_index *idx, dom_style_ok_fn ok, void *ctx) {
    if (idx == NULL) return;
    idx->style_ok = ok;
    idx->style_ctx = ctx;
}

dom_status dom_write_attribute(dom_index *idx, dom_node_id node, const char *name, const char *value) {
    if (idx != NULL && idx->style_ok != NULL && name != NULL && value != NULL && strcasecmp(name, "style") == 0
        && !idx->style_ok(idx->style_ctx, value, strlen(value))) value = "";
    return dom_set_attribute(idx, node, name, value);
}

/* The style attributes of a parsed fragment, before it is part of the document. */
static int gate_styles(const dom_index *idx, lxb_dom_node_t *root) {
    if (idx->style_ok == NULL) return 0;
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        size_t len = 0;
        const lxb_char_t *s = lxb_dom_element_get_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"style", 5, &len);
        if (s == NULL || len == 0 || idx->style_ok(idx->style_ctx, (const char *)s, len)) continue;
        if (lxb_dom_element_set_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"style", 5,
                                          (const lxb_char_t *)"", 0) == NULL) return -1;
    }
    return 0;
}

dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              const char *html, size_t len) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, node)) return DOM_ERR_NULL_ARG;
    if (idx->document == NULL) return DOM_ERR_INTERNAL;
    lxb_dom_node_t *el = idx->nodes[node];

    lxb_dom_node_t *frag =
        lxb_html_document_parse_fragment((lxb_html_document_t *)idx->document,
                                         lxb_dom_interface_element(el),
                                         (const lxb_char_t *)(html != NULL ? html : ""),
                                         len);
    if (frag == NULL || gate_styles(idx, frag) != 0) return DOM_ERR_OOM;

    /* Detach (not destroy) the current children: any index handle into them stays valid. */
    lxb_dom_node_t *c = el->first_child;
    while (c != NULL) {
        lxb_dom_node_t *next = c->next;
        lxb_dom_node_remove(c);
        c = next;
    }

    /* Move each parsed top-level node into el and index its (new) element subtree. */
    lxb_dom_node_t *child = frag->first_child;
    while (child != NULL) {
        lxb_dom_node_t *next = child->next;
        lxb_dom_node_remove(child);
        lxb_dom_node_insert_child(el, child);
        dom_status s = index_subtree(idx, child);
        if (s != DOM_OK) return s;
        child = next;
    }
    return DOM_OK;
}

/* Accumulator for innerHTML serialization using a chain of fixed-size blocks.
 * When one block fills up, a new one is allocated and linked — no single
 * contiguous allocation cap (anti-DoS is OOM from malloc, not an arbitrary cap).
 * Blocks are freed by freeing the chain head. */
#define IH_BLOCK_SIZE ((size_t)(64u * 1024u))  /* 64 KiB per block */

typedef struct ih_block {
    struct ih_block *next;
    char             data[IH_BLOCK_SIZE];
} ih_block;

typedef struct ih_acc {
    ih_block *head;       /* first block (freed to free all) */
    ih_block *cur;        /* current block being written to */
    size_t    pos;        /* write position within cur->data */
    size_t    total;      /* total bytes written (sum of all blocks) */
    int       overflow;
} ih_acc;

static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx) {
    ih_acc *a = (ih_acc *)ctx;
    if (a->overflow) return LXB_STATUS_ERROR;
    const char *src = (const char *)data;
    while (len > 0) {
        if (a->cur == NULL || a->pos >= IH_BLOCK_SIZE) {
            ih_block *b = (ih_block *)calloc(1, sizeof(ih_block));
            if (b == NULL) { a->overflow = 1; return LXB_STATUS_ERROR; }
            if (a->head == NULL) {
                a->head = b;
            } else {
                a->cur->next = b;
            }
            a->cur = b;
            a->pos = 0;
        }
        size_t room = IH_BLOCK_SIZE - a->pos;    /* > 0 here: every turn of the loop advances */
        size_t copy = (len < room) ? len : room;
        memcpy(a->cur->data + a->pos, src, copy);
        a->pos += copy;
        src += copy;
        len -= copy;
        a->total += copy;
    }
    return LXB_STATUS_OK;
}

static void ih_free(ih_acc *a) {
    ih_block *b = a->head;
    while (b != NULL) {
        ih_block *n = b->next;
        free(b);
        b = n;
    }
    a->head = NULL; a->cur = NULL; a->pos = 0; a->total = 0;
}

/* Flattens the chain into a single contiguous malloc'd NUL-terminated buffer.
 * Returns NULL on allocation failure (caller must still call ih_free). */
static char *ih_flatten(ih_acc *a) {
    if (a->head == NULL) return NULL;
    if (a->total == (size_t)-1) return NULL;
    char *buf = (char *)malloc(a->total + 1u);
    if (buf == NULL) return NULL;
    char *p = buf;
    for (ih_block *b = a->head; b != NULL; b = b->next) {
        size_t n = (b == a->cur) ? a->pos : IH_BLOCK_SIZE;
        memcpy(p, b->data, n);
        p += n;
    }
    buf[a->total] = '\0';
    return buf;
}

dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                              char **out, size_t *out_len) {
    if (out != NULL) *out = NULL;
    if (out_len != NULL) *out_len = 0;
    if (!valid_el(idx, node) || out == NULL || out_len == NULL) return DOM_ERR_NULL_ARG;

    top_slot *tops = NULL;
    size_t ntops = 0;
    if (tops_take(idx->nodes[node], &tops, &ntops) != 0) { free(tops); return DOM_ERR_OOM; }
    ih_acc a = { NULL, NULL, 0, 0, 0 };
    lxb_status_t st = lxb_html_serialize_deep_cb(idx->nodes[node], ih_append, &a);
    tops_restore(tops, ntops);
    size_t total = a.total;
    int ov = a.overflow;
    if (st != LXB_STATUS_OK || total == 0) {
        ih_free(&a);
        if (!ov && total == 0) {
            /* No content serialized and no error: empty element, return empty string. */
            *out = (char *)malloc(1u);
            if (*out == NULL) return DOM_ERR_OOM;
            *out[0] = '\0';
            *out_len = 0;
            return DOM_OK;
        }
        return DOM_ERR_OOM;
    }
    char *buf = ih_flatten(&a);
    ih_free(&a);
    if (buf == NULL) return DOM_ERR_OOM;
    *out = buf;
    *out_len = drop_host_marks(buf, total);
    return DOM_OK;
}

dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
                             dom_node_id ref) {
    if (idx != NULL) idx->mutations++;
    if (ref == DOM_NODE_NONE) return dom_append_child(idx, parent, child);
    if (!valid_el(idx, parent) || !valid(idx, child) || !valid(idx, ref) || parent == child)
        return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *p = idx->nodes[parent];
    lxb_dom_node_t *c = idx->nodes[child];
    lxb_dom_node_t *r = idx->nodes[ref];
    if (r->parent != p) return DOM_ERR_NULL_ARG;
    for (lxb_dom_node_t *a = p; a != NULL; a = a->parent)   /* same cycle rule as append */
        if (a == c) return DOM_ERR_NULL_ARG;
    if (c == r) return DOM_OK;
    lxb_dom_node_remove(c);
    lxb_dom_node_insert_before(r, c);
    return DOM_OK;
}

dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id) {
    if (out_id == NULL || !valid(idx, node)) return DOM_ERR_NULL_ARG;
    *out_id = DOM_NODE_NONE;
    lxb_dom_node_t *c = lxb_dom_node_clone(idx->nodes[node], deep != 0);
    if (c == NULL) return DOM_ERR_OOM;
    for (lxb_dom_node_t *n = c; n != NULL;) {   /* a copy belongs to no shadow root */
        ft_mark_top(n, 0);
        if (n->first_child != NULL) { n = n->first_child; continue; }
        while (n != c && n->next == NULL) n = n->parent;
        n = (n == c) ? NULL : n->next;
    }
    /* Index every cloned element (the clone root first, pre-order) so page script can
     * address the copies; the clone stays detached until inserted. */
    if (index_subtree(idx, c) != DOM_OK) return DOM_ERR_OOM;
    dom_node_id id;
    if (!pm_get(&idx->rev, c, &id) && idx_push(idx, c, &id) != DOM_OK) return DOM_ERR_OOM;
    *out_id = id;
    return DOM_OK;
}

dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
                             dom_place where, dom_node_id ref) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, src) || !valid_el(idx, parent)) return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *s = idx->nodes[src];
    lxb_dom_node_t *p = idx->nodes[parent];
    lxb_dom_node_t *r = NULL;
    if (where == DOM_BEFORE_REF || where == DOM_AFTER_REF) {
        if (!valid(idx, ref)) return DOM_ERR_NULL_ARG;
        r = idx->nodes[ref];
        if (r->parent != p) return DOM_ERR_NULL_ARG;
    } else if (where != DOM_AT_END && where != DOM_AT_START) {
        return DOM_ERR_NULL_ARG;
    }
    for (lxb_dom_node_t *a = p; a != NULL; a = a->parent)   /* parent inside src => cycle */
        if (a == s) return DOM_ERR_NULL_ARG;
    /* Normalise to "insert before anchor" (NULL anchor = append). */
    lxb_dom_node_t *anchor = NULL;
    if (where == DOM_AT_START) anchor = p->first_child;
    else if (where == DOM_BEFORE_REF) anchor = r;
    else if (where == DOM_AFTER_REF) anchor = r->next;
    lxb_dom_node_t *c = s->first_child;
    while (c != NULL) {
        lxb_dom_node_t *next = c->next;
        lxb_dom_node_remove(c);
        if (anchor != NULL) lxb_dom_node_insert_before(anchor, c);
        else lxb_dom_node_insert_child(p, c);
        c = next;
    }
    return DOM_OK;
}

/* --- text and comment nodes (spec/dom.md 9) --- */

static int char_kind(const lxb_dom_node_t *n) {
    switch (n->type) {
    case LXB_DOM_NODE_TYPE_ELEMENT:       return DOM_KIND_ELEMENT;
    case LXB_DOM_NODE_TYPE_TEXT:
    case LXB_DOM_NODE_TYPE_CDATA_SECTION: return DOM_KIND_TEXT;
    case LXB_DOM_NODE_TYPE_COMMENT:       return DOM_KIND_COMMENT;
    default:                              return DOM_KIND_NONE;
    }
}

/* Handle for a node of the navigable set, registering it on first sight. */
static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n) {
    if (n == NULL) return DOM_NODE_NONE;
    dom_node_id id;
    if (pm_get(&idx->rev, n, &id)) return id;
    if (char_kind(n) == DOM_KIND_NONE) return DOM_NODE_NONE;
    return (idx_push(idx, n, &id) == DOM_OK) ? id : DOM_NODE_NONE;
}

int dom_node_kind(const dom_index *idx, dom_node_id node) {
    return valid(idx, node) ? char_kind(idx->nodes[node]) : DOM_KIND_NONE;
}

dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last) {
    if (!valid_el(idx, node)) return DOM_NODE_NONE;
    lxb_dom_node_t *c = last ? idx->nodes[node]->last_child : idx->nodes[node]->first_child;
    while (c != NULL && char_kind(c) == DOM_KIND_NONE) c = last ? c->prev : c->next;
    return handle_of(idx, c);
}

dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev) {
    if (!valid(idx, node)) return DOM_NODE_NONE;
    lxb_dom_node_t *s = prev ? idx->nodes[node]->prev : idx->nodes[node]->next;
    while (s != NULL && char_kind(s) == DOM_KIND_NONE) s = prev ? s->prev : s->next;
    return handle_of(idx, s);
}

/* Tree-local navigation (spec/js_dom.md 7k.3): a shadow root's top-level nodes are mirrored under
 * the host to be painted, but in the DOM they are not its children; a node's siblings are the ones
 * of its own tree. The plain functions above keep piercing for the engine's own walks. */
static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b) {
    return ft_is_top(a) == ft_is_top(b);
}

/* The first node from c (walking back or forward) that is in the host's own tree and of the asked kind. */
static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements) {
    while (c != NULL && (ft_is_top(c) || (elements ? c->type != LXB_DOM_NODE_TYPE_ELEMENT
                                                   : char_kind(c) == DOM_KIND_NONE)))
        c = back ? c->prev : c->next;
    return c;
}

dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements) {
    if (!valid_el(idx, node)) return DOM_NODE_NONE;
    lxb_dom_node_t *c = last ? idx->nodes[node]->last_child : idx->nodes[node]->first_child;
    return handle_of(idx, tree_step(c, last, elements));
}

uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements) {
    uint32_t n = 0;
    for (dom_node_id c = dom_tree_child_node(idx, node, 0, elements); c != DOM_NODE_NONE && n < UINT32_MAX;
         c = dom_tree_sibling_node(idx, c, 0, elements)) ++n;
    return n;
}

dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements) {
    if (!valid(idx, node)) return DOM_NODE_NONE;
    const lxb_dom_node_t *me = idx->nodes[node];
    lxb_dom_node_t *s = prev ? me->prev : me->next;
    for (;;) {
        while (s != NULL && !same_tree(s, me)) s = prev ? s->prev : s->next;
        if (s == NULL) return DOM_NODE_NONE;
        if (elements ? s->type == LXB_DOM_NODE_TYPE_ELEMENT : char_kind(s) != DOM_KIND_NONE) break;
        s = prev ? s->prev : s->next;
    }
    return handle_of(idx, s);
}

dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
                                dom_node_id *out_id) {
    if (idx == NULL || out_id == NULL || idx->document == NULL) return DOM_ERR_NULL_ARG;
    if (kind != DOM_KIND_TEXT && kind != DOM_KIND_COMMENT) return DOM_ERR_NULL_ARG;
    *out_id = DOM_NODE_NONE;
    const lxb_char_t *t = (const lxb_char_t *)(text != NULL ? text : "");
    if (text == NULL) len = 0;
    lxb_dom_node_t *n = (kind == DOM_KIND_TEXT)
        ? lxb_dom_interface_node(lxb_dom_document_create_text_node(idx->document, t, len))
        : lxb_dom_interface_node(lxb_dom_document_create_comment(idx->document, t, len));
    if (n == NULL) return DOM_ERR_OOM;
    return idx_push(idx, n, out_id);
}

dom_node_id dom_handle_of_native(dom_index *idx, const void *native) {
    if (idx == NULL || native == NULL) return DOM_NODE_NONE;
    /* The index owns mutable nodes; the caller only holds them const. */
    return handle_of(idx, (lxb_dom_node_t *)(uintptr_t)native);
}

const void *dom_native_node(const dom_index *idx, dom_node_id node) {
    return valid_el(idx, node) ? (const void *)idx->nodes[node] : NULL;
}

dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, tmpl) || !valid_el(idx, holder) || tmpl == holder) return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *t = idx->nodes[tmpl];
    if (t->local_name != LXB_TAG_TEMPLATE || t->ns != LXB_NS_HTML) return DOM_ERR_NULL_ARG;
    lxb_dom_document_fragment_t *frag = lxb_html_interface_template(t)->content;
    if (frag == NULL) return DOM_OK;
    lxb_dom_node_t *h = idx->nodes[holder];
    lxb_dom_node_t *c = lxb_dom_interface_node(frag)->first_child;
    while (c != NULL) {
        lxb_dom_node_t *next = c->next;
        lxb_dom_node_remove(c);
        lxb_dom_node_insert_child(h, c);
        c = next;
    }
    return DOM_OK;
}

dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node) {
    if (idx != NULL) idx->mutations++;
    if (!valid_el(idx, node)) return DOM_ERR_NULL_ARG;
    lxb_dom_node_t *n = idx->nodes[node];
    if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) return DOM_ERR_NULL_ARG;
    lxb_dom_interface_element(n)->custom_state = LXB_DOM_ELEMENT_CUSTOM_STATE_CUSTOM;
    return DOM_OK;
}
