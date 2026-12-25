/*
 * css_has — :has(), matched on the DOM itself (spec/css_select.md ":has()"). The other selectors
 * climb from a prepared css_element; this one looks at what the element contains or precedes, so it
 * reads Lexbor nodes. Pure: no allocation; a bounded number of nodes is looked at.
 */

#include "css_select.h"
#include "css_chain.h"

#include <lexbor/html/html.h>
#include <string.h>

#define HAS_MAX_NODES 20000   /* elements one :has() looks at, then it does not match */

typedef const lxb_dom_node_t *node_ref;

/* True when e is el or an ancestor of it: the elements :hover, :active and :focus-within cover. */
static int covers(node_ref e, const void *el) {
    for (node_ref n = (node_ref)el; n != NULL; n = n->parent)
        if (n == e) return 1;
    return 0;
}

unsigned cch_state_bits(const cch_state *s, const void *dom_node) {
    node_ref e = (node_ref)dom_node;
    unsigned b = 0;
    if (s->target == e) b |= CSEL_STATE_TARGET;
    if (s->focus == e) b |= CSEL_STATE_FOCUS | (s->focus_visible ? CSEL_STATE_FOCUS_VISIBLE : 0u);
    if (s->focus != NULL && covers(e, s->focus)) b |= CSEL_STATE_FOCUS_WITHIN;
    if (s->hover != NULL && covers(e, s->hover)) b |= CSEL_STATE_HOVER;
    if (s->active != NULL && covers(e, s->active)) b |= CSEL_STATE_ACTIVE;
    return b;
}

unsigned csel_node_state(const void *dom_node) {
    node_ref e = (node_ref)dom_node;
    if (e == NULL || e->owner_document == NULL || e->owner_document->user == NULL) return 0;
    return cch_state_bits((const cch_state *)e->owner_document->user, e);
}

static int is_element(node_ref n) { return n->type == LXB_DOM_NODE_TYPE_ELEMENT; }

static node_ref sibling(node_ref n, int forward) {
    do n = forward ? n->next : n->prev; while (n != NULL && !is_element(n));
    return n;
}

/* The class or id of n: Lexbor keeps both on the element, so there is no walk of its attributes. */
static const char *kept_attr(lxb_dom_attr_t *a, size_t *len) {
    *len = 0;
    if (a == NULL) return NULL;
    const lxb_char_t *v = lxb_dom_attr_value(a, len);
    return v != NULL ? (const char *)v : "";
}

static const char *attr(node_ref n, const char *name, size_t *len) {
    lxb_dom_attr_t *a = lxb_dom_element_attr_by_name(lxb_dom_interface_element((lxb_dom_node_t *)(uintptr_t)n),
                                                     (const lxb_char_t *)name, strlen(name));
    return kept_attr(a, len);
}

static const char *local_name(node_ref n, size_t *len) {
    return (const char *)lxb_dom_element_local_name(lxb_dom_interface_element((lxb_dom_node_t *)(uintptr_t)n), len);
}

/* No sibling before (forward 0) or after (forward 1) n, of its type when of_type. */
static int is_edge(node_ref n, int forward, int of_type) {
    node_ref s = sibling(n, forward);
    while (s != NULL && of_type && s->local_name != n->local_name) s = sibling(s, forward);
    return s == NULL;
}

static int name_is(node_ref n, const char *const *names) {
    size_t l = 0;
    const char *t = local_name(n, &l);
    for (; t != NULL && *names != NULL; ++names)
        if (strlen(*names) == l && csel_span_eq(t, *names, l, 1)) return 1;
    return 0;
}

