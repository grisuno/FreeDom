/*
 * css_chain — lexbor-DOM -> css_element chain builder + author-style resolution
 * for one element. See include/css_chain.h, spec/css_chain.md. Split out of
 * page_view (anti-monolith clause).
 */

#include "css_chain.h"
#include "flat_tree.h"
#include "css_select.h"

#include <stdlib.h>
#include <string.h>

/* Bounds for the element selector inputs handed to css_resolve (anti-DoS; an
 * over-long token simply does not match, which fails closed). */
#define CCH_TAG_MAX     64u
#define CCH_ID_MAX      128u
#define CCH_CLASS_BUF   256u   /* inline class storage; longer lists spill to the heap */
#define CCH_MAX_CLASSES 16     /* inline class slots; more spill to the heap */
/* Anti-DoS bound on one element's class list once it spills: a real page tops out
 * in the low thousands of bytes (CSS Modules, Tailwind), never this. */
#define CCH_CLASS_SPILL_MAX (64u * 1024u)
#define CCH_MAX_ATTRS   16     /* inline attribute slots for [attr] selectors; more spill to the heap */
#define CCH_ATTR_BUF    512u   /* inline bytes for attr names+values; a longer list spills */
#define CCH_ATTR_SPILL_MAX ((size_t)4 * 1024 * 1024)   /* anti-DoS: one value past this is skipped alone */

/* One element's selector inputs (tag/id/classes) plus its css_element view, with
 * backing storage so the css_element pointers stay valid for the chain's lifetime. */
typedef struct cch_node {
    char        tag[CCH_TAG_MAX];
    char        idbuf[CCH_ID_MAX];
    char        clsbuf[CCH_CLASS_BUF];
    const char *clsptr[CCH_MAX_CLASSES];
    /* A class attribute too long for clsbuf, or with more than CCH_MAX_CLASSES
     * tokens, lives here instead: one owned block holding the pointer array and a
     * copy of the string. NULL when the inline storage sufficed. Freed by
     * cch_release once the resolve is done. */
    void       *spill;
    void       *aspill;      /* the same for an attribute list too big for attrs/attrbuf */
    char        attrbuf[CCH_ATTR_BUF];
    css_attr    attrs[CCH_MAX_ATTRS];
    css_element el;
} cch_node;

static int cls_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

/* Splits a class attribute into the node's selector view (el.classes/nclasses).
 * The common case fits the inline clsbuf/clsptr; a longer list or one with more
 * tokens spills into ONE owned heap block (pointer array + string copy), so no
 * class is ever dropped for being late in a long attribute -- the old fixed
 * storage dropped EVERY class of an attribute >= 256 bytes. OOM degrades to the
 * inline prefix (fail closed: a missing class does not match). */
static void split_classes(cch_node *node, const char *v, size_t n) {
    size_t ntok = 0;
    for (size_t i = 0; i < n; ) {
        while (i < n && cls_space(v[i])) ++i;
        if (i >= n) break;
        ++ntok;
        while (i < n && !cls_space(v[i])) ++i;
    }
    if (ntok == 0) return;
    char *buf = node->clsbuf;
    const char **ptr = node->clsptr;
    size_t cap_tok = CCH_MAX_CLASSES;
    if (n >= CCH_CLASS_BUF || ntok > CCH_MAX_CLASSES) {
        size_t bytes = ntok * sizeof(char *) + n + 1;
        void *blk = malloc(bytes);
        if (blk != NULL) {
            node->spill = blk;
            ptr = (const char **)blk;
            buf = (char *)blk + ntok * sizeof(char *);
            cap_tok = ntok;
        } else if (n >= CCH_CLASS_BUF) {
            return;
        }
    }
    memcpy(buf, v, n);
    buf[n] = '\0';
    size_t nc = 0;
    for (size_t i = 0; i < n && nc < cap_tok; ) {
        while (i < n && cls_space(buf[i])) buf[i++] = '\0';
        if (i >= n) break;
        ptr[nc++] = &buf[i];
        while (i < n && !cls_space(buf[i])) ++i;
    }
    node->el.classes = ptr;
    node->el.nclasses = nc;
}

