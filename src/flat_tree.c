/*
 * flat_tree -- see include/flat_tree.h and spec/flat_tree.md.
 */
#include "flat_tree.h"

#include <stdlib.h>
#include <string.h>

typedef struct ft_move {
    lxb_dom_node_t *node, *parent, *next;   /* where it was; undone last in, first out */
} ft_move;

struct ft_moves {
    ft_move *m;
    size_t n, cap;
    lxb_dom_node_t **slot;
    size_t ns, scap;
};

static lxb_dom_node_t *walk_next(lxb_dom_node_t *n, const lxb_dom_node_t *root, int descend) {
    if (descend && n->first_child != NULL) return n->first_child;
    while (n != NULL && n != root && n->next == NULL) n = n->parent;
    return (n == NULL || n == root) ? NULL : n->next;
}

static int grow(void **p, size_t *cap, size_t need, size_t item) {
    if (need <= *cap) return 0;
    size_t nc = (*cap != 0) ? *cap * 2 : 64;
    void *q = realloc(*p, nc * item);
    if (q == NULL) return -1;
    *p = q;
    *cap = nc;
    return 0;
}

/* Records where n is, then takes it out (to == NULL) or appends it to `to`. */
static int move_node(ft_moves *r, lxb_dom_node_t *n, lxb_dom_node_t *to) {
    if (r->n >= FT_MAX_MOVES || grow((void **)&r->m, &r->cap, r->n + 1, sizeof *r->m) != 0) return -1;
    r->m[r->n++] = (ft_move){ n, n->parent, n->next };
    lxb_dom_node_remove_wo_events(n);
    if (to != NULL) lxb_dom_node_insert_child_wo_events(to, n);
    return 0;
}

static int is_slot(const lxb_dom_node_t *n) {
    return n->type == LXB_DOM_NODE_TYPE_ELEMENT && n->local_name == LXB_TAG_SLOT;
}

static const char *attr_of(lxb_dom_node_t *n, const char *name, size_t nl, size_t *len) {
    *len = 0;
    if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) return "";
    const lxb_char_t *v = lxb_dom_element_get_attribute(lxb_dom_interface_element(n),
                                                        (const lxb_char_t *)name, nl, len);
    if (v == NULL) *len = 0;
    return (v != NULL) ? (const char *)v : "";
}

/* The first slot of host's shadow tree with that name, in tree order. Nodes of an inner host's own
 * shadow root are another tree. */
static lxb_dom_node_t *slot_named(const ft_moves *r, size_t s0, const char *name, size_t nl) {
    for (size_t i = s0; i < r->ns; ++i) {
        size_t l = 0;
        const char *v = attr_of(r->slot[i], "name", 4, &l);
        if (l == nl && memcmp(v, name, nl) == 0) return r->slot[i];
    }
    return NULL;
}

static int collect_slots(ft_moves *r, lxb_dom_node_t *host) {
    for (lxb_dom_node_t *t = host->first_child; t != NULL; t = t->next) {
        if (!ft_is_top(t)) continue;
        for (lxb_dom_node_t *n = t; n != NULL;) {
            int inner = (n != t && ft_is_top(n));
            if (!inner && is_slot(n)) {
                if (grow((void **)&r->slot, &r->scap, r->ns + 1, sizeof *r->slot) != 0) return -1;
                r->slot[r->ns++] = n;
            }
            n = walk_next(n, t, !inner);
        }
    }
    return 0;
}

static int project_host(ft_moves *r, lxb_dom_node_t *host) {
    size_t s0 = r->ns;
    if (collect_slots(r, host) != 0) return -1;
    for (lxb_dom_node_t *c = host->first_child, *next; c != NULL; c = next) {
        next = c->next;
        if (ft_is_top(c)) continue;
        size_t nl = 0;
        const char *name = attr_of(c, "slot", 4, &nl);
        lxb_dom_node_t *s = slot_named(r, s0, name, nl);
        if (s == NULL) {
            /* Not rendered. An element carries its own mark for that (data-fzu) and stays, so a
             * form still finds its controls; a text has no mark to carry. */
            if (c->type != LXB_DOM_NODE_TYPE_ELEMENT && move_node(r, c, NULL) != 0) return -1;
            continue;
        }
        if (((uintptr_t)s->user & ~FT_FLAGS) == 0) {   /* first one in: the fallback goes */
            while (s->first_child != NULL)
                if (move_node(r, s->first_child, NULL) != 0) return -1;
            s->user = (void *)((uintptr_t)host | ((uintptr_t)s->user & FT_FLAGS));
        }
        if (move_node(r, c, s) != 0) return -1;
    }
    return 0;
}

ft_moves *ft_project(lxb_dom_node_t *root) {
    if (root == NULL) return NULL;
    ft_moves *r = NULL;
    /* Outer hosts first: what they project may itself be the light child of an inner host. The walk
     * reads the tree as it is left, so a host moved into a slot is met there. */
    for (lxb_dom_node_t *n = root; n != NULL; n = walk_next(n, root, 1)) {
        int host = 0;
        for (lxb_dom_node_t *c = n->last_child; c != NULL && !host; c = c->prev) host = ft_is_top(c);
        if (!host) continue;
        if (r == NULL && (r = (ft_moves *)calloc(1, sizeof *r)) == NULL) return NULL;
        if (project_host(r, n) != 0) { ft_restore(r); return NULL; }
    }
    return r;
}

void ft_restore(ft_moves *r) {
    if (r == NULL) return;
    while (r->n > 0) {
        const ft_move *m = &r->m[--r->n];
        if (m->node->parent != NULL) lxb_dom_node_remove_wo_events(m->node);
        if (m->next != NULL) lxb_dom_node_insert_before_wo_events(m->next, m->node);
        else lxb_dom_node_insert_child_wo_events(m->parent, m->node);
    }
    for (size_t i = 0; i < r->ns; ++i)
        r->slot[i]->user = (void *)((uintptr_t)r->slot[i]->user & FT_FLAGS);
    free(r->m);
    free(r->slot);
    free(r);
}