static int node_pseudo(int kind, node_ref n) {
    static const char *const LINKS[] = { "a", "area", NULL };
    static const char *const CONTROLS[] = { "input", "button", "select", "textarea", "option", "optgroup",
                                            "fieldset", NULL };
    static const char *const OPENERS[] = { "dialog", "details", NULL };
    size_t l = 0;
    switch (kind) {
        case PSEUDO_LINK:          return name_is(n, LINKS) && attr(n, "href", &l) != NULL;
        case PSEUDO_CHECKED:       return attr(n, "checked", &l) != NULL;
        case PSEUDO_DISABLED:      return attr(n, "disabled", &l) != NULL;
        case PSEUDO_ENABLED:       return name_is(n, CONTROLS) && attr(n, "disabled", &l) == NULL;
        case PSEUDO_HOVER:         return (csel_node_state(n) & CSEL_STATE_HOVER) != 0;
        case PSEUDO_ACTIVE:        return (csel_node_state(n) & CSEL_STATE_ACTIVE) != 0;
        case PSEUDO_FOCUS:         return (csel_node_state(n) & CSEL_STATE_FOCUS) != 0;
        case PSEUDO_FOCUS_WITHIN:  return (csel_node_state(n) & CSEL_STATE_FOCUS_WITHIN) != 0;
        case PSEUDO_FOCUS_VISIBLE: return (csel_node_state(n) & CSEL_STATE_FOCUS_VISIBLE) != 0;
        case PSEUDO_TARGET:        return (csel_node_state(n) & CSEL_STATE_TARGET) != 0;
        case PSEUDO_POPOVER_OPEN:
        case PSEUDO_FULLSCREEN:
        case PSEUDO_MODAL: {
            const char *top = attr(n, CSEL_TOP_ATTR, &l);
            return top != NULL && l == 1 && top[0] == (kind == PSEUDO_MODAL ? 'm' : kind == PSEUDO_FULLSCREEN ? 'f' : 'p');
        }
        case PSEUDO_OPEN:          return name_is(n, OPENERS) && attr(n, "open", &l) != NULL;
        case PSEUDO_FIRST_CHILD:   return is_edge(n, 0, 0);
        case PSEUDO_LAST_CHILD:    return is_edge(n, 1, 0);
        case PSEUDO_ONLY_CHILD:    return is_edge(n, 0, 0) && is_edge(n, 1, 0);
        case PSEUDO_FIRST_OF_TYPE: return is_edge(n, 0, 1);
        case PSEUDO_LAST_OF_TYPE:  return is_edge(n, 1, 1);
        case PSEUDO_ONLY_OF_TYPE:  return is_edge(n, 0, 1) && is_edge(n, 1, 1);
        case PSEUDO_EMPTY:
            for (node_ref c = n->first_child; c != NULL; c = c->next)
                if (c->type != LXB_DOM_NODE_TYPE_COMMENT) return 0;
            return 1;
        case PSEUDO_DEFINED: {
            const char *t = local_name(n, &l);
            return t == NULL || memchr(t, '-', l) == NULL
                || ((const lxb_dom_element_t *)(const void *)n)->custom_state == LXB_DOM_ELEMENT_CUSTOM_STATE_CUSTOM;
        }
        default: return 0;   /* :root, :scope, :visited: nothing below an element is one */
    }
}

static int has_class(const char *list, size_t len, const char *cls) {
    size_t i = 0;
    while (i < len) {
        while (i < len && strchr(" \t\n\r\f", list[i]) != NULL && list[i] != '\0') ++i;
        size_t st = i;
        while (i < len && (list[i] == '\0' || strchr(" \t\n\r\f", list[i]) == NULL)) ++i;
        if (i > st && csel_ident_eq(cls, list + st, i - st)) return 1;
    }
    return 0;
}

static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget);

/* One compound against one element, cheapest test first. */
static int compound_ok(const css_sel *sel, const css_sub_sel *sub, node_ref n, int *budget) {
    size_t l = 0;
    if (sub->has_tag) {
        const char *t = local_name(n, &l);
        if (t == NULL || strlen(sub->tag) != l || !csel_span_eq(t, sub->tag, l, 1)) return 0;
    }
    if (sub->has_id) {
        const char *v = kept_attr(((const lxb_dom_element_t *)(const void *)n)->attr_id, &l);
        if (v == NULL || !csel_ident_eq(sub->id, v, l)) return 0;
    }
    if (sub->has_cls) {
        const char *v = kept_attr(((const lxb_dom_element_t *)(const void *)n)->attr_class, &l);
        char cls[CSS_TOK_MAX];
        for (int k = 0; k < sub->has_cls && csel_sub_class(sub, k, cls); ++k)
            if (v == NULL || !has_class(v, l, cls)) return 0;
    }
    for (int i = 0; i < sub->nattrs; ++i)
        if (!csel_attr_value_ok(&sub->attrs[i], attr(n, sub->attrs[i].name, &l))) return 0;
    for (int i = 0; i < sub->npseudos; ++i)
        if (!node_pseudo(sub->pseudos[i], n)) return 0;
    if (sub->fn_kind == 0) return 1;
    int any = 0;
    for (int k = sub->fn_first; k < sub->fn_first + sub->fn_count && !any; ++k)
        any = !sel->subs[k].is_left && nested_ok(sel, k, n, budget);
    return any == (sub->fn_kind != PSEUDO_NOT);
}