static void release_node(cch_node *node) {
    free(node->spill);
    free(node->aspill);
    node->spill = NULL;
    node->aspill = NULL;
}

/* Releases what fill_css_node spilled to the heap for the first n nodes. */
static void release_nodes(cch_node *nodes, int n) {
    for (int i = 0; i < n; ++i) release_node(&nodes[i]);
}

/* Captures every attribute (name lowercased) for [attr] selectors. id/class/style are attributes too,
 * so [id=...] works alongside the dedicated #id/.class paths. A list that does not fit the inline
 * storage takes ONE owned heap block: no attribute is dropped because an earlier one is long. */
static void capture_attrs(cch_node *node, lxb_dom_element_t *e) {
    size_t n = 0, bytes = 0;
    for (lxb_dom_attr_t *at = lxb_dom_element_first_attribute(e); at != NULL;
         at = lxb_dom_element_next_attribute(at)) {
        size_t anl = 0, avl = 0;
        if (lxb_dom_attr_local_name(at, &anl) == NULL || anl == 0) continue;
        (void)lxb_dom_attr_value(at, &avl);
        if (anl > CCH_ATTR_SPILL_MAX || avl > CCH_ATTR_SPILL_MAX - anl
            || bytes > CCH_ATTR_SPILL_MAX - anl - avl) continue;
        bytes += anl + avl + 2;
        ++n;
    }
    if (n == 0) return;
    css_attr *slot = node->attrs;
    char *buf = node->attrbuf;
    size_t cap_n = CCH_MAX_ATTRS, cap_b = sizeof node->attrbuf;
    if (n > CCH_MAX_ATTRS || bytes > sizeof node->attrbuf) {
        void *blk = malloc(n * sizeof(css_attr) + bytes);
        if (blk != NULL) {
            node->aspill = blk;
            slot = (css_attr *)blk;
            buf = (char *)blk + n * sizeof(css_attr);
            cap_n = n;
            cap_b = bytes;
        }
    }
    size_t nat = 0, off = 0;
    for (lxb_dom_attr_t *at = lxb_dom_element_first_attribute(e); at != NULL && nat < cap_n;
         at = lxb_dom_element_next_attribute(at)) {
        size_t anl = 0, avl = 0;
        const lxb_char_t *an = lxb_dom_attr_local_name(at, &anl);
        const lxb_char_t *av = lxb_dom_attr_value(at, &avl);
        if (an == NULL || anl == 0) continue;
        if (anl >= cap_b - off || avl + 1 > cap_b - off - anl - 1) continue;   /* this one alone */
        char *np = buf + off;
        for (size_t k = 0; k < anl; ++k) {
            char ch = (char)an[k];
            np[k] = (ch >= 'A' && ch <= 'Z') ? (char)(ch + 32) : ch;
        }
        np[anl] = '\0';
        off += anl + 1;
        char *vp = buf + off;
        if (av != NULL && avl > 0) memcpy(vp, av, avl);
        vp[avl] = '\0';
        off += avl + 1;
        slot[nat].name = np;
        slot[nat].value = vp;
        ++nat;
    }
    node->el.attrs = (nat > 0) ? slot : NULL;
    node->el.nattrs = nat;
}

/* n is a direct child of a shadow root that document rules must not reach. A root styled by a <link>
 * of its own is left open: that sheet joins the document's and carries no scope. */
static int shadow_top_encapsulated(const lxb_dom_node_t *n) {
    if (!ft_is_top(n)) return 0;
    const lxb_dom_node_t *host = ft_logical_parent(n);
    for (const lxb_dom_node_t *s = (host != NULL) ? host->first_child : NULL; s != NULL; s = s->next)
        if (s->type == LXB_DOM_NODE_TYPE_ELEMENT && s->local_name == LXB_TAG_LINK && ft_is_top(s)) return 0;
    return 1;
}

/* True when e is el or an ancestor of it: the elements :hover, :active and :focus-within cover. */
static int covers(const lxb_dom_element_t *e, const void *el) {
    for (const lxb_dom_node_t *n = (const lxb_dom_node_t *)el; n != NULL; n = n->parent)
        if (n == lxb_dom_interface_node(e)) return 1;
    return 0;
}

