/*
 * bui_frame — one frame: element rects for JS geometry, the positioned layer, lazy images
 * and the layout retained across frames (spec/exact_key.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"


/* The border box of a picture whose margin box is (x, y, ow, oh). */
static void geom_add_replaced(const browser_window *w, const rd_block *b, double x, double y,
                              double ow, double oh, jg_table *g) {
    repl_edges e = replaced_edges(w->doc, b, 0.0);
    double bw = ow - e.ml - e.mr, bh = oh - e.mt - e.mb;
    (void)jg_add_box(g, b->node_id, x + e.ml, y + e.mt, (bw > 0.0) ? bw : 0.0, (bh > 0.0) ? bh : 0.0, 0);
}

/* A getBoundingClientRect is the box AFTER its transforms and its ancestors' (CSSOM View 6.1): the rects
 * added from index `first` on go through the matrix the painter puts on them, or a `translateY(-50%)`
 * login modal reported its fields half its height low and the page aimed every click
 * (elementFromPoint, its own hit-testing) at what is painted above them. The one at `self` is the
 * transformed element's own box, whose place in the flow only `around` moves. */
static void geom_map_range(jg_table *g, size_t first, const cairo_matrix_t *m, size_t self, const cairo_matrix_t *around) {
    const double all[6] = { m->xx, m->yx, m->xy, m->yy, m->x0, m->y0 };
    const double out[6] = { around->xx, around->yx, around->xy, around->yy, around->x0, around->y0 };
    for (size_t i = first; i < g->n; ++i) jg_move(g, i, all, i == self ? out : all);
}

/* geom_map_range over the transforms in L of box `id` and those around it, up to `anchor` (exclusive); a
 * box that renders nothing keeps its rects. own: the rect at `first` is box id's. */
static void geom_flow_range(const browser_window *w, const rc_layout *L, int id, int anchor, double left,
                            double origin, jg_table *g, size_t first, int own) {
    cairo_matrix_t m, around;
    if (g->n <= first || flow_matrix(w, L, id, anchor, left, origin, &m) != FLOW_MOVED) return;
    around = m;
    const pv_box_def *d = own ? rd_box_at(w->doc, (size_t)id) : NULL;
    if (d != NULL && flow_matrix(w, L, d->parent_id, anchor, left, origin, &around) == FLOW_NOT_RENDERED) around = m;
    geom_map_range(g, first, &m, own ? first : SIZE_MAX, &around);
}

/* The rects of one row's content, in document coordinates. */
static void geom_add_row(const browser_window *w, const rc_layout *L, const rc_row *r, double left,
                         double top0, double content_w, jg_table *g) {
    if (r->kind == RC_IMAGE && r->blk != NULL) {   /* <img>, <canvas>: the painted picture */
        int pending;
        double x, y, dw, dh, cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        if (image_row_rect(w, r->blk, left + r->x_off, top0 + r->top, cw, r->flexed, &x, &y, &dw, &dh, &pending))
            (void)jg_add_box(g, r->blk->node_id, x, y, dw, dh, 0);
        return;
    }
    if (r->kind == RC_VIDEO && r->blk != NULL) {
        double x, y, dw, dh, cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        video_row_rect(w, r->blk, left + r->x_off, top0 + r->top, cw, &x, &y, &dw, &dh);
        (void)jg_add_box(g, r->blk->node_id, x, y, dw, dh, 0);
        return;
    }
    if (r->kind == RC_SVG && r->blk != NULL) {
        geom_add_replaced(w, r->blk, left + r->x_off, top0 + r->top, r->bg_w, r->height, g);
        return;
    }
    if (r->kind != RC_TEXT) return;
    double ax = row_align_offset(L, r, content_w);
    for (size_t k = r->first; k < r->first + r->count && k < L->nfrag; ++k) {
        const rc_frag *f = &L->frags[k];
        size_t first = g->n;
        cairo_matrix_t fm;
        int moved = frag_matrix(w, L, r, f, left, top0, &fm) == FLOW_MOVED;
        if (f->repl != NULL && f->repl->kind != RD_INPUT) {
            double asc = (f->repl_asc > 0.0) ? f->repl_asc : f->repl_h;
            geom_add_replaced(w, f->repl, left + r->x_off + ax + f->x,
                              top0 + r->top + r->ascent - asc + f->repl_dy, f->repl_w, f->repl_h, g);
            if (moved) geom_map_range(g, first, &fm, SIZE_MAX, &fm);
            continue;
        }
        (void)jg_add(g, f->node_id, left + r->x_off + ax + f->x, top0 + r->top,
                     f->width, r->height);
        if (moved) geom_map_range(g, first, &fm, SIZE_MAX, &fm);
    }
}

/* The rows and boxes of one layout (the page's or an out-of-flow subtree's own), shifted to
 * document coordinates. `anchor` is the box the subtree hangs from (-1 for the page): its
 * rect is the positioned one, and the zero-area boxes of a sub-layout are not its own. */
static void geom_add_layout(const browser_window *w, const rc_layout *L, double left,
                            double top0, double content_w, int anchor, jg_table *g) {
    for (size_t i = 0; i < L->nrow; ++i) {
        const rc_row *r = &L->rows[i];
        size_t first = g->n;
        geom_add_row(w, L, r, left, top0, content_w, g);
        geom_flow_range(w, L, row_owner_block_id(L, r), anchor, left, top0, g, first, 0);
    }
    for (size_t i = 0; i < L->nbox; ++i) {
        const rc_box *b = &L->boxes[i];
        if (b->block_id < 0) continue;
        if (anchor >= 0 && (b->block_id == anchor || (b->w <= 0.0 && b->h <= 0.0))) continue;
        const pv_box_def *bd = rd_box_at(w->doc, (size_t)b->block_id);
        size_t first = g->n;
        if (bd != NULL)
            (void)jg_add_box(g, bd->node_id, left + b->x, top0 + b->top, b->w, b->h, 0);
        jg_scroller(g, first, b->scroll_y, b->scroll_max);
        geom_flow_range(w, L, b->block_id, anchor, left, top0, g, first, bd != NULL);
    }
}

/* One rect per element from a final layout, in document coordinates (spec/js_geom.md):
 * every text fragment under its node and every in-flow/positioned box under its
 * generating element, the content of a positioned box included. Shared by the window and
 * the headless export so both hand page JS the same geometry for the same layout. `pin` is
 * the scroll a viewport-pinned (position:fixed) box carries in the window, 0 for an export
 * painted at scroll 0. */
