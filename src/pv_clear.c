/* Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md).
 *
 * The context walk gives every run the clear of its leaf block. A block that already produced a run
 * (a float at its start, a heading before loose text) has been cleared: the runs after it stay beside
 * the floats that live inside the block. */
#include "page_view_internal.h"

#include <stdlib.h>

/* Runs come in document order, so the block was open before run k iff run k-1 lies inside it. */
static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, size_t n) {
    dom_node_id block = v->runs[k].block_node;
    dom_node_id prev = v->runs[k - 1].node_id != DOM_NODE_NONE ? v->runs[k - 1].node_id
                                                               : v->runs[k - 1].block_node;
    if (block == DOM_NODE_NONE || prev == DOM_NODE_NONE || (size_t)block >= n || (size_t)prev >= n) return 0;
    const lxb_dom_node_t *own = by_id[block];
    if (own == NULL) return 0;
    for (const lxb_dom_node_t *p = by_id[prev]; p != NULL; p = p->parent)
        if (p == own) return 1;
    return 0;
}

int pv_clear_pass(pv_view *v, const pv_node_map *map) {
    size_t first = 1, n = 0;
    while (first < v->count && (v->runs[first].float_clear == 0 || v->runs[first].float_id >= 0)) ++first;
    if (first >= v->count) return 0;
    for (size_t i = 0; i < map->count; ++i) {
        dom_node_id id = pv_node_map_id(map, map->nodes[i]);
        if (id != DOM_NODE_NONE && (size_t)id >= n) n = (size_t)id + 1;
    }
    if (n == 0) return 0;
    const lxb_dom_node_t **by_id = calloc(n, sizeof *by_id);
    if (by_id == NULL) return -1;
    for (size_t i = 0; i < map->count; ++i) {
        dom_node_id id = pv_node_map_id(map, map->nodes[i]);
        if (id != DOM_NODE_NONE) by_id[id] = map->nodes[i];
    }
    for (size_t k = first; k < v->count; ++k)
        if (v->runs[k].float_clear != 0 && v->runs[k].float_id < 0 && block_already_open(v, k, by_id, n))
            v->runs[k].float_clear = 0;
    free(by_id);
    return 0;
}

static int node_within(const lxb_dom_node_t *n, const lxb_dom_node_t *anc) {
    for (; n != NULL; n = n->parent)
        if (n == anc) return 1;
    return 0;
}

void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n) {
    if (g->owed != 0 && v->count > g->at) {
        v->runs[g->at].clear_before = g->owed;
        g->owed = 0;
    }
    if (g->el != NULL && !node_within(n, g->el)) {
        /* It printed nothing, or it is a <br>, whose line ends before it clears: the next run clears. */
        if (v->count == g->at || (g->el->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(g->el) == LXB_TAG_BR)) {
            g->at = v->count;
            g->owed = (g->owed == 0 || g->owed == g->value) ? g->value : CSS_CLEAR_BOTH;
            g->parent = g->el->parent;
        }
        g->el = NULL;
    }
    /* Past the parent the clearance is the parent's height (pv_box_def.holds_floats). */
    if (g->owed != 0 && !node_within(n, g->parent)) g->owed = 0;
}

void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear) {
    if (clear == 0 || g->el != NULL) return;
    g->el = n;
    g->value = clear;
    g->at = v->count;
}

void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear) {
    if (clear == 0) return;
    g->owed = (g->owed == 0 || g->owed == clear) ? clear : CSS_CLEAR_BOTH;
    g->at = v->count;
    g->parent = host->parent;
}
