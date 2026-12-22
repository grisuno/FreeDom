/*
 * bui_sticky — `position: sticky` (spec/sticky.md): a box stays where the flow put it until its
 * scrollport would take it out of sight, then moves with everything inside it, never out of its
 * containing block. Applied in place and by difference on the finished layout, like iscroll_apply.
 */

#include "bui_shared.h"

#include <math.h>
#include <stdlib.h>

typedef struct stick_ctx {
    const rd_doc *doc;
    double       *move;    /* by box id: how much further its stickiness takes it now */
    size_t        n;
} stick_ctx;

/* What the sticky boxes around `bid` (itself included) add to it; nothing crosses a fixed box. */
static double carried(const stick_ctx *c, int bid) {
    double sum = 0.0;
    for (size_t hop = 0; bid >= 0 && (size_t)bid < c->n && hop <= c->n; ++hop) {
        const pv_box_def *d = rd_box_at(c->doc, (size_t)bid);
        if (d == NULL || d->position == CSS_POS_FIXED) break;
        sum += c->move[bid];
        bid = d->parent_id;
    }
    return sum;
}

static const rc_box *box_of(const rc_layout *S, int bid) {
    for (size_t b = 0; b < S->nbox; ++b) if (S->boxes[b].block_id == bid) return &S->boxes[b];
    return NULL;
}

/* The scrollport of sticky box `d` in S's coordinates: its nearest scroll container, else the window
 * (`view`, in the same coordinates). 0 when it has none that moves: a clipped box that does not scroll,
 * a fixed panel. The overflow of the outermost box is the window's (CSS Overflow 3 3.3). */
static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2]) {
    size_t nbox = rd_box_count(doc);
    for (size_t hop = 0; hop <= nbox; ++hop) {
        if (d->position == CSS_POS_FIXED) return 0;
        int up = d->parent_id;
        const pv_box_def *u = (up >= 0) ? rd_box_at(doc, (size_t)up) : NULL;
        if (u == NULL) return 1;
        if (u->overflow_y > CSS_OF_VISIBLE || u->overflow_x > CSS_OF_VISIBLE) {
            const rc_box *bx = box_of(S, up);
            if (bx != NULL && bx->scroll_max > 0.0) {
                view[0] = bx->top + box_edge_px(bx->bord_tw);
                view[1] = bx->top + bx->h - box_edge_px(bx->bord_bw);
                return 1;
            }
            const pv_box_def *g = (u->parent_id >= 0) ? rd_box_at(doc, (size_t)u->parent_id) : NULL;
            if (g != NULL && g->parent_id >= 0) return 0;
        }
        d = u;
    }
    return 0;
}

/* An inset in px against a scrollport of height h, NAN for auto. */
static double inset_px(int px, int pct, double h) {
    if (pct == 0 && (px == PV_LEN_UNSET || px == CSS_LEN_AUTO)) return NAN;
    return bx_lp_px(px, pct, h);
}

static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy,
                   double view_top, double view_bottom, int *moved) {
    for (size_t b = 0; b < S->nbox; ++b) {     /* a box comes after the ones around it */
        rc_box *bx = &S->boxes[b];
        const pv_box_def *d = (bx->block_id >= 0) ? rd_box_at(c->doc, (size_t)bx->block_id) : NULL;
        if (d == NULL || d->position != CSS_POS_STICKY || (size_t)bx->block_id >= c->n) continue;
        double view[2] = { view_top - dy, view_bottom - dy }, want = 0.0;
        double base = bx->top - bx->stick + carried(c, d->parent_id);
        if (scrollport(c->doc, S, d, view)) {
            const rc_box *cb = box_of(S, d->parent_id);
            double cb_move = (cb != NULL) ? carried(c, d->parent_id) : 0.0;
            double top = (cb != NULL) ? cb->top + cb_move + box_edge_px(cb->bord_tw) : 0.0;
            double bottom = (cb != NULL) ? cb->top + cb_move + cb->h - box_edge_px(cb->bord_bw) : L->total_h;
            double vh = view[1] - view[0];
            want = isc_stick(base, bx->h, view[0], view[1], inset_px(d->inset_top, d->inset_top_pct, vh),
                             inset_px(d->inset_bottom, d->inset_bottom_pct, vh), top, bottom);
        }
        c->move[bx->block_id] = want - bx->stick;
        if (want != bx->stick) *moved = 1;
        bx->stick = want;
    }
    (void)w;
}

int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h) {
    if (w->doc == NULL || L == NULL) return 0;
    size_t n = rd_box_count(w->doc);
    int any = 0, moved = 0;
    for (size_t b = 0; b < n && !any; ++b) any = rd_box_at(w->doc, b)->position == CSS_POS_STICKY;
    if (!any) return 0;
    stick_ctx c = { w->doc, (double *)calloc(n, sizeof(double)), n };
    if (c.move == NULL) return 0;
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        if (S != NULL) settle(w, &c, L, S, dy, view_top, view_top + view_h, &moved);
    }
    for (size_t i = 0; moved && i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        if (S == NULL) continue;
        double whole = (anchor >= 0) ? carried(&c, anchor) : 0.0;
        if (anchor >= 0) L->oof_sub[anchor].dy += whole;
        for (size_t r = 0; r < S->nrow; ++r)
            S->rows[r].top += carried(&c, row_owner_block_id(S, &S->rows[r])) - whole;
        for (size_t b = 0; b < S->nbox; ++b)
            S->boxes[b].top += carried(&c, S->boxes[b].block_id) - whole;
    }
    for (size_t i = 0; moved && i < L->npositioned; ++i)
        L->positioned[i].y += carried(&c, (int)L->positioned[i].box_index);
    free(c.move);
    if (moved) iscroll_views(w, L);
    return moved;
}
