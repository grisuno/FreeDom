/*
 * bui_iscroll — scroll containers inside the page (spec/inner_scroll.md): their offset moves what
 * they hold in the finished layout, and the wheel and the thumb move the offset.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#include <math.h>
#include <stdlib.h>

/* A visible axis next to one that is not computes to auto (CSS Overflow 3 section 3.1). */
int iscroll_container(const pv_box_def *d) {
    if (d == NULL) return 0;
    if (d->overflow_y == CSS_OF_AUTO || d->overflow_y == CSS_OF_SCROLL) return 1;
    return d->overflow_y <= CSS_OF_VISIBLE && d->overflow_x > CSS_OF_VISIBLE;
}

int iscroll_out_of_view(const rc_view *v, double top, double h) {
    return v->on && (top >= v->bottom || top + h <= v->top);
}

int iscroll_misses(const rc_view *v, double y) {
    return v->on && (y < v->top || y >= v->bottom);
}

/* What one box of the document contributes while offsets are applied. */
typedef struct scroller { double move, top, bottom; int on; } scroller;

typedef struct apply_ctx {
    const rd_doc *doc;
    scroller     *of;   /* by box id */
    size_t        n;
} apply_ctx;

/* The containers that scroll box `bid` (itself too with `self`): how far they move it, and the part
 * of the page they leave in sight. */
static double carried(const apply_ctx *a, int bid, int self, rc_view *view) {
    int chain[OV_MAX_DEPTH];
    int n = ov_collect_chain(a->doc, bid, chain, OV_MAX_DEPTH);
    double move = 0.0;
    for (int i = 0; i < n; ++i) {
        if (chain[i] < 0 || (size_t)chain[i] >= a->n || !a->of[chain[i]].on) continue;
        if (chain[i] == bid && !self) continue;
        const scroller *s = &a->of[chain[i]];
        move += s->move;
        if (view == NULL) continue;
        view->top = view->on ? fmax(view->top, s->top) : s->top;
        view->bottom = view->on ? fmin(view->bottom, s->bottom) : s->bottom;
        view->on = 1;
    }
    return move;
}

/* Every layout of the page: its own (i = 0) and the ones of its out-of-flow boxes. */
rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy) {
    *anchor = -1;
    *dy = 0.0;
    if (i == 0) return L;
    if (L->oof_sub == NULL || L->oof_sub[i - 1].L == L) return NULL;
    *anchor = (int)(i - 1);
    *dy = L->oof_sub[i - 1].dy;
    return L->oof_sub[i - 1].L;
}

size_t page_layout_count(const rc_layout *L) { return 1 + (L->oof_sub != NULL ? L->noof_sub : 0); }

/* The containers of the page and how far each has to move from where it stands. 1 when one does. */
static int gather(const browser_window *w, rc_layout *L, apply_ctx *a, int *any) {
    int moved = 0;
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        for (size_t b = 0; S != NULL && b < S->nbox; ++b) {
            rc_box *bx = &S->boxes[b];
            if (bx->scroll_max <= 0.0 || bx->block_id < 0 || (size_t)bx->block_id >= a->n) continue;
            const pv_box_def *d = rd_box_at(a->doc, (size_t)bx->block_id);
            if (d == NULL || (bx->w <= 0.0 && bx->h <= 0.0)) continue;
            double want = isc_clamp(isc_get(&w->iscroll, d->node_id), bx->scroll_max);
            a->of[bx->block_id] = (scroller){ bx->scroll_y - want, 0.0, 0.0, 1 };
            if (want != bx->scroll_y) moved = 1;
            bx->scroll_y = want;
            *any = 1;
        }
    }
    return moved;
}

static void shift(const apply_ctx *a, rc_layout *L) {
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        if (S == NULL) continue;
        double whole = (anchor >= 0) ? carried(a, anchor, 0, NULL) : 0.0;
        if (anchor >= 0) L->oof_sub[anchor].dy += whole;
        for (size_t r = 0; r < S->nrow; ++r)
            S->rows[r].top += carried(a, row_owner_block_id(S, &S->rows[r]), 1, NULL) - whole;
        for (size_t b = 0; b < S->nbox; ++b)
            S->boxes[b].top += carried(a, S->boxes[b].block_id, 0, NULL) - whole;
    }
    for (size_t i = 0; i < L->npositioned; ++i)
        L->positioned[i].y += carried(a, (int)L->positioned[i].box_index, 0, NULL);
}

static void view_in(rc_view *v, const apply_ctx *a, int bid, int self, double dy) {
    v->on = 0;
    (void)carried(a, bid, self, v);
    v->top -= dy;
    v->bottom -= dy;
}