static unsigned state_bits(const cch_state *s, const lxb_dom_element_t *e) {
    unsigned b = 0;
    if (s->target == e) b |= CSEL_STATE_TARGET;
    if (s->focus == e) b |= CSEL_STATE_FOCUS | (s->focus_visible ? CSEL_STATE_FOCUS_VISIBLE : 0u);
    if (s->focus != NULL && covers(e, s->focus)) b |= CSEL_STATE_FOCUS_WITHIN;
    if (s->hover != NULL && covers(e, s->hover)) b |= CSEL_STATE_HOVER;
    if (s->active != NULL && covers(e, s->active)) b |= CSEL_STATE_ACTIVE;
    return b;
}

static unsigned dynamic_bits(lxb_dom_element_t *e) {
    const lxb_dom_document_t *owner = lxb_dom_interface_node(e)->owner_document;
    return (owner != NULL && owner->user != NULL) ? state_bits((const cch_state *)owner->user, e) : 0u;
}

/* Fills *node with element e's tag/id/class tokens (no style=, no parent link yet).
 * Over-long tokens are simply absent, which fails closed (does not match). */
static void fill_css_node(lxb_dom_element_t *e, cch_node *node) {
    /* Zero the whole selector view FIRST, then fill it. The explicit per-field
     * assignments below are the documentation of what each input means, but they
     * cannot be the only initialisation: `chain[]`/`sibs[]` are stack arrays, so a
     * field this function forgets is read as stack GARBAGE by the matcher.
     *
     * That is not hypothetical -- it is how `state` (added with the dynamic pseudos)
     * shipped: `:hover`/`:active`/`:focus*` read an uninitialised bitmask, so whether
     * an author's :hover rules applied to a freshly loaded page depended on what
     * happened to be on the stack. It silently reinstated the ":hover always matches"
     * behaviour that was deliberately removed, and only on SOME builds -- -O2 matched,
     * the ASan build did not. Zero-init by construction so the next field added to
     * css_element cannot repeat it. */
    node->el = (css_element){ 0 };
    node->el.state = dynamic_bits(e);
    lxb_dom_node_t *up = lxb_dom_interface_node(e)->parent;   /* unscoped :scope is :root */
    if (up != NULL && up->type == LXB_DOM_NODE_TYPE_DOCUMENT) node->el.state |= CSEL_STATE_SCOPE;
    if (shadow_top_encapsulated(lxb_dom_interface_node(e))) node->el.state |= CSEL_STATE_SHADOW_TOP;
    size_t nl = 0;
    const lxb_char_t *ln = lxb_dom_element_local_name(e, &nl);
    size_t tn = (ln != NULL && nl > 0 && nl < sizeof node->tag) ? nl : 0;
    if (tn > 0) memcpy(node->tag, ln, tn);
    node->tag[tn] = '\0';
    if (ln != NULL && memchr(ln, '-', nl) != NULL &&
        e->custom_state != LXB_DOM_ELEMENT_CUSTOM_STATE_CUSTOM)
        node->el.state |= CSEL_STATE_UNDEFINED;   /* :defined (spec/css_select.md) */

    node->el.id = NULL;
    size_t il = 0;
    const lxb_char_t *idv =
        lxb_dom_element_get_attribute(e, (const lxb_char_t *)"id", 2, &il);
    if (idv != NULL && il > 0 && il < sizeof node->idbuf) {
        memcpy(node->idbuf, idv, il);
        node->idbuf[il] = '\0';
        node->el.id = node->idbuf;
    }

    size_t cl = 0;
    const lxb_char_t *clv =
        lxb_dom_element_get_attribute(e, (const lxb_char_t *)"class", 5, &cl);
    node->spill = NULL;
    if (clv != NULL && cl > 0 && cl < CCH_CLASS_SPILL_MAX)
        split_classes(node, (const char *)clv, cl);

    node->el.attrs = NULL;
    node->el.nattrs = 0;
    node->aspill = NULL;
    capture_attrs(node, e);

    node->el.tag = (tn > 0) ? node->tag : NULL;
    node->el.parent = NULL;  /* linked by the caller once the chain is built */
    node->el.nth = 0;        /* sibling context filled by the caller (0 = unknown, */
    node->el.nsib = 0;       /* structural pseudo-classes then fail closed) */
    node->el.nth_of_type = 0;
    node->el.nsib_of_type = 0;
    node->el.child_count = -1; /* unknown until the caller fills it */
    node->el.prev = NULL;
    node->el.dom_node = (const void *)((lxb_dom_node_t *)e);  /* for :has() descendant traversal */
}

