/*
 * hit_stack -- see include/hit_stack.h and spec/hit_stack.md.
 */
#include "hit_stack.h"

#include <math.h>

/* One step of an element's paint position inside its enclosing stacking context. */
typedef struct hs_key { int rank; int z; size_t order; } hs_key;
enum { RANK_ROOT = 0, RANK_BELOW, RANK_FLOW, RANK_ABOVE };

typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1]; size_t n; } hs_chain;

static int is_layer(const hs_elem *e) { return e->positioned || e->context || e->has_z; }

/* The keys of e[i], outermost first. A positioned z:auto element forms no context: what is stacked
 * by its own z-index inside it belongs to the context around it (App. E, step 8). */
static void chain_of(const hs_elem *e, size_t i, hs_chain *c) {
    size_t up[HS_MAX_CHAIN], m = 0;
    for (int32_t k = (int32_t)i; k >= 0 && m < HS_MAX_CHAIN; k = e[k].parent)
        if (is_layer(&e[k])) up[m++] = (size_t)k;
    c->n = 0;
    int inner_context = 0;
    for (size_t j = 0; j < m; ++j) {                     /* innermost first, dropping escaped wrappers */
        const hs_elem *l = &e[up[j]];
        int context = l->context || l->has_z;
        if (!context && inner_context) continue;
        if (l->has_z && l->z != 0) inner_context = 1;
        if (context && !(l->has_z && l->z != 0)) inner_context = 0;
        up[c->n++] = up[j];
    }
    size_t kept = c->n;
    c->n = 0;
    for (size_t j = kept; j-- > 0;) {
        const hs_elem *l = &e[up[j]];
        int z = l->has_z ? l->z : 0;
        c->k[c->n++] = (hs_key){ z < 0 ? RANK_BELOW : RANK_ABOVE, z, up[j] };
    }
    c->k[c->n++] = is_layer(&e[i]) ? (hs_key){ RANK_ROOT, 0, i } : (hs_key){ RANK_FLOW, 0, i };
}

static int key_cmp(const hs_key *a, const hs_key *b) {
    if (a->rank != b->rank) return a->rank < b->rank ? -1 : 1;
    if (a->z != b->z) return a->z < b->z ? -1 : 1;
    return a->order == b->order ? 0 : (a->order < b->order ? -1 : 1);
}

/* 1 when a paints over b. */
static int over(const hs_chain *a, const hs_chain *b) {
    for (size_t i = 0; i < a->n && i < b->n; ++i) {
        int c = key_cmp(&a->k[i], &b->k[i]);
        if (c != 0) return c > 0;
    }
    return a->n > b->n;
}

int hs_holds(double w, double h, const double radius[4], double x, double y) {
    if (!(w > 0) || !(h > 0) || !(x >= 0 && y >= 0 && x < w && y < h)) return 0;
    if (radius == NULL) return 1;
    double r[4], k = 1.0;
    for (int i = 0; i < 4; ++i) r[i] = isfinite(radius[i]) && radius[i] > 0 ? radius[i] : 0.0;
    for (int i = 0; i < 4; ++i) {                        /* two neighbours never pass their side */
        double side = (i & 1) ? h : w, sum = r[i] + r[(i + 1) & 3];
        if (sum * k > side) k = side / sum;
    }
    int right = x >= w / 2, low = y >= h / 2;
    double c = r[low ? (right ? 2 : 3) : (right ? 1 : 0)] * k;
    double dx = c - (right ? w - x : x), dy = c - (low ? h - y : y);
    return dx <= 0 || dy <= 0 || dx * dx + dy * dy <= c * c;
}

static int inside(const hs_elem *e) { return hs_holds(e->w, e->h, e->radius, e->lx, e->ly); }

static int targetable(const hs_elem *e, size_t i) {
    if (!e[i].boxed || !inside(&e[i])) return 0;
    int pointer = 0, visible = 0, fixed = e[i].fixed;
    size_t left = HS_MAX_ELEMS;
    for (int32_t k = (int32_t)i; k >= 0 && left > 0; k = e[k].parent, --left) {
        if (e[k].cut) return 0;                          /* unlike overflow, whatever their position */
        if (pointer == 0) pointer = e[k].pointer;
        if (visible == 0) visible = e[k].visible;
        if ((size_t)k != i && !fixed && e[k].clips && e[k].boxed && !inside(&e[k])) return 0;
        fixed = fixed || e[k].fixed;
    }
    return pointer >= 0 && visible >= 0;
}

size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap) {
    if (e == NULL || out == NULL || cap == 0) return 0;
    if (n > HS_MAX_ELEMS) n = HS_MAX_ELEMS;
    for (size_t i = 0; i < n; ++i)
        if (e[i].parent >= (int32_t)i || e[i].parent < -1) return 0;     /* not a tree in order */
    size_t m = 0, at[HS_MAX_CHAIN];
    if (cap > HS_MAX_CHAIN) cap = HS_MAX_CHAIN;
    for (size_t i = 0; i < n; ++i) {
        if (!targetable(e, i)) continue;
        hs_chain a, b;
        chain_of(e, i, &a);
        size_t p = m;
        while (p > 0) {                                  /* insertion keeps the topmost cap */
            chain_of(e, at[p - 1], &b);
            if (!over(&a, &b)) break;
            --p;
        }
        if (p >= cap) continue;
        for (size_t j = m < cap ? m : cap - 1; j > p; --j) at[j] = at[j - 1];
        at[p] = i;
        if (m < cap) ++m;
    }
    for (size_t i = 0; i < m; ++i) out[i] = e[at[i]].node;
    return m;
}