/* The argument of a functional pseudo-class inside :has(), against n and its ancestors. */
static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget) {
    const css_sub_sel *sub = &sel->subs[idx];
    if (--*budget < 0 || !compound_ok(sel, sub, n, budget)) return 0;
    if (!sub->has_left) return 1;
    for (node_ref m = n->parent; m != NULL && *budget >= 0; m = m->parent) {
        if (is_element(m) && nested_ok(sel, idx + 1, m, budget)) return 1;
        if (sub->left_comb == COMB_CHILD) break;
    }
    return 0;
}

/* n matches compound idx of an argument and, leftwards, the rest of it, down to the anchor: the
 * element :has() is on. Depth is bounded by CSS_MAX_SUB_SELS; *budget by the caller. */
static int chain_ok(const css_sel *sel, int idx, node_ref n, node_ref anchor, int *budget) {
    const css_sub_sel *sub = &sel->subs[idx];
    if (--*budget < 0 || !compound_ok(sel, sub, n, budget)) return 0;
    int comb = sub->left_comb;
    int up = comb == COMB_DESCENDANT || comb == COMB_CHILD;
    int one = comb == COMB_CHILD || comb == COMB_ADJACENT;
    if (sub->has_left && idx + 1 >= sel->nsubs) return 0;
    for (node_ref m = up ? n->parent : sibling(n, 0); m != NULL; m = up ? m->parent : sibling(m, 0)) {
        if (sub->has_left) {
            if (m == anchor) break;                /* the compounds are all relative to it */
            if (is_element(m) && chain_ok(sel, idx + 1, m, anchor, budget)) return 1;
        } else if (m == anchor) {
            return 1;
        }
        if (one || --*budget < 0) break;
    }
    return 0;
}

/* The element after n in document order inside top's subtree; NULL past its end. */
static node_ref next_in(node_ref n, node_ref top, int descend) {
    if (descend && n->first_child != NULL) return n->first_child;
    while (n != top && n->next == NULL) n = n->parent;
    return n == top ? NULL : n->next;
}

static int subtree_has(const css_sel *sel, int idx, node_ref top, node_ref anchor, int deep, int *budget) {
    for (node_ref n = top->first_child; n != NULL; n = next_in(n, top, deep)) {
        if (is_element(n) && chain_ok(sel, idx, n, anchor, budget)) return 1;
        if (*budget < 0) return 0;
    }
    return 0;
}

int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node) {
    node_ref anchor = (node_ref)dom_node;
    int budget = HAS_MAX_NODES;
    for (int k = 0; k < pm->sub_count; ++k) {
        int idx = pm->sub_first + k, left = idx;
        if (idx < 0 || idx >= sel->nsubs) break;
        if (!CSEL_SUB_IS_ARG(&sel->subs[idx])) continue;
        while (sel->subs[left].has_left && left + 1 < sel->nsubs) ++left;
        int rel = sel->subs[left].left_comb;
        if (rel == COMB_DESCENDANT || rel == COMB_CHILD) {
            if (subtree_has(sel, idx, anchor, anchor, left > idx || rel == COMB_DESCENDANT, &budget)) return 1;
            continue;
        }
        for (node_ref s = sibling(anchor, 1); s != NULL && budget >= 0; s = sibling(s, 1)) {
            if (chain_ok(sel, idx, s, anchor, &budget)) return 1;
            if (left > idx && subtree_has(sel, idx, s, anchor, 1, &budget)) return 1;
            if (left == idx && rel == COMB_ADJACENT) break;
        }
    }
    return 0;
}