/* Computes the 1-based index of n among its ELEMENT siblings and the total
 * element-sibling count (both walks bounded, anti-DoS: past CCH_NTH_MAX the
 * position reads unknown and :nth-child()-style selectors do not match). */
static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib) {
    int before = 0, after = 0;
    *nth = 0;
    *nsib = 0;
    for (lxb_dom_node_t *p = n->prev; p != NULL; p = p->prev) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (++before > CCH_NTH_MAX) return;
    }
    for (lxb_dom_node_t *p = n->next; p != NULL; p = p->next) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (++after > CCH_NTH_MAX - before) return;
    }
    *nth = before + 1;
    *nsib = before + 1 + after;
}

static int same_name(lxb_dom_node_t *a, const lxb_char_t *name, size_t nl) {
    size_t pl = 0;
    const lxb_char_t *pn = lxb_dom_element_local_name(lxb_dom_interface_element(a), &pl);
    return pn != NULL && name != NULL && pl == nl && memcmp(name, pn, nl) == 0;
}

/* :nth-of-type() and friends on the previous siblings a `~`/`+` selector reads (sib[k] is the
 * k-th element before subj). One walk beyond the farthest one and one after subj, each element
 * compared with at most CCH_SIB_MAX names: re-running sibling_type_position per sibling would
 * rescan the whole list for each. A walk past CCH_NTH_MAX elements leaves them unknown (0). */
static void sibling_types(lxb_dom_node_t *subj, lxb_dom_node_t *const *sib, cch_node *sn, int ns) {
    const lxb_char_t *nm[CCH_SIB_MAX];
    size_t nl[CCH_SIB_MAX];
    int before[CCH_SIB_MAX], after[CCH_SIB_MAX];
    for (int k = 0; k < ns; ++k) {
        nm[k] = lxb_dom_element_local_name(lxb_dom_interface_element(sib[k]), &nl[k]);
        before[k] = 0;
        after[k] = same_name(subj, nm[k], nl[k]);
        for (int j = k + 1; j < ns; ++j) before[k] += same_name(sib[j], nm[k], nl[k]);
        for (int j = 0; j < k; ++j) after[k] += same_name(sib[j], nm[k], nl[k]);
    }
    int seen = 0;
    for (lxb_dom_node_t *p = ns > 0 ? sib[ns - 1]->prev : NULL; p != NULL; p = p->prev) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (++seen > CCH_NTH_MAX) return;
        for (int k = 0; k < ns; ++k) before[k] += same_name(p, nm[k], nl[k]);
    }
    for (lxb_dom_node_t *p = subj->next; p != NULL; p = p->next) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (++seen > CCH_NTH_MAX) return;
        for (int k = 0; k < ns; ++k) after[k] += same_name(p, nm[k], nl[k]);
    }
    for (int k = 0; k < ns; ++k) {
        if (nm[k] == NULL || nl[k] == 0) continue;
        sn[k].el.nth_of_type = before[k] + 1;
        sn[k].el.nsib_of_type = before[k] + 1 + after[k];
    }
}

/* Like sibling_position but only counts siblings with the SAME local name as n.
 * R2: for :nth-of-type() / :first-of-type / etc. */