void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                             double top0, double content_w, double pin, jg_table *g) {
    const rd_doc *doc = w->doc;
    geom_add_layout(w, L, left, top0, content_w, -1, g);
    for (size_t i = 0; i < L->npositioned; ++i) {
        const bt_positioned *pb = &L->positioned[i];
        const pv_box_def *bd = rd_box_at(doc, pb->box_index);
        double dy = (pin != 0.0 && bt_fixed_pinned(doc->boxes, rd_box_count(doc),
                                                   (int)pb->box_index)) ? pin : 0.0;
        size_t first = g->n;
        if (bd != NULL)
            (void)jg_add_box(g, bd->node_id, left + pb->x, top0 + pb->y + dy, pb->w, pb->h,
                             bd->position == BT_POS_ABSOLUTE || bd->position == BT_POS_FIXED);
        const rc_oof_sub *sub = (L->oof_sub != NULL && pb->box_index < L->noof_sub)
                                ? &L->oof_sub[pb->box_index] : NULL;
        for (size_t b = 0; sub != NULL && sub->L != NULL && b < sub->L->nbox; ++b)
            if (sub->L->boxes[b].block_id == (int)pb->box_index && g->n > first)
                jg_scroller(g, first, sub->L->boxes[b].scroll_y, sub->L->boxes[b].scroll_max);
        if (sub != NULL && sub->L != NULL)
            geom_add_layout(w, sub->L, left + sub->dx, top0 + dy + sub->dy, sub->w,
                            (int)pb->box_index, g);
        cairo_matrix_t m, around;
        int any = 0;
        if (positioned_matrix(w, L, pb, left, top0 + dy, &m, &any) && any) {
            if (bd == NULL || flow_matrix(w, L, bd->parent_id, -1, left, top0 + dy, &around) == FLOW_NOT_RENDERED) around = m;
            geom_map_range(g, first, &m, bd != NULL ? first : SIZE_MAX, &around);
        }
    }
    (void)jg_finish(g);
}

/* Hands the window's final layout to a TRUSTED page's JS. Only for allow.conf AND
 * js.conf (tab_set_geometry re-checks, and so does the worker); resent only when
 * the table, the scroll or the page changed. */
static void publish_geometry(browser_window *w, const rc_layout *L, double left,
                             double content_w, double content_h) {
    if (w->live.tab_worker == NULL || !page_trusted(w)) return;
    double top0 = page_gutter(w);
    jg_table g;
    jg_init(&g);
    g.scroll_y = (int32_t)lround(w->scroll);
    g.view_w = w->width;
    g.view_h = (int32_t)lround(content_h);
    g.doc_w = w->width;
    g.doc_h = (int32_t)lround(L->total_h + 2.0 * top0);
    geom_from_layout(w, L, left, top0, content_w, w->pin_dy, &g);
    uint64_t h = jg_hash(&g);
    /* A moving page changes on every frame; its scripts hear of it a few times a second. */
    if (fc_needs_tick(&w->fc) && w->live.geom_page_ms == w->page_load_mono_ms && now_ms() - w->live.geom_sent_ms < FC_MOTION_GEOM_MS) {
        jg_free(&g);
        return;
    }
    if (h != w->live.geom_hash || w->live.geom_page_ms != w->page_load_mono_ms) {
        /* Background job: the observer callbacks it fires (lazy loaders) may fetch, and a slow
         * server must not freeze the window. BUSY (a tick is running) = try again next paint. */
        if (tab_geometry_async(w->live.tab_worker, &g) == TAB_OK) {
            w->live.geom_hash = h;
            freebug_geometry_sent(w);
            w->live.geom_sent_ms = now_ms();
            w->live.geom_w = g.view_w;
            w->live.geom_h = g.view_h;
            w->live.geom_page_ms = w->page_load_mono_ms;
            /* Observer callbacks (lazy loaders) may have mutated the DOM: pull the
             * refreshed view on the next loop pass without advancing the virtual clock. */
            if (w->live.js_tick_due_ms == 0) {
                w->live.js_tick_due_ms = now_ms() + 30;
                w->live.js_tick_elapsed = 0;
                if (w->live.js_ticks_left < 1) w->live.js_ticks_left = 1;
            }
        }
    }
    jg_free(&g);
}

/* The positioned layer (CSS 2.1 App E steps 8-9): the out-of-flow boxes with z >= 0
 * and the in-flow positioned subtrees deferred behind them (bt_defer_roots), merged
 * by (z, tree order) so an in-flow `position:relative` section that FOLLOWS an
 * absolute backdrop paints above it. With nothing deferred this is exactly the
 * plain loop it replaces. Overflow clips opened for the absolute boxes are closed
 * before a deferred subtree paints, which manages its own. */
/* The canvas background (CSS Backgrounds 3 2.11.2): when <html> declares none, the <body>'s
 * solid background colour paints the WHOLE canvas, behind every other layer -- negative
 * z-index boxes included. Painted once before the negative-z pass, and the body box then skips
 * its own solid fill (canvas_done), so nothing covers the layers that belong above it. */
void paint_canvas_background(cairo_t *cr, rc_layout *L) {
    for (size_t i = 0; i < L->nbox; ++i) {
        rc_box *bx = &L->boxes[i];
        if (!bx->canvas_bg || bx->bg_rgb < 0 || bx->canvas_done) continue;
        double a = (bx->bg_alpha != PV_LEN_UNSET) ? (double)bx->bg_alpha / 100.0 : 1.0;
        if (a <= 0.0) return;
        ui_rgb c = rgb_from_packed(bx->bg_rgb);
        cairo_save(cr);
        cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
        cairo_paint(cr);
        cairo_restore(cr);
        bx->canvas_done = 1;
        return;
    }
}

/* The z-index a deferred root paints at. */
static int defer_root_z(const rd_doc *doc, const rc_layout *L, size_t root) {
    return bt_defer_z(doc->boxes, L->ndefer, L->defer_root, root);
}

/* A deferred root and where it goes: lower z first, then tree order. */
typedef struct root_at { int z; size_t order, root; } root_at;