static void limit_views(const apply_ctx *a, rc_layout *L) {
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        for (size_t b = 0; S != NULL && b < S->nbox; ++b) {
            const rc_box *bx = &S->boxes[b];
            if (bx->scroll_max <= 0.0 || bx->block_id < 0 || (size_t)bx->block_id >= a->n) continue;
            scroller *s = &a->of[bx->block_id];
            if (!s->on) continue;
            double t = dy + bx->top + box_edge_px(bx->bord_tw);
            s->top = t;
            s->bottom = fmax(t, dy + bx->top + bx->h - box_edge_px(bx->bord_bw));
        }
    }
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        if (S == NULL) continue;
        for (size_t r = 0; r < S->nrow; ++r)
            view_in(&S->rows[r].view, a, row_owner_block_id(S, &S->rows[r]), 1, dy);
        for (size_t b = 0; b < S->nbox; ++b)
            view_in(&S->boxes[b].view, a, S->boxes[b].block_id, 0, dy);
    }
}

/* In place and by difference, so a turn of the wheel costs no layout. */
int iscroll_apply(const browser_window *w, rc_layout *L, int fresh) {
    if (w->doc == NULL || L == NULL) return 0;
    apply_ctx a = { w->doc, NULL, rd_box_count(w->doc) };
    if (a.n == 0 || (a.of = (scroller *)calloc(a.n, sizeof *a.of)) == NULL) return 0;
    int any = 0, moved = gather(w, L, &a, &any);
    if (moved) shift(&a, L);
    if (any && (moved || fresh)) limit_views(&a, L);
    free(a.of);
    return moved;
}

void iscroll_views(const browser_window *w, rc_layout *L) {
    apply_ctx a = { w->doc, NULL, rd_box_count(w->doc) };
    if (a.n == 0 || (a.of = (scroller *)calloc(a.n, sizeof *a.of)) == NULL) return;
    int any = 0;
    (void)gather(w, L, &a, &any);
    if (any) limit_views(&a, L);
    free(a.of);
}

/* The box of container `bid`, in page coordinates. */
static const rc_box *scroller_box(rc_layout *L, int bid, double *dy) {
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        rc_layout *S = page_layout_at(L, i, &anchor, dy);
        for (size_t b = 0; S != NULL && b < S->nbox; ++b)
            if (S->boxes[b].block_id == bid && S->boxes[b].scroll_max > 0.0) return &S->boxes[b];
    }
    return NULL;
}

/* The innermost container around box `bid` that can move by delta (any one for delta 0). */
static const rc_box *scroller_around(const browser_window *w, rc_layout *L, int bid, double delta, double *dy) {
    int chain[OV_MAX_DEPTH];
    for (int n = ov_collect_chain(w->doc, bid, chain, OV_MAX_DEPTH); n > 0; --n) {
        const rc_box *bx = scroller_box(L, chain[n - 1], dy);
        if (bx == NULL) continue;
        double at = bx->scroll_y;
        const pv_box_def *d = rd_box_at(w->doc, (size_t)bx->block_id);
        if (d != NULL && sms_active(&w->iscroll_anim) && w->iscroll_node == d->node_id)
            at = sms_goal(&w->iscroll_anim);
        if (delta == 0.0 || isc_can_move(at, bx->scroll_max, delta)) return bx;
    }
    return NULL;
}

int iscroll_by(browser_window *w, double px, double py, double delta, int animate) {
    rc_layout *L = w->lc_layout;
    if (w->doc == NULL || L == NULL || delta == 0.0) return 0;
    double dy = 0.0;
    const rc_box *bx = scroller_around(w, L, box_at_point(w, px, py), delta, &dy);
    if (bx == NULL) return 0;
    dom_node_id node = rd_box_at(w->doc, (size_t)bx->block_id)->node_id;
    int running = sms_active(&w->iscroll_anim) && w->iscroll_node == node;
    double goal = isc_clamp((running ? sms_goal(&w->iscroll_anim) : bx->scroll_y) + delta, bx->scroll_max);
    if (!running) sms_jump(&w->iscroll_anim, bx->scroll_y);
    w->iscroll_node = node;
    if (animate && !w->smooth_off) sms_retarget(&w->iscroll_anim, goal, (double)now_ms(), FC_SMOOTH_SCROLL_MS);
    else sms_jump(&w->iscroll_anim, goal);
    iscroll_step(w);
    return 1;
}

int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta) {
    double dy = 0.0;
    const rc_box *bx = (w->doc != NULL && L != NULL) ? scroller_around(w, L, bid, delta, &dy) : NULL;
    if (bx == NULL) return 0;
    isc_set(&w->iscroll, rd_box_at(w->doc, (size_t)bx->block_id)->node_id, isc_clamp(bx->scroll_y + delta, bx->scroll_max));
    return 1;
}

void iscroll_step(browser_window *w) {
    isc_set(&w->iscroll, w->iscroll_node, sms_sample(&w->iscroll_anim, (double)now_ms()));
    redraw(w);
}