static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib) {
    size_t nl = 0;
    const lxb_char_t *name = lxb_dom_element_local_name(lxb_dom_interface_element(n), &nl);
    if (name == NULL || nl == 0) { *nth = 0; *nsib = 0; return; }
    int before = 0, after = 0;
    *nth = 0; *nsib = 0;
    for (lxb_dom_node_t *p = n->prev; p != NULL; p = p->prev) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        size_t pl = 0;
        const lxb_char_t *pn = lxb_dom_element_local_name(lxb_dom_interface_element(p), &pl);
        if (pn != NULL && pl == nl && memcmp(name, pn, nl) == 0) {
            if (++before > CCH_NTH_MAX) return;
        }
    }
    for (lxb_dom_node_t *p = n->next; p != NULL; p = p->next) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        size_t pl = 0;
        const lxb_char_t *pn = lxb_dom_element_local_name(lxb_dom_interface_element(p), &pl);
        if (pn != NULL && pl == nl && memcmp(name, pn, nl) == 0) {
            if (++after > CCH_NTH_MAX - before) return;
        }
    }
    *nth = before + 1;
    *nsib = before + 1 + after;
}

/* Counts ALL child nodes (elements, text, comments) of the DOM element n.
 * R2: for :empty matching. */
static int count_children(lxb_dom_node_t *n) {
    int count = 0;
    for (lxb_dom_node_t *ch = n->first_child; ch != NULL; ch = ch->next)
        ++count;
    return count;
}

/* Builds the bounded css_element chain for `el` into the caller's storage:
 * the ancestor chain (for descendant/child combinators), nth/nsib on every node
 * (so a zebra `tr:nth-child(even) td` can constrain an ancestor) and the
 * preceding-sibling chain for the SUBJECT only (for its `+`/`~`, bounded to
 * CCH_SIB_MAX; a `+`/`~` on a non-subject compound or past the bound fails
 * closed). Returns the subject css_element (&chain[0].el) or NULL when el has no
 * element context. Shared by style resolution and selector matching so both see
 * identical inputs (single source of truth). */
static const css_element *build_chain(lxb_dom_element_t *el,
                                      cch_node chain[CCH_CHAIN_MAX],
                                      cch_node sibs[CCH_SIB_MAX],
                                      lxb_dom_node_t *nodes[CCH_CHAIN_MAX],
                                      int *out_n, int *out_ns, int structural) {
    int n = 0;
    for (lxb_dom_node_t *p = (lxb_dom_node_t *)el;
         p != NULL && p->type == LXB_DOM_NODE_TYPE_ELEMENT && n < CCH_CHAIN_MAX;
         p = ft_logical_parent(p)) {
        fill_css_node(lxb_dom_interface_element(p), &chain[n]);
        nodes[n] = p;
        ++n;
    }
    for (int i = 0; i < n; ++i)
        chain[i].el.parent = (i + 1 < n) ? &chain[i + 1].el : NULL;
    /* Ancestor feature filter: element i carries the union of the features of everything ABOVE it,
     * so a selector needing an ancestor tag/id/class nobody above has is skipped unevaluated. */
    {
        unsigned long long acc = 0;
        for (int i = n - 1; i >= 0; --i) {
            chain[i].el.anc_bloom = acc;
            chain[i].el.anc_bloom_valid = 1;
            chain[i].el.own_bloom = csel_element_feature_bits(&chain[i].el);
            acc |= chain[i].el.own_bloom;
        }
    }

    /* Structure (positions among siblings, children counts) costs a scan of every sibling list
     * along the chain: only a selector that reads it pays for it (see csel_needs_structure). */
    for (int i = 0; structural && i < n; ++i) {
        sibling_position(nodes[i], &chain[i].el.nth, &chain[i].el.nsib);
        sibling_type_position(nodes[i], &chain[i].el.nth_of_type,
                              &chain[i].el.nsib_of_type);
        chain[i].el.child_count = count_children(nodes[i]);
    }
    int ns = 0;
    lxb_dom_node_t *sibn[CCH_SIB_MAX] = { 0 };
    if (structural && n > 0) {
        for (lxb_dom_node_t *p = nodes[0]->prev; p != NULL && ns < CCH_SIB_MAX;
             p = p->prev) {
            if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
            sibn[ns] = p;
            fill_css_node(lxb_dom_interface_element(p), &sibs[ns]);
            sibs[ns].el.parent = chain[0].el.parent;
            if (chain[0].el.nth > ns + 1) {
                sibs[ns].el.nth = chain[0].el.nth - (ns + 1);
                sibs[ns].el.nsib = chain[0].el.nsib;
            }
            sibs[ns].el.child_count = count_children(p);
            ++ns;
        }
        sibling_types(nodes[0], sibn, sibs, ns);
        chain[0].el.prev = (ns > 0) ? &sibs[0].el : NULL;
        for (int i = 0; i + 1 < ns; ++i)
            sibs[i].el.prev = &sibs[i + 1].el;
    }
    *out_n = n;
    *out_ns = ns;
    return (n > 0) ? &chain[0].el : NULL;
}