static int root_at_cmp(const void *pa, const void *pb) {
    const root_at *a = (const root_at *)pa, *b = (const root_at *)pb;
    if (a->z != b->z) return a->z < b->z ? -1 : 1;
    if (a->order != b->order) return a->order < b->order ? -1 : 1;
    return a->root < b->root ? -1 : a->root > b->root;
}

typedef struct positioned_pass {
    cairo_t *cr;
    browser_window *w;
    const ui_theme *th;
    rc_layout *L;
    double left, origin, content_top, content_h, view_w;
    defer_paint_fn paint_deferred;
    void *dctx;
    int ov_stack[OV_MAX_DEPTH];
    int ov_depth;
    char *root_done;       /* per box: that deferred root is painted; NULL = nothing deferred */
    root_at *roots;        /* the deferred roots in paint order; the first `next` are painted */
    size_t nroots, next;
    char *held;            /* per positioned box: waits for the root that holds it */
    char *held_sub;        /* the same for a queued sub-layout subtree; NULL until one waits */
} positioned_pass;

static void pass_close_clips(positioned_pass *p) {
    while (p->ov_depth > 0) { cairo_restore(p->cr); p->ov_depth--; }
}

static void pass_paint_one(positioned_pass *p, const bt_positioned *pb);

/* Paints the queued positive-z sub-layout subtrees that come before positioned box `next` in
 * paint order (all of them when next == NULL): a subtree goes once `next` leaves its anchor's
 * context or stacks at or above it. The positioned boxes inside it that were reached first
 * follow it: they belong to its stacking context. */
static void flush_sub_defer(positioned_pass *p, const bt_positioned *next) {
    browser_window *w = p->w;
    for (int k = 0; k < w->nsub_defer; ) {
        struct sub_defer_item it = w->sub_defer[k];
        int go = (next == NULL);
        if (!go) {
            const pv_box_def *nd = rd_box_at(w->doc, next->box_index);
            int nz = (nd == NULL || nd->z_index == CSS_LEN_UNSET) ? 0 : nd->z_index;
            go = !box_within(w->doc, (int)next->box_index, it.anchor)
                 || (nz >= it.z && !box_within(w->doc, (int)next->box_index, it.root));
        }
        if (!go) { ++k; continue; }
        w->sub_defer[k] = w->sub_defer[--w->nsub_defer];
        cairo_save(p->cr);
        if (it.clip) {
            cairo_rectangle(p->cr, it.clx, it.cly, it.clw > 0 ? it.clw : 0, it.clh > 0 ? it.clh : 0);
            cairo_clip(p->cr);
        }
        paint_oof_sub(p->cr, w, it.sub, it.anchor, it.left, it.origin, it.page_w, it.ct, it.ch, it.root);
        cairo_restore(p->cr);
        for (size_t i = 0; p->held_sub != NULL && i < p->L->npositioned; ++i) {
            if (!p->held_sub[i] || !box_within(w->doc, (int)p->L->positioned[i].box_index, it.root)) continue;
            p->held_sub[i] = 0;
            pass_paint_one(p, &p->L->positioned[i]);
            pass_close_clips(p);
        }
        k = 0;   /* painting those may have queued or flushed others */
    }
}

/* Whether pb waits for a queued subtree that holds it: painted before it, the subtree's own
 * background covered it (the floating labels of a z-index:1 sign-in card). */
static int pass_hold_for_sub(positioned_pass *p, const bt_positioned *pb) {
    for (int k = 0; k < p->w->nsub_defer; ++k) {
        if (!box_within(p->w->doc, (int)pb->box_index, p->w->sub_defer[k].root)) continue;
        if (p->held_sub == NULL) p->held_sub = (char *)calloc(p->L->npositioned + 1, 1);
        if (p->held_sub == NULL) return 0;
        p->held_sub[pb - p->L->positioned] = 1;
        return 1;
    }
    return 0;
}

static void pass_paint_one(positioned_pass *p, const bt_positioned *pb) {
    if (p->w->nsub_defer > 0) {
        pass_close_clips(p);
        flush_sub_defer(p, pb);
        if (pass_hold_for_sub(p, pb)) return;
    }
    p->w->sub_defer_on = 1;
    paint_positioned_one(p->cr, p->w, p->th, pb, p->left, p->origin, p->content_top, p->content_h,
                         p->view_w, p->ov_stack, &p->ov_depth, p->L);
    p->w->sub_defer_on = 0;
}

/* The next unpainted deferred root in paint order, or (size_t)-1. */
static size_t pass_next_root(const positioned_pass *p) {
    return p->next < p->nroots ? p->roots[p->next].root : (size_t)-1;
}

/* Paint order is settled once: looking for the least root before every positioned box was
 * quadratic, on every frame. */
static void pass_sort_roots(positioned_pass *p) {
    const rc_layout *L = p->L;
    p->root_done = (char *)calloc(L->ndefer, 1);
    p->roots = (root_at *)calloc(L->ndefer, sizeof *p->roots);
    if (p->root_done == NULL || p->roots == NULL) {
        free(p->root_done);
        p->root_done = NULL;
        return;
    }
    for (size_t q = 0; q < L->ndefer; ++q)
        if (L->defer_root[q] == (int)q)
            p->roots[p->nroots++] = (root_at){ defer_root_z(p->w->doc, L, q), L->defer_order[q], q };
    qsort(p->roots, p->nroots, sizeof *p->roots, root_at_cmp);
}

/* Paints a deferred root, then the positioned boxes inside it that were reached first. */
static void pass_paint_root(positioned_pass *p, size_t root) {
    pass_close_clips(p);
    p->root_done[root] = 1;
    p->next++;
    p->paint_deferred(p->dctx, (int)root);
    for (size_t i = 0; p->held != NULL && i < p->L->npositioned; ++i) {
        if (!p->held[i] || defer_root_of(p->L, (int)p->L->positioned[i].box_index) != (int)root) continue;
        p->held[i] = 0;
        pass_paint_one(p, &p->L->positioned[i]);
    }
}

