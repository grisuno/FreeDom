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