/* Resolves the author presentation for one element from the document <style> sheet
 * plus its own inline style= (inline wins; the css module does the cascade). The
 * element and its ancestor chain (bounded) become the selector match inputs, so
 * descendant/child combinators (`div p`, `nav > a`) resolve. Pure (no fetch, no
 * execution): the css module drops url() and @-rules. */
css_style cch_element_style_fs(lxb_dom_element_t *el, const css_sheet *sheet,
                               double parent_font_size) {
    return cch_element_style_vars(el, sheet, parent_font_size, NULL, NULL);
}

static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,
                                  double parent_font_size, const struct cvr_chain *inherited,
                                  struct cvr_table *own_out, int parent_line_scale);

css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                                 double parent_font_size,
                                 const struct cvr_chain *inherited,
                                 struct cvr_table *own_out) {
    return element_style_ls(el, sheet, parent_font_size, inherited, own_out, 0);
}

static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,
                                  double parent_font_size, const struct cvr_chain *inherited,
                                  struct cvr_table *own_out, int parent_line_scale) {
    cch_node chain[CCH_CHAIN_MAX];
    cch_node sibs[CCH_SIB_MAX];
    lxb_dom_node_t *nodes[CCH_CHAIN_MAX];
    int nfill = 0, nsfill = 0;
    const css_element *subject = build_chain(el, chain, sibs, nodes, &nfill, &nsfill, 1);

    /* The inherited font-size is an ENGINE INPUT, like `state`: the cascade
     * cannot discover it (font-size is computed before every other property),
     * and without it every `em` in the sheet would mean 16px regardless of the
     * element's own size. chain[0] is the subject; build_chain zeroes the view,
     * so leaving it 0 keeps the CSS initial context. */
    if (subject != NULL) {
        chain[0].el.font_size = parent_font_size;
        chain[0].el.vars = inherited;   /* an engine input too, like font_size */
        chain[0].el.line_scale = parent_line_scale;
    }

    /* Inline style= applies to the subject element only. */
    size_t sl = 0;
    const lxb_char_t *st =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"style", 5, &sl);

    css_style out = css_resolve_el_ex(sheet, subject, (const char *)st, sl, own_out);
    release_nodes(chain, nfill);
    release_nodes(sibs, nsfill);
    return out;
}

/* The root->element path of the last element resolved, kept between calls. A cascade walks the
 * document in tree order, so consecutive elements share all but the tail of their ancestor chain:
 * rebuilding every ancestor's selector view (attributes, classes, sibling position, bloom) per
 * element made the cascade O(elements x depth). Here only the part of the path that changed is
 * refilled. nodes[i].el.parent points at nodes[i-1]; the matcher follows parent links only, so the
 * root-first storage is equivalent to build_chain's subject-first one. */
struct cch_path {
    cch_node         *nodes;                 /* CCH_CHAIN_MAX, allocated on first use */
    lxb_dom_node_t   *dom[CCH_CHAIN_MAX];
    int               n;
};

cch_path *cch_path_new(void) {
    return (cch_path *)calloc(1, sizeof(cch_path));
}

static void path_truncate(cch_path *pa, int keep) {
    for (int i = keep; i < pa->n; ++i) {
        release_node(&pa->nodes[i]);
    }
    if (keep < pa->n) pa->n = keep;
}

void cch_path_free(cch_path *pa) {
    if (pa == NULL) return;
    path_truncate(pa, 0);
    free(pa->nodes);
    free(pa);
}