void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                                   rc_layout *L, double left, double origin,
                                   double content_top, double content_h, double view_w,
                                   defer_paint_fn paint_deferred, void *dctx) {
    positioned_pass p = { .cr = cr, .w = w, .th = th, .L = L, .left = left, .origin = origin,
                          .content_top = content_top, .content_h = content_h, .view_w = view_w,
                          .paint_deferred = paint_deferred, .dctx = dctx };
    /* Deferred roots are painted in (z, tree order), NOT in box-index order: a root's
     * index and its tree order disagree whenever boxes were registered out of document
     * order (a header opened later than the boxes around it), and walking them by index
     * let one late-ordered root block every earlier-ordered one until the end of the
     * layer -- the in-flow bar of Slashdot's story header then painted OVER its own
     * absolutely positioned byline. */
    if (paint_deferred != NULL && L->ndefer > 0) {
        pass_sort_roots(&p);
        p.held = (char *)calloc(L->npositioned + 1, 1);
    }
    /* Only the leading z<0 run was painted behind the flow: a negative child nested in a
     * positive context sorts after that context (bt_resolve_positioning_ex) and paints
     * here, inside it. */
    size_t neg_prefix = behind_count(w, L);
    for (size_t i = neg_prefix; i < L->npositioned; ++i) {
        const bt_positioned *pb = &L->positioned[i];
        size_t root;
        while ((root = pass_next_root(&p)) != (size_t)-1) {
            int zr = defer_root_z(w->doc, L, root);
            if (zr > pb->z_index ||
                (zr == pb->z_index && L->defer_order[root] > pb->doc_order)) break;
            pass_paint_root(&p, root);
        }
        /* A box inside a root of higher z belongs to that stacking context: painted on its own,
         * the root's background then covered it (the radios of Slashdot's poll). */
        int in = (p.root_done != NULL) ? defer_root_of(L, (int)pb->box_index) : -1;
        if (in >= 0 && p.held != NULL && !p.root_done[in]) { p.held[i] = 1; continue; }
        pass_paint_one(&p, pb);
    }
    pass_close_clips(&p);
    flush_sub_defer(&p, NULL);
    for (size_t root; (root = pass_next_root(&p)) != (size_t)-1; ) pass_paint_root(&p, root);
    pass_close_clips(&p);
    flush_sub_defer(&p, NULL);
    free(p.root_done);
    free(p.roots);
    free(p.held);
    free(p.held_sub);
}

/* The first box of block `bid` (what the old linear scan found), or NULL. */
static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid) {
    const rc_layout *L = c->L;
    if (bid < 0) return NULL;
    if (c->box_of_bid != NULL) {
        if ((size_t)bid >= c->nbid || c->box_of_bid[bid] < 0) return NULL;
        return &L->boxes[c->box_of_bid[bid]];
    }
    for (size_t bi = 0; bi < L->nbox; ++bi)
        if (L->boxes[bi].block_id == bid) return &L->boxes[bi];
    return NULL;
}

/* Builds the frame index into c (spec/group_index.md); on any allocation failure the
 * index stays NULL and the passes scan everything. *blob receives what to free. */
static void flow_index_build(screen_flow_ctx *c, void **blob) {
    const rc_layout *L = c->L;
    *blob = NULL;
    size_t nb = L->nbox, nr = L->nrow, nk = L->ndefer, maxbid = 0;
    for (size_t i = 0; i < nb; ++i)
        if (L->boxes[i].block_id >= 0 && (size_t)L->boxes[i].block_id + 1 > maxbid)
            maxbid = (size_t)L->boxes[i].block_id + 1;
    size_t nsz = 2 * (nk + 1) + nb + nr, nint = nb + nr + maxbid;
    if (nsz < nk || nint < nb) return;
    size_t *z = (size_t *)calloc(nsz ? nsz : 1, sizeof *z);
    int *ik = (int *)calloc(nint ? nint : 1, sizeof *ik);
    if (z == NULL || ik == NULL) { free(z); free(ik); return; }
    int *bkeys = ik, *rkeys = ik + nb, *map = ik + nb + nr;
    for (size_t i = 0; i < nb; ++i) bkeys[i] = defer_root_of(L, L->boxes[i].block_id);
    for (size_t i = 0; i < nr; ++i) rkeys[i] = defer_root_of(L, row_owner_block_id(L, &L->rows[i]));
    for (size_t b = 0; b < maxbid; ++b) map[b] = -1;
    for (size_t i = nb; i-- > 0;)          /* backwards: the FIRST box of a block wins */
        if (L->boxes[i].block_id >= 0) map[L->boxes[i].block_id] = (int)i;
    size_t *bo = z, *ro = z + nk + 1, *bi = z + 2 * (nk + 1), *ri = bi + nb;
    if (gi_build(bkeys, nb, nk, bo, bi) == (size_t)-1 ||
        gi_build(rkeys, nr, nk, ro, ri) == (size_t)-1) {
        free(z); free(ik); return;
    }
    c->dbox_offs = bo; c->dbox_items = bi; c->drow_offs = ro; c->drow_items = ri;
    c->box_of_bid = map; c->nbid = maxbid;
    /* Both blocks hang off one pointer pair; flow_index_free releases them. */
    void **pair = (void **)calloc(2, sizeof *pair);
    if (pair == NULL) {
        free(z); free(ik);
        c->dbox_offs = c->dbox_items = c->drow_offs = c->drow_items = NULL;
        c->box_of_bid = NULL; c->nbid = 0;
        return;
    }
    pair[0] = z; pair[1] = ik;
    *blob = pair;
    /* FREEDOM_FLOW_INDEX_CHECK=1: differential oracle -- every group must be exactly the
     * full scan's selection in the same order, and the map the scan's first box. */
    static int check = -1;
    if (check < 0) check = (getenv("FREEDOM_FLOW_INDEX_CHECK") != NULL);
    if (check) {
        size_t bad = 0;
        for (size_t r = 0; r < nk; ++r) {
            size_t at = bo[r];
            for (size_t i = 0; i < nb; ++i)
                if (defer_wants(L, L->boxes[i].block_id, (int)r))
                    bad += (at >= bo[r + 1] || bi[at++] != i);
            bad += (at != bo[r + 1]);
            at = ro[r];
            for (size_t i = 0; i < nr; ++i)
                if (defer_wants(L, row_owner_block_id(L, &L->rows[i]), (int)r))
                    bad += (at >= ro[r + 1] || ri[at++] != i);
            bad += (at != ro[r + 1]);
        }
        screen_flow_ctx scan = *c;
        scan.box_of_bid = NULL;
        for (size_t i = 0; i < nr; ++i) {
            int bid = row_owner_block_id(L, &L->rows[i]);
            bad += (flow_box_of(c, bid) != flow_box_of(&scan, bid));
        }
        fprintf(stderr, "flow-index check: %zu roots %zu boxes %zu rows, %zu mismatches\n",
                nk, nb, nr, bad);
    }
}