void iscroll_page(browser_window *w) {
    if (w->iscroll_page_ms == w->page_load_mono_ms) return;
    isc_clear(&w->iscroll);
    sms_jump(&w->iscroll_anim, 0.0);
    w->iscroll_page_ms = w->page_load_mono_ms;
}

void iscroll_settle(browser_window *w, const rc_layout *L) {
    double max[ISC_MAX] = { 0.0 };   /* what does not scroll now starts over when it does */
    size_t n = w->iscroll.n;
    if (w->doc == NULL || n == 0) return;
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        const rc_layout *S = (i == 0) ? L : L->oof_sub[i - 1].L;
        for (size_t b = 0; S != NULL && b < S->nbox; ++b) {
            const rc_box *bx = &S->boxes[b];
            const pv_box_def *d = (bx->scroll_max > 0.0 && bx->block_id >= 0)
                                ? rd_box_at(w->doc, (size_t)bx->block_id) : NULL;
            for (size_t k = 0; d != NULL && k < n; ++k)
                if (w->iscroll.e[k].node == d->node_id) max[k] = bx->scroll_max;
        }
    }
    for (size_t k = 0; k < n; ++k)
        if (w->iscroll.e[k].top > max[k]) isc_set(&w->iscroll, w->iscroll.e[k].node, max[k]);
}

void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n) {
    if (pairs == NULL || n == 0) return;
    iscroll_page(w);
    for (size_t i = 0; i < n; ++i) {
        dom_node_id node = pairs[2 * i];
        if (sms_active(&w->iscroll_anim) && w->iscroll_node == node) sms_jump(&w->iscroll_anim, 0.0);
        isc_set(&w->iscroll, node, (double)(int32_t)pairs[2 * i + 1]);
    }
    redraw(w);
}

static int names(const dom_node_id *h, size_t n, dom_node_id node) {
    for (size_t i = 0; i < n; ++i) if (h[i] == node) return 1;
    return 0;
}

/* The box the first painted piece of the named subtree sits in, -1 for none. */
static int box_of_nodes(const browser_window *w, rc_layout *L, const dom_node_id *h, size_t n) {
    for (size_t b = 0; b < rd_box_count(w->doc); ++b)
        if (names(h, n, rd_box_at(w->doc, b)->node_id)) return (int)b;
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        const rc_layout *S = (i == 0) ? L : L->oof_sub[i - 1].L;
        for (size_t r = 0; S != NULL && r < S->nrow; ++r)
            for (size_t f = 0; f < S->rows[r].count; ++f)
                if (names(h, n, S->frags[S->rows[r].first + f].node_id))
                    return row_owner_block_id(S, &S->rows[r]);
    }
    return -1;
}

int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h,
                   double *top, double *bottom) {
    if (w->doc == NULL || h == NULL || r->nsub == 0) return 0;
    int target = box_of_nodes(w, L, h, r->nsub), chain[OV_MAX_DEPTH], moved = 0;
    double gutter = page_gutter(w);
    for (int n = ov_collect_chain(w->doc, target, chain, OV_MAX_DEPTH); n > 0; --n) {
        double dy = 0.0, to;
        const rc_box *bx = (chain[n - 1] != target) ? scroller_box(L, chain[n - 1], &dy) : NULL;
        if (bx == NULL) continue;
        double t = box_edge_px(bx->bord_tw), at = gutter + dy + bx->top + t - bx->scroll_y;
        srq_view v = { .scroll = bx->scroll_y, .max_scroll = bx->scroll_max,
                       .view_h = bx->h - t - box_edge_px(bx->bord_bw) };
        if (srq_target(r, &v, *top - at, *bottom - at, &to) != 0 || to == bx->scroll_y) continue;
        isc_set(&w->iscroll, rd_box_at(w->doc, (size_t)bx->block_id)->node_id, to);
        *top += bx->scroll_y - to;
        *bottom += bx->scroll_y - to;
        moved = 1;
    }
    return moved;
}

/* The thumb of the container under the pointer: an overlay, so it takes no room from the content. */
static int thumb_rect(const rc_box *bx, double left, double origin, double *x, double *y, double *h) {
    double t = box_edge_px(bx->bord_tw), track = bx->h - t - box_edge_px(bx->bord_bw);
    double ty;
    if (!isc_thumb(track, track, bx->scroll_max, bx->scroll_y, &ty, h)) return 0;
    *x = left + bx->x + bx->w - box_edge_px(bx->bord_rw) - UI_ISCROLL_W;
    *y = origin + bx->top + t + ty;
    return 1;
}

/* The out-of-flow box whose layout holds bx, or -1 for the page's own. */
static int box_anchor(rc_layout *L, const rc_box *bx) {
    for (size_t i = 1; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        const rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        if (S != NULL && S->nbox > 0 && bx >= S->boxes && bx < S->boxes + S->nbox) return anchor;
    }
    return -1;
}