css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
                                 double parent_font_size, const struct cvr_chain *inherited,
                                 const struct cmq_container *containers,
                                 struct cvr_table *own_out, int parent_line_scale) {
    lxb_dom_node_t *up[CCH_CHAIN_MAX];
    int d = 0;
    int overflow = 0;
    for (lxb_dom_node_t *p = (lxb_dom_node_t *)el;
         p != NULL && p->type == LXB_DOM_NODE_TYPE_ELEMENT; p = ft_logical_parent(p)) {
        if (d == CCH_CHAIN_MAX) { overflow = 1; break; }
        up[d++] = p;
    }
    /* A deeper chain keeps only its nearest ancestors (build_chain's rule), which a root-first
     * path cannot express: take the uncached route. */
    if (pa == NULL || overflow || d == 0) 
        return element_style_ls(el, sheet, parent_font_size, inherited, own_out, parent_line_scale);
    if (pa->nodes == NULL) {
        pa->nodes = (cch_node *)calloc(CCH_CHAIN_MAX, sizeof(cch_node));
        if (pa->nodes == NULL)
            return element_style_ls(el, sheet, parent_font_size, inherited, own_out, parent_line_scale);
    }
    int common = 0;
    while (common < pa->n && common < d && pa->dom[common] == up[d - 1 - common]) ++common;
    path_truncate(pa, common);
    for (int i = common; i < d; ++i) {
        lxb_dom_node_t *dn = up[d - 1 - i];
        cch_node *nd = &pa->nodes[i];
        fill_css_node(lxb_dom_interface_element(dn), nd);
        nd->el.parent = (i > 0) ? &pa->nodes[i - 1].el : NULL;
        nd->el.anc_bloom = (i > 0) ? (pa->nodes[i - 1].el.anc_bloom | pa->nodes[i - 1].el.own_bloom) : 0ull;
        nd->el.anc_bloom_valid = 1;
        nd->el.own_bloom = csel_element_feature_bits(&nd->el);
        sibling_position(dn, &nd->el.nth, &nd->el.nsib);
        sibling_type_position(dn, &nd->el.nth_of_type, &nd->el.nsib_of_type);
        nd->el.child_count = count_children(dn);
        pa->dom[i] = dn;
        pa->n = i + 1;
    }
    cch_node *subj = &pa->nodes[d - 1];
    cch_node sibs[CCH_SIB_MAX];
    lxb_dom_node_t *sibn[CCH_SIB_MAX] = { 0 };
    int ns = 0;
    for (lxb_dom_node_t *p = pa->dom[d - 1]->prev; p != NULL && ns < CCH_SIB_MAX; p = p->prev) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        sibn[ns] = p;
        fill_css_node(lxb_dom_interface_element(p), &sibs[ns]);
        sibs[ns].el.parent = subj->el.parent;
        if (subj->el.nth > ns + 1) {
            sibs[ns].el.nth = subj->el.nth - (ns + 1);
            sibs[ns].el.nsib = subj->el.nsib;
        }
        sibs[ns].el.child_count = count_children(p);
        ++ns;
    }
    sibling_types(pa->dom[d - 1], sibn, sibs, ns);
    subj->el.prev = (ns > 0) ? &sibs[0].el : NULL;
    for (int i = 0; i + 1 < ns; ++i) sibs[i].el.prev = &sibs[i + 1].el;
    subj->el.font_size = parent_font_size;
    subj->el.vars = inherited;
    subj->el.containers = containers;
    subj->el.line_scale = parent_line_scale;

    size_t sl = 0;
    const lxb_char_t *st = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"style", 5, &sl);
    css_style out = css_resolve_el_ex(sheet, &subj->el, (const char *)st, sl, own_out);
    release_nodes(sibs, ns);
    /* The node stays in the path as an ancestor of what follows: drop what only a subject has. */
    subj->el.prev = NULL;
    subj->el.font_size = 0.0;
    subj->el.vars = NULL;
    subj->el.containers = NULL;
    subj->el.line_scale = 0;
    return out;
}