static void flow_index_free(void **blob) {
    if (*blob == NULL) return;
    void **pair = (void **)*blob;
    free(pair[0]); free(pair[1]); free(pair);
    *blob = NULL;
}

/* Paints the in-flow boxes and rows the pass `only_root` serves (see defer_wants):
 * -1 = everything that is not deferred, else exactly one deferred subtree. */
static void paint_screen_inflow(const screen_flow_ctx *c, int only_root) {
    cairo_t *cr = c->cr;
    browser_window *w = c->w;
    rc_layout *Lp = c->L;
    const double origin = c->origin, left = c->left;
    const double content_top = c->content_top, content_h = c->content_h;
    const double content_w = c->content_w;
    /* Overflow clip state: stores block_id of each active overflow:hidden box
     * whose content rect is applied as a cairo clip. clip_depth = number of
     * active saves. A box's own decoration is outside its overflow clip (CSS paints it
     * outside the padding box) and inside those of the boxes around it. */
    int ov_stack[OV_MAX_DEPTH] = {0};
    int ov_depth = 0;

    /* row_done marks rows already painted as part of a grouped box (M1.1
     * increment 4, paint_box_and_direct_rows) so the row loop below doesn't
     * paint them a second time. NULL (calloc(0) or OOM) degrades to "nothing
     * grouped skips" -- every row falls through to the normal ungrouped path,
     * same as before this feature existed. */
    char *row_done = (Lp->nrow > 0) ? (char *)calloc(Lp->nrow, 1) : NULL;
    /* R6: nested compositor — track which in-flow boxes have been painted
     * as part of a parent's stacking-context group to avoid double paint. */
    char *box_done = (Lp->nbox > 0) ? (char *)calloc(Lp->nbox, 1) : NULL;

    /* A deferred pass walks only its root's group (spec/group_index.md); the boxes of
     * other roots are marked done lazily, before the first nested-children walk -- the
     * only other reader of box_done -- exactly as the full pre-marking did. */
    const size_t *bsel = NULL, *rsel = NULL;
    size_t nbsel = Lp->nbox, nrsel = Lp->nrow;
    if (only_root >= 0 && (size_t)only_root < Lp->ndefer && c->dbox_offs != NULL) {
        bsel = c->dbox_items + c->dbox_offs[only_root];
        nbsel = c->dbox_offs[only_root + 1] - c->dbox_offs[only_root];
        rsel = c->drow_items + c->drow_offs[only_root];
        nrsel = c->drow_offs[only_root + 1] - c->drow_offs[only_root];
    }
    int others_marked = (bsel == NULL);
    struct frag_pass outer_pass = w->frag_pass;
    w->frag_pass = (struct frag_pass){ Lp, NULL, only_root, -1 };
    flow_fade whole = { 1.0, w->nfade_open };   /* the deferred root's own opacity: opened by the first item in sight */
    int whole_open = (only_root < 0), gone = 0;
    if (box_done != NULL && bsel == NULL)
        for (size_t i = 0; i < Lp->nbox; ++i)
            if (!defer_wants(Lp, Lp->boxes[i].block_id, only_root)) box_done[i] = 1;
    for (size_t ii = 0; ii < nbsel && !gone; ++ii) {
        size_t i = (bsel != NULL) ? bsel[ii] : ii;
        if (box_done != NULL && box_done[i]) continue;
        const rc_box *bx = &Lp->boxes[i];
        int bid = bx->block_id;
        const pv_box_def *def = (bid >= 0) ? rd_box_at(w->doc, bid) : NULL;
        int is_sc = def ? box_forms_stacking_context(def) : 0;
        cairo_matrix_t around;
        if (!flow_span_shown(w, Lp, bid, -1, left, origin, (double)w->width, origin + bx->top, bx->h,
                             box_ink_reach(bx), content_top, content_h, &around))
            continue;

        flow_fade fade;
        if (!whole_open) { whole_open = 1; gone = !flow_root_open(cr, w, only_root, &whole); }
        if (gone) continue;
        ov_reconcile_box(cr, ov_stack, &ov_depth, w, bid, -1, Lp, origin, left);
        if (!flow_group_open(cr, w, bid, -1, &fade)) continue;
        if (is_sc) {
            if (!others_marked && box_done != NULL) {
                for (size_t k = 0; k < Lp->nbox; ++k)
                    if (!defer_wants(Lp, Lp->boxes[k].block_id, only_root)) box_done[k] = 1;
                others_marked = 1;
            }
            bui_paint_backdrop_blur(cr, def, left + bx->x, origin + bx->top,
                                    bx->w, bx->h);
            int group = bui_group_begin(cr, w, bid);
            paint_box_and_direct_rows(cr, w, Lp, bx, left, origin, content_w,
                                       (double)w->width, content_top, content_h,
                                       -1, row_done);
            if (box_done != NULL) box_done[i] = 1;
            paint_nested_children(cr, w, Lp, bid, left, origin, content_w,
                                  content_top, content_h, box_done, row_done);
            bui_group_end(cr, w, group, bx, left, origin,
                                    &(bui_mask_ctx){ Lp, w->doc, w, -1 });
        } else {
            paint_box_and_direct_rows(cr, w, Lp, bx, left, origin, content_w,
                                       (double)w->width, content_top, content_h,
                                       -1, row_done);
        }
        flow_group_close(cr, w, &fade);
    }
    for (int pass = ROW_PAINT_BAND; pass <= ROW_PAINT_CONTENT; ++pass)
    for (size_t ii = 0; ii < nrsel + (pass == ROW_PAINT_CONTENT ? Lp->nmixed : 0) && !gone; ++ii) {
        int shared = ii >= nrsel;    /* another pass's line: only the fragments that are ours */
        size_t i = shared ? Lp->mixed[ii - nrsel] : (rsel != NULL) ? rsel[ii] : ii;
        if (!shared && row_done != NULL && row_done[i]) continue;
        const rc_row *r = &Lp->rows[i];
        int row_bid = row_owner_block_id(Lp, r);
        if (defer_wants(Lp, row_bid, only_root) == shared || (shared && !row_in_pass(w, Lp, r))) continue;
        /* Skip rows wholly past the bottom of their OWN box when it has overflow:hidden
         * and a declared height (including 0px); one that crosses it is cut by the clip. */
        int skip_overflowed = 0;
        const rc_box *obx = flow_box_of(c, row_bid);
        if (obx != NULL && (obx->box_h > 0 || obx->box_h_set) && obx->h >= 0.0) {
            const pv_box_def *bd = rd_box_at(w->doc, (size_t)row_bid);
            if (bd != NULL && bd->overflow_y != CSS_OF_VISIBLE
                && bd->overflow_y != CSS_OF_UNSET && !iscroll_container(bd)) {
                double box_bottom = obx->top + obx->h;
                if (r->top >= box_bottom - 0.01) skip_overflowed = 1;
            }
        }
        if (skip_overflowed || iscroll_out_of_view(&r->view, r->top, r->height)) continue;
        /* Each row is clipped to the innermost overflow:hidden ancestor's
         * padding-box (the content rect where children paint). */
        double ry = origin + r->top;
        cairo_matrix_t around;
        if (!flow_span_shown(w, Lp, row_bid, -1, left, origin, (double)w->width, ry, r->height, 0.0,
                             content_top, content_h, &around)) continue;
        if (!whole_open) { whole_open = 1; gone = !flow_root_open(cr, w, only_root, &whole); }
        if (gone) continue;
        ov_reconcile(cr, ov_stack, &ov_depth, w, row_bid, -1, Lp, origin, left);
        cairo_save(cr);
        cairo_transform(cr, &around);
        flow_fade fade;
        if (flow_row_open(cr, w, r, row_bid, -1, ry, &fade)) {
            paint_content_row_ex(cr, w, Lp, r, left, ry, content_w, (double)w->width, pass);
            flow_row_close(cr, w, &fade);
        }
        cairo_restore(cr);
    }
    w->frag_pass = outer_pass;
    free(row_done);
    free(box_done);
    /* Pop all overflow clips before painting positioned boxes. */
    while (ov_depth > 0) { cairo_restore(cr); ov_depth--; }
    flow_group_close(cr, w, &whole);
}