/* Moves a thumb laid out in the out-of-flow box `anchor` to where that box is painted: pinned to the
 * window, and under its transforms (a modal centred by translate(-50%, -50%)). 0 when it is not. */
static int thumb_on_screen(browser_window *w, const rc_layout *L, int anchor, double left, double origin,
                           double *x, double *y, double *h) {
    if (anchor < 0) return 1;
    for (size_t i = 0; i < L->npositioned; ++i) {
        const bt_positioned *pb = &L->positioned[i];
        if (pb->box_index != (size_t)anchor) continue;
        cairo_matrix_t m;
        int any;
        double pin = pinned_dy_at(w, anchor, w->scroll), x1 = *x, y1 = *y + *h + pin;
        *y += pin;
        if (!positioned_matrix(w, L, pb, left, origin + pin, &m, &any)) return 0;
        if (!any) return 1;
        cairo_matrix_transform_point(&m, x, y);
        cairo_matrix_transform_point(&m, &x1, &y1);
        *h = y1 - *y;
        return *h > 0.0;
    }
    return 1;
}

/* Whether any box scrolls at all: most pages have none, and finding the box under the pointer to
 * learn it was a fifteenth of every frame. */
static int anything_scrolls(rc_layout *L) {
    for (size_t i = 0; i < page_layout_count(L); ++i) {
        int anchor;
        double dy;
        rc_layout *S = page_layout_at(L, i, &anchor, &dy);
        for (size_t b = 0; S != NULL && b < S->nbox; ++b) if (S->boxes[b].scroll_max > 0.0) return 1;
    }
    return 0;
}

typedef struct held_thumb { const rc_box *bx; double x, y, h; } held_thumb;

/* The thumb on screen: the held container's, else the one of the container under the pointer. */
static int thumb_now(browser_window *w, held_thumb *t) {
    rc_layout *L = w->lc_layout;
    double content_top, content_h, dy = 0.0;
    if (w->doc == NULL || L == NULL || !anything_scrolls(L)) return 0;
    content_geometry(w, &content_top, &content_h);
    t->bx = NULL;
    for (size_t b = 0; w->iscroll_drag && t->bx == NULL && b < rd_box_count(w->doc); ++b)
        if (rd_box_at(w->doc, b)->node_id == w->iscroll_node) t->bx = scroller_box(L, (int)b, &dy);
    if (!w->iscroll_drag && w->ptr_y >= toolbar_top(w) + UI_TOOLBAR_H)
        t->bx = scroller_around(w, L, box_at_point(w, w->ptr_x, w->ptr_y), 0.0, &dy);
    if (t->bx == NULL) return 0;
    double origin = content_top + page_gutter(w) - w->scroll, left = content_left(w);
    int anchor = box_anchor(L, t->bx);
    double dx = (anchor >= 0) ? L->oof_sub[anchor].dx : 0.0;
    return thumb_rect(t->bx, left + dx, origin + dy, &t->x, &t->y, &t->h)
        && thumb_on_screen(w, L, anchor, left, origin, &t->x, &t->y, &t->h);
}

int iscroll_press(browser_window *w) {
    held_thumb t;
    if (!thumb_now(w, &t) || w->ptr_x < t.x || w->ptr_x > t.x + UI_ISCROLL_W
        || w->ptr_y < t.y || w->ptr_y > t.y + t.h) return 0;
    w->iscroll_node = rd_box_at(w->doc, (size_t)t.bx->block_id)->node_id;
    w->iscroll_grab = w->ptr_y - t.y;
    w->iscroll_drag = 1;
    return 1;
}

void iscroll_drag_to(browser_window *w) {
    held_thumb t;
    if (!thumb_now(w, &t)) { w->iscroll_drag = 0; return; }
    double track = t.bx->h - box_edge_px(t.bx->bord_tw) - box_edge_px(t.bx->bord_bw), ty, th;
    if (!isc_thumb(track, track, t.bx->scroll_max, t.bx->scroll_y, &ty, &th)) return;
    sms_jump(&w->iscroll_anim, isc_from_thumb(track, th, t.bx->scroll_max,
                                              w->ptr_y - w->iscroll_grab - (t.y - ty)));
    iscroll_step(w);
}

void iscroll_paint_thumb(cairo_t *cr, browser_window *w) {
    held_thumb t;
    if (!thumb_now(w, &t)) return;
    set_rgb(cr, w->iscroll_drag ? w->theme.scrollbar_thumb_hot : w->theme.scrollbar_thumb);
    cairo_rectangle(cr, t.x + UI_SCROLLBAR_PAD, t.y, UI_ISCROLL_W - 2.0 * UI_SCROLLBAR_PAD, t.h);
    cairo_fill(cr);
}
