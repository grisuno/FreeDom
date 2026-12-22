/*
 * flat_tree -- the composed tree of a page with shadow roots (DOM 4.2.2.3, spec/flat_tree.md).
 *
 * The engine keeps a host's light children and its shadow root's nodes side by side under the host.
 * For the length of ONE view derivation the light children move into the <slot> they are assigned
 * to, so layout and inheritance read the flat tree, and every node goes back to its place after.
 * Selectors keep reading the author's tree through ft_logical_parent. Pure: DOM pointers only.
 */
#ifndef FREEDOM_FLAT_TREE_H
#define FREEDOM_FLAT_TREE_H

#include <lexbor/html/html.h>
#include <stddef.h>
#include <stdint.h>

/* Light children projected in one derivation; past it the rest stay where they are. */
#define FT_MAX_MOVES ((size_t)1 << 17)

/* lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's
 * shadow root; bit 1 = a <style>/<link> whose sheet script disabled (CSSOM 6.2 `disabled`); the
 * rest = for a <slot> holding projected nodes, its host. */
#define FT_FLAGS ((uintptr_t)3)
static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off) {
    n->user = (void *)(((uintptr_t)n->user & ~(uintptr_t)2) | (off ? 2u : 0u));
}

static inline int ft_sheet_off(const lxb_dom_node_t *n) { return ((uintptr_t)n->user & 2u) != 0; }

static inline void ft_mark_top(lxb_dom_node_t *n, int on) {
    uintptr_t u = (uintptr_t)n->user & ~(uintptr_t)1;
    n->user = (void *)(u | (on ? 1u : 0u));
}

static inline int ft_is_top(const lxb_dom_node_t *n) { return ((uintptr_t)n->user & 1u) != 0; }

/* The parent the author wrote: a node projected into a slot is still its host's child. */
static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n) {
    lxb_dom_node_t *p = n->parent;
    if (p == NULL || p->type != LXB_DOM_NODE_TYPE_ELEMENT) return p;
    lxb_dom_node_t *host = (lxb_dom_node_t *)((uintptr_t)p->user & ~FT_FLAGS);
    return (host != NULL) ? host : p;
}

typedef struct ft_moves ft_moves;

/* Projects every host under root. Returns the undo record, NULL when nothing moved (no shadow
 * root, or out of memory: the tree is then untouched). */
ft_moves *ft_project(lxb_dom_node_t *root);

/* Puts every node back and frees m. NULL is a no-op. */
void ft_restore(ft_moves *m);

#endif