static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx) {
    if (href == NULL) return NULL;
    for (size_t i = 0; i < w->image_count; ++i)
        if (w->images[i].href != NULL && strcmp(w->images[i].href, href) == 0) {
            if (idx != NULL) *idx = i;
            return &w->images[i];
        }
    return NULL;
}

/* Fetches the deferred images whose row is within FC_LAZY_IMAGE_MARGIN_PX of the viewport. A
 * deferred image the layout never placed in a row (out-of-flow subtree) loads at once:
 * fail open, content must never stay missing. Only ASKS: the frame never waits for an image, and
 * the one that lands repaints. */
static void load_lazy_images(browser_window *w, const rc_layout *L, double origin,
                            double content_top, double content_h) {
    int any_deferred = 0;
    for (size_t i = 0; i < w->image_count; ++i) if (w->images[i].deferred == IMG_DEFERRED) { any_deferred = 1; break; }
    if (!any_deferred) return;
    unsigned char *seen = (unsigned char *)calloc(w->image_count, 1);
    if (seen == NULL) return;
    for (size_t i = 0; i < L->nrow; ++i) {
        const rc_row *r = &L->rows[i];
        int near = ll_near_viewport(origin + r->top, r->height, content_top, content_h,
                                    FC_LAZY_IMAGE_MARGIN_PX);
        const rd_block *cand[1 + 8];
        size_t nc = 0;
        if (r->kind == RC_IMAGE && r->blk != NULL) cand[nc++] = r->blk;
        else if (r->kind == RC_TEXT)
            for (size_t k = r->first; k < r->first + r->count && nc < 9; ++k)
                if (L->frags[k].repl != NULL) cand[nc++] = L->frags[k].repl;
        for (size_t c = 0; c < nc; ++c) {
            size_t idx = 0;
            ui_image *slot = (cand[c]->kind == RD_IMAGE) ? lazy_slot(w, cand[c]->href, &idx) : NULL;
            if (slot == NULL || slot->deferred != IMG_DEFERRED) continue;
            seen[idx] = 1;
            if (near) image_ask(w, slot->href, &slot->deferred);
        }
    }
    size_t n = rd_count(w->doc);
    for (size_t b = 0; b < n; ++b) {
        const rd_block *bk = rd_at(w->doc, b);
        size_t idx = 0;
        if (bk->kind != RD_IMAGE || bk->href == NULL) continue;
        ui_image *slot = lazy_slot(w, bk->href, &idx);
        if (slot != NULL && slot->deferred == IMG_DEFERRED && !seen[idx]) image_ask(w, slot->href, &slot->deferred);
    }
    free(seen);
}

/* Fetches the deferred CSS background-images whose box is near the viewport (spec/lazy_load.md).
 * Decoration never changes the flow, so no re-layout: the paint that follows uses what loaded. A
 * box the layout never placed loads at once (fail open); a URL already decoded is shared. */
static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,
                                double content_top, double content_h) {
    int any = 0;
    for (size_t i = 0; i < w->bg_image_count; ++i) if (w->bg_images[i].deferred == IMG_DEFERRED) { any = 1; break; }
    if (!any) return;
    for (size_t i = 0; i < w->bg_image_count; ++i) {
        ui_bg_image *slot = &w->bg_images[i];
        if (slot->deferred != IMG_DEFERRED || slot->url == NULL) continue;
        int near = 1;                                  /* unplaced => near */
        for (size_t b = 0; b < L->nbox; ++b) {
            if (L->boxes[b].block_id != slot->box) continue;
            near = ll_near_viewport(origin + L->boxes[b].top, L->boxes[b].h, content_top, content_h,
                                    FC_LAZY_IMAGE_MARGIN_PX);
            break;
        }
        if (!near) continue;
        slot->deferred = IMG_SETTLED;
        const ui_bg_image *twin = NULL;
        for (size_t j = 0; j < w->bg_image_count; ++j)
            if (j != i && !w->bg_images[j].deferred && w->bg_images[j].surface != NULL
                && w->bg_images[j].url != NULL && strcmp(w->bg_images[j].url, slot->url) == 0) {
                twin = &w->bg_images[j]; break;
            }
        if (twin != NULL) {
            slot->surface = cairo_surface_reference(twin->surface);
            slot->nat_w = twin->nat_w; slot->nat_h = twin->nat_h;
            continue;
        }
        image_ask(w, slot->url, &slot->deferred);
    }
}