css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
                           double font_size, const struct cvr_chain *inherited) {
    cch_node chain[CCH_CHAIN_MAX];
    cch_node sibs[CCH_SIB_MAX];
    lxb_dom_node_t *nodes[CCH_CHAIN_MAX];
    int nfill = 0, nsfill = 0;
    const css_element *subject = build_chain(el, chain, sibs, nodes, &nfill, &nsfill, 1);
    if (subject != NULL) {
        /* The generated box inherits from its element: the element's computed
         * size is the "parent" size its own em lengths resolve against. */
        chain[0].el.font_size = font_size;
        chain[0].el.vars = inherited;
    }
    css_style out = css_resolve_pseudo(sheet, subject, which);
    release_nodes(chain, nfill);
    release_nodes(sibs, nsfill);
    return out;
}

css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet) {
    return cch_element_style_fs(el, sheet, 0.0);
}

/* scope != NULL: :scope is that element only (a scoped query), never the document root. */
static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope) {
    if (el == NULL || sel == NULL) return 0;
    cch_node chain[CCH_CHAIN_MAX];
    cch_node sibs[CCH_SIB_MAX];
    lxb_dom_node_t *nodes[CCH_CHAIN_MAX];
    int nfill = 0, nsfill = 0;
    const css_element *subject = build_chain(el, chain, sibs, nodes, &nfill, &nsfill,
                                             csel_needs_structure(sel));
    for (int i = 0; scope != NULL && i < nfill; ++i) {
        chain[i].el.state &= ~(unsigned)CSEL_STATE_SCOPE;
        if (nodes[i] == lxb_dom_interface_node(scope)) chain[i].el.state |= CSEL_STATE_SCOPE;
    }
    for (int i = 0; scope != NULL && i < nsfill; ++i) sibs[i].el.state &= ~(unsigned)CSEL_STATE_SCOPE;
    int m = (subject != NULL) ? csel_matches(sel, subject, NULL, 0, NULL) : 0;
    release_nodes(chain, nfill);
    release_nodes(sibs, nsfill);
    return m;
}

int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel) {
    return matches_in(el, sel, NULL);
}

int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n) {
    return cch_element_matches_any_in(el, sels, n, NULL);
}

int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
                               lxb_dom_element_t *scope) {
    if (el == NULL || sels == NULL || n == 0) return 0;
    cch_node self;
    fill_css_node(el, &self);
    unsigned long long own = csel_element_feature_bits(&self.el);
    release_node(&self);
    for (size_t k = 0; k < n; ++k) {
        if ((sels[k].subj_req & ~own) != 0ull) continue;
        if (matches_in(el, &sels[k], scope)) return 1;
    }
    return 0;
}

int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el) {
    if (doc_node == NULL) return 0;
    cch_state *s = cch_state_of(doc_node);
    if (s == NULL || s->target == (void *)el) return 0;
    s->target = el;
    ++s->serial;
    return 1;
}

cch_state *cch_state_of(lxb_dom_node_t *doc_node) {
    if (doc_node == NULL) return NULL;
    lxb_dom_document_t *d = (doc_node->type == LXB_DOM_NODE_TYPE_DOCUMENT)
                          ? lxb_dom_interface_document(doc_node) : doc_node->owner_document;
    if (d == NULL) return NULL;
    if (d->user == NULL) d->user = lexbor_mraw_calloc(d->mraw, sizeof(cch_state));
    return (cch_state *)d->user;
}

int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now) {
    if (sheet == NULL) return was->focus != now->focus;   /* unknown rules: only the focus is worth it */
    const void *const start[] = { was->hover, now->hover, was->active, now->active, was->focus, now->focus };
    for (size_t i = 0; i < sizeof start / sizeof *start; ++i) {
        for (lxb_dom_node_t *n = (lxb_dom_node_t *)start[i]; n != NULL; n = n->parent) {
            if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
            lxb_dom_element_t *e = lxb_dom_interface_element(n);
            unsigned diff = state_bits(was, e) ^ state_bits(now, e);
            if (diff == 0) continue;
            cch_node self;
            fill_css_node(e, &self);
            int hit = css_sheet_state_hit(sheet, diff, &self.el);
            release_node(&self);
            if (hit) return 1;
        }
    }
    return 0;
}