static void paint_screen_deferred(void *ctx, int root) {
    paint_screen_inflow((const screen_flow_ctx *)ctx, root);
}

/* FREEDOM_JS_PROFILE=1: GUI-side phase timings on stderr (same switch as the worker's). */
double gui_prof_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1.0e6;
}
void gui_prof_log(const char *what, double ms) {
    static int on = -1;
    if (on < 0) on = (getenv("FREEDOM_JS_PROFILE") != NULL);
    if (on) fprintf(stderr, "gui-profile %-14s %7.1f ms\n", what, ms);
}

/* --- The layout retained across frames (spec/exact_key.md) ------------------------------- */

/* Every input layout_doc + position_doc read, observed into k: the document and its serial,
 * the sizes, the whole theme (doubles only: no padding), the toggles, the faces text is
 * measured with, and the state of every image, background and control the layout sizes. */
static void layout_key_build(const browser_window *w, double content_w, double content_h,
                             ek_key *k) {
    ek_reset(k);
    const void *dp = w->doc;
    ek_put(k, &dp, sizeof dp);
    ek_put(k, &w->doc_serial, sizeof w->doc_serial);
    double geo[2] = { content_w, content_h };
    ek_put(k, geo, sizeof geo);
    int ints[6] = { w->width, w->height, w->zoom_pct, w->force_theme, w->reader, w->use_csd };
    ek_put(k, ints, sizeof ints);
    ek_put(k, &w->theme, sizeof w->theme);
    unsigned char caps[3] = { (unsigned char)w->caps.images, (unsigned char)w->caps.css,
                              (unsigned char)w->caps.js };
    ek_put(k, caps, sizeof caps);
    unsigned faces = tsh_face_generation();
    ek_put(k, &faces, sizeof faces);
    unsigned sizes = msp_size_serial(w->live.mse);   /* a <video> without a size has its media's */
    ek_put(k, &sizes, sizeof sizes);
    ek_put(k, &w->image_count, sizeof w->image_count);
    for (size_t i = 0; i < w->image_count; ++i) {
        const ui_image *im = &w->images[i];
        const void *href = im->href;
        int st[4] = { im->deferred, im->surface != NULL, im->nat_w, im->nat_h };
        ek_put(k, &href, sizeof href);
        ek_put(k, st, sizeof st);
    }
    ek_put(k, &w->bg_image_count, sizeof w->bg_image_count);
    for (size_t i = 0; i < w->bg_image_count; ++i) {
        const ui_bg_image *bg = &w->bg_images[i];
        const void *url = bg->url;
        int st[5] = { bg->deferred, bg->surface != NULL, bg->nat_w, bg->nat_h, bg->box };
        ek_put(k, &url, sizeof url);
        ek_put(k, st, sizeof st);
    }
    ek_put(k, &w->input_count, sizeof w->input_count);
    ek_put(k, &w->focused_input, sizeof w->focused_input);
    for (size_t i = 0; i < w->input_count; ++i) {
        const void *blk = w->inputs[i].blk;
        size_t st[2] = { (size_t)w->inputs[i].checked, w->inputs[i].field.len };   /* a select's choice changes no size */
        ek_put(k, &blk, sizeof blk);
        ek_put(k, st, sizeof st);
    }
}

/* First difference between two layouts of the same inputs, or NULL when they are the same
 * geometry: the differential oracle FREEDOM_LAYOUT_CACHE_CHECK=1 runs on every hit. */
/* sticky_apply and iscroll_apply add and take away in place, so a sum may differ in its last bits. */
static int same_y(double a, double b) { return fabs(a - b) < 1e-6; }

static const char *layout_diff(const rc_layout *a, const rc_layout *b) {
    if (a->total_h != b->total_h) return "total_h";
    if (a->nrow != b->nrow || a->nfrag != b->nfrag || a->nbox != b->nbox) return "counts";
    if (a->npositioned != b->npositioned || a->ndefer != b->ndefer) return "positioned counts";
    for (size_t i = 0; i < a->nrow; ++i) {
        const rc_row *x = &a->rows[i], *y = &b->rows[i];
        if (x->kind != y->kind || !same_y(x->top, y->top) || x->height != y->height ||
            x->ascent != y->ascent || x->first != y->first || x->count != y->count ||
            x->x_off != y->x_off || x->bg_rgb != y->bg_rgb || x->bg_w != y->bg_w ||
            x->align != y->align || x->blk != y->blk || x->hidden != y->hidden)
            return "row";
    }
    for (size_t i = 0; i < a->nfrag; ++i) {
        const rc_frag *x = &a->frags[i], *y = &b->frags[i];
        if (x->x != y->x || x->width != y->width || x->font_size != y->font_size ||
            x->len != y->len || x->block_id != y->block_id || x->node_id != y->node_id ||
            x->href != y->href || x->repl != y->repl || memcmp(&x->color, &y->color, sizeof x->color) ||
            (x->len > 0 && (x->text == NULL || y->text == NULL || memcmp(x->text, y->text, x->len))))
            return "fragment";
    }
    for (size_t i = 0; i < a->nbox; ++i) {
        const rc_box *x = &a->boxes[i], *y = &b->boxes[i];
        if (x->x != y->x || !same_y(x->top, y->top) || x->w != y->w || x->h != y->h ||
            x->block_id != y->block_id || x->bg_rgb != y->bg_rgb)
            return "box";
    }
    for (size_t i = 0; i < a->npositioned; ++i) {
        const bt_positioned *x = &a->positioned[i], *y = &b->positioned[i];
        if (x->box_index != y->box_index || x->z_index != y->z_index || x->x != y->x ||
            !same_y(x->y, y->y) || x->w != y->w || x->h != y->h)
            return "positioned";
    }
    for (size_t i = 0; i < a->ndefer; ++i)
        if (a->defer_root[i] != b->defer_root[i]) return "defer_root";
    return NULL;
}

/* Lays the document out for this frame and returns the layout to paint: the retained one when
 * every observed input is unchanged, else a fresh one, which is then retained. NULL only when
 * the retained slot cannot be allocated; the caller then lays out into its own. */
rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                                   double content_h) {
    if (w->lc_layout == NULL) {
        w->lc_layout = (rc_layout *)calloc(1, sizeof *w->lc_layout);
        if (w->lc_layout == NULL) return NULL;
        ek_init(&w->lc_key);
        ek_init(&w->lc_probe);
        w->lc_key.bad = 1;   /* nothing retained yet: never a hit */
    }
    layout_key_build(w, content_w, content_h, &w->lc_probe);
    iscroll_page(w);
    rc_layout *L = w->lc_layout;
    if (ek_equal(&w->lc_probe, &w->lc_key)) {
        if (iscroll_apply(w, L, 0)) ++w->lc_gen;
        iscroll_settle(w, L);
        if (sticky_apply(w, L, w->scroll - page_gutter(w), content_h)) ++w->lc_gen;
        static int check = -1;
        if (check < 0) check = (getenv("FREEDOM_LAYOUT_CACHE_CHECK") != NULL);
        if (check) {
            rc_layout F;
            layout_doc(cr, w, content_w, &F);
            position_doc(cr, w, content_w, content_h, &F);
            const char *why = layout_diff(L, &F);
            if (why != NULL) {
                fprintf(stderr, "layout cache: stale hit (%s)\n", why);
                abort();
            }
            rc_free(&F);
        }
        gui_prof_log("layout(cached)", 0.0);
        return L;
    }
    rc_free(L);
    ++w->lc_gen;
    double prof_t0 = gui_prof_now_ms();
    layout_doc(cr, w, content_w, L);
    double prof_t1 = gui_prof_now_ms();
    position_doc(cr, w, content_w, content_h, L);
    gui_prof_log("layout_doc", prof_t1 - prof_t0);
    gui_prof_log("position_doc", gui_prof_now_ms() - prof_t1);
    ek_swap(&w->lc_key, &w->lc_probe);
    iscroll_settle(w, L);
    return L;
}

/* Releases the retained layout (window teardown). Idempotent. */
void layout_cache_free(browser_window *w) {
    fip_clear_hits(w);
    w->nmbar = 0;
    if (w->lc_layout == NULL) return;
    rc_free(w->lc_layout);
    free(w->lc_layout);
    w->lc_layout = NULL;
    ek_free(&w->lc_key);
    ek_free(&w->lc_probe);
}

void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                             double content_h) {
    const ui_theme *th = &w->theme;
    double left = content_left(w);
    double content_w = content_width(w);

    /* The layout is retained across frames while its inputs stay the same (scroll, hover,
     * animation, caret blink: spec/exact_key.md); Lown only when the retained slot cannot be
     * allocated. */
    rc_layout Lown;
    rc_layout *Lp = NULL;
    int owned = 0;
    double origin;
    {
        Lp = layout_for_frame(cr, w, content_w, content_h);
        if (Lp == NULL) {
            layout_doc(cr, w, content_w, &Lown);
            position_doc(cr, w, content_w, content_h, &Lown);
            Lp = &Lown;
            owned = 1;
            ++w->lc_gen;
        }
        w->content_total_h = Lp->total_h;  /* cached for the scrollbar */
        fip_sync(w, Lp);
        fip_reveal(w, content_h);

        double max_scroll = Lp->total_h - content_h;
        if (max_scroll < 0.0) max_scroll = 0.0;
        if (w->scroll < 0.0) w->scroll = 0.0;
        if (w->scroll > max_scroll) w->scroll = max_scroll;
        if (sticky_apply(w, Lp, w->scroll - page_gutter(w), content_h)) ++w->lc_gen;
        origin = content_top + page_gutter(w) - w->scroll;
        load_lazy_images(w, Lp, origin, content_top, content_h);
    }
    w->pin_dy = w->scroll;
    double prof_g0 = gui_prof_now_ms();
    publish_geometry(w, Lp, left, content_w, content_h);
    load_lazy_bg_images(w, Lp, origin, content_top, content_h);
    gui_prof_log("geometry", gui_prof_now_ms() - prof_g0);

    /* Stage 2, negative z-index PAINTS FIRST: CSS 2.1 App E layer 1 (NEG_Z)
     * precedes the in-flow BLOCK/FLOAT/INLINE layers, so an overlapping in-flow
     * box or text run must cover a negative-z positioned box, not the other way
     * around. cx_sort (M1.1, box_tree.c) already groups Lp->positioned by layer, so
     * every z<0 entry is a contiguous prefix of the array. */
    {
        paint_canvas_background(cr, Lp);
        int neg_ov_stack[OV_MAX_DEPTH] = {0};
        int neg_ov_depth = 0;
        for (size_t i = 0, behind = behind_count(w, Lp); i < behind; ++i) {
            if (negz_owner_box(w, Lp, &Lp->positioned[i]) >= 0) continue;
            paint_positioned_one(cr, w, th, &Lp->positioned[i], left, origin,
                                 content_top, content_h, (double)w->width,
                                 neg_ov_stack, &neg_ov_depth, Lp);
        }
        while (neg_ov_depth > 0) { cairo_restore(cr); neg_ov_depth--; }
    }

    screen_flow_ctx sfc = { cr, w, Lp, origin, left, content_top, content_h, content_w,
                            rd_box_count(w->doc), NULL, NULL, NULL, NULL, NULL, 0 };
    void *flow_index = NULL;
    if (Lp->ndefer > 0) flow_index_build(&sfc, &flow_index);
    double prof_i0 = gui_prof_now_ms();
    paint_screen_inflow(&sfc, -1);
    double prof_i1 = gui_prof_now_ms();
    gui_prof_log("paint_inflow", prof_i1 - prof_i0);

    /* Stage 2, non-negative z-index PAINTS ABOVE in-flow content (App E layers
     * ZERO_Z/POS_Z), honouring overflow:hidden ancestor clipping (ov_reconcile) --
     * a positioned box inside e.g. a <div style="overflow:hidden"> is clipped to
     * that ancestor's padding-box. In-flow positioned subtrees that follow an
     * absolute box in the tree are interleaved by paint_positioned_layer. */
    paint_positioned_layer(cr, w, th, Lp, left, origin, content_top, content_h,
                           (double)w->width, paint_screen_deferred, &sfc);
    gui_prof_log("paint_positioned", gui_prof_now_ms() - prof_i1);
    flow_index_free(&flow_index);
    for (size_t i = 0; i < Lp->nbox; ++i) Lp->boxes[i].canvas_done = 0;
    w->pin_dy = 0.0;
    if (owned) rc_free(&Lown);
}
