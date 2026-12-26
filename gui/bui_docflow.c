/*
 * bui_docflow — the document flow driver: positioned box counts, document height as its
 * scrollable overflow, and native form control rows.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
                           double vp_h, rc_layout *L);


/* Stage 2f (spec/box_engine.md): number of absolute/fixed boxes STRICTLY above box
 * `a` on its parent chain -- the nesting depth that orders the sub-layouts so an
 * enclosing subtree is placed before anything positioned inside it. Bounded by
 * the box count (a hostile parent cycle terminates). */
static int oof_depth(const rd_doc *doc, size_t a) {
    size_t nbox = rd_box_count(doc);
    int d = 0;
    int cur = rd_box_at(doc, a)->parent_id;
    for (size_t steps = 0; cur >= 0 && (size_t)cur < nbox && steps <= nbox; ++steps) {
        const pv_box_def *b = rd_box_at(doc, (size_t)cur);
        if (b->position == BT_POS_ABSOLUTE || b->position == BT_POS_FIXED) ++d;
        cur = b->parent_id;
    }
    return d;
}

/* Box a is that of the picture its first run is. */
static int abs_is_replaced(const rd_doc *doc, size_t run, int a) {
    const rd_block *b = rd_at(doc, run);
    return b != NULL && (b->kind == RD_IMAGE || b->kind == RD_SVG) && (b->own_box_id == a || b->block_id == a);
}

_Static_assert(CSS_AK_CENTER == 5 && CSS_AK_END == 4 && CSS_FD_COLUMN == 3 && CSS_FD_COLUMN_REVERSE == 4,
               "fx_abspos_static takes these by number");

/* Stage 2f: lays out every out-of-flow subtree with layout_doc itself (outermost
 * first) and records its geometry for the solver. On return gw/gh hold the
 * anchors' real border boxes, the sub-layouts' own boxes are placed (gx..gh,
 * in_flow, placed) so a nested absolute box finds its containing block, nested
 * static positions are translated into page space, and L->oof_sub owns each
 * sub-layout with its translation. Any allocation failure leaves the remaining
 * anchors on the Stage 2d approximation (fail-open: content never vanishes). */
static void oof_sublayouts(cairo_t *cr, const browser_window *w, double content_w,
                           double vp_h, rc_layout *L, double *gx, double *gy,
                           double *gw, double *gh, char *in_flow, char *placed) {
    const rd_doc *doc = w->doc;
    size_t nbox = rd_box_count(doc), nblk = rd_count(doc);
    if (nbox == 0 || nblk == 0 || nbox > BT_MAX_POSITIONED) return;

    size_t *first = (size_t *)malloc(nbox * sizeof *first);
    size_t *endb = (size_t *)calloc(nbox, sizeof *endb);
    pv_box_def *vboxes = (pv_box_def *)malloc(nbox * sizeof *vboxes);
    browser_window *vw = (browser_window *)malloc(sizeof *vw);
    rc_oof_sub *subs = (rc_oof_sub *)calloc(nbox, sizeof *subs);
    if (first == NULL || endb == NULL || vboxes == NULL || vw == NULL || subs == NULL) {
        free(first); free(endb); free(vboxes); free(vw); free(subs);
        return;
    }
    for (size_t a = 0; a < nbox; ++a) first[a] = (size_t)-1;

    /* The consecutive block run of every anchor's subtree: a block belongs to each
     * absolute/fixed box on its chain. */
    int maxd = 0;
    for (size_t i = 0; i < nblk; ++i) {
        const rd_block *b = rd_at(doc, i);
        if (b->block_id < 0 || (size_t)b->block_id >= nbox) continue;
        int cur = b->block_id;
        for (size_t steps = 0; cur >= 0 && (size_t)cur < nbox && steps <= nbox; ++steps) {
            const pv_box_def *bd = rd_box_at(doc, (size_t)cur);
            if ((bd->position == BT_POS_ABSOLUTE || bd->position == BT_POS_FIXED)
                && !in_flow[cur]) {
                if (first[cur] == (size_t)-1) {
                    first[cur] = i;
                    int d = oof_depth(doc, (size_t)cur);
                    if (d > maxd) maxd = d;
                }
                endb[cur] = i + 1;
            }
            cur = bd->parent_id;
        }
    }

    memcpy(vboxes, doc->boxes, nbox * sizeof *vboxes);
    memcpy(vw, w, sizeof *vw);
    rd_doc vd = *doc;
    vd.boxes = vboxes;
    /* Page-level centring of the root (<html> max-width) is the PAGE's, not the
     * subtree's. */
    vd.html_max_width = -1;
    vd.html_margin_top = 0;
    vd.html_center = 0;
    /* The root insets (UA body margin) are the page's too: a subtree laid out
     * with them started every absolute box 8px down. */
    for (int k = 0; k < 4; ++k) vd.root_m[k] = 0;
    vw->doc = &vd;

    for (int depth = 0; depth <= maxd && depth < (int)BT_MAX_DEPTH; ++depth) {
        for (size_t a = 0; a < nbox; ++a) {
            if (first[a] == (size_t)-1 || oof_depth(doc, a) != depth) continue;
            const pv_box_def *bd = rd_box_at(doc, a);
            /* visibility:hidden is laid out like any box (CSS 2.1 §11.2): it paints
             * nothing and takes no clicks (paint_positioned_one, hit tests), but page JS
             * measures it -- GitHub's carousel sizes itself from its hidden slides. */

            double cbx, cby, cbw, cbh;
            bt_containing_block(doc->boxes, nbox, a, gx, gy, gw, gh, placed,
                                content_w, vp_h, &cbx, &cby, &cbw, &cbh);
            (void)cbx; (void)cby;
            int both_w = 0, both_h = 0;
            double avail_w = bt_oof_avail(bd->inset_left, bd->inset_left_pct,
                                          bd->inset_right, bd->inset_right_pct,
                                          cbw, &both_w);
            double avail_h = bt_oof_avail(bd->inset_top, bd->inset_top_pct,
                                          bd->inset_bottom, bd->inset_bottom_pct,
                                          cbh, &both_h);
            /* The margin box's width (CSS 2.1 10.3.7): declared width or both
             * insets -> the available width (the box fills it, capped by its own
             * width); otherwise shrink-to-fit, the Stage 2d measurement (content
             * + padding + border) plus the horizontal margins. */
            int declared_w = (bd->box_w > 0 || bd->box_w_pct != 0);
            const int replaced = abs_is_replaced(doc, first[a], (int)a);
            double W = avail_w;
            if (declared_w) {
                /* A declared width wins over the room left by the insets
                 * (CSS 2.1 10.3.7): `left:50%; width:100%` is as wide as the
                 * containing block, not as wide as what remains of it. */
                double dw = (bd->box_w > 0) ? (double)bd->box_w
                                            : cbw * (double)bd->box_w_pct / 1000.0;
                /* The sub-layout's content width is the box itself: left as a percentage
                 * the width would be taken a second time, of its own result. */
                if (bd->box_w <= 0 && dw >= 1.0) {
                    vboxes[a].box_w = (int)(dw + 0.5);
                    vboxes[a].box_w_pct = 0;
                }
                if (bd->box_sizing != CSS_BOXS_BORDER)
                    dw += box_pad_px(bd->pad_l, bd->pad_l_pct, cbw)
                        + box_pad_px(bd->pad_r, bd->pad_r_pct, cbw)
                        + box_edge_px(bd->bord_lw) + box_edge_px(bd->bord_rw);
                if (dw > 0.0) W = dw;
            }
            /* The measure of a picture is the picture: the frame is its box's (replaced_edges). */
            if (replaced && !declared_w)
                gw[a] += box_pad_px(bd->pad_l, bd->pad_l_pct, cbw) + box_pad_px(bd->pad_r, bd->pad_r_pct, cbw)
                       + box_edge_px(bd->bord_lw) + box_edge_px(bd->bord_rw);
            if (!declared_w && !both_w) {
                double pl = box_pad_px(bd->pad_l, bd->pad_l_pct, cbw);
                double pr = box_pad_px(bd->pad_r, bd->pad_r_pct, cbw);
                double ml = bx_lp_px(bd->box_l, bd->box_l_pct, cbw) - pl;
                double mr = bx_lp_px(bd->box_r, bd->box_r_pct, cbw) - pr;
                double shrink = gw[a] + (ml > 0.0 ? ml : 0.0) + (mr > 0.0 ? mr : 0.0);
                if (shrink < W) W = shrink;
                else if (shrink > W) {
                    /* Never below what the content cannot break: a `nowrap` menu under a 22px button. */
                    double floor_w = pl + pr + box_edge_px(bd->bord_lw) + box_edge_px(bd->bord_rw)
                                   + (ml > 0.0 ? ml : 0.0) + (mr > 0.0 ? mr : 0.0)
                                   + box_min_content_w(cr, w, &w->theme, doc, first[a], endb[a], (int)a, content_w);
                    if (floor_w > shrink) floor_w = shrink;
                    if (floor_w > W) W = floor_w;
                }
                /* min-width floors the used width (CSS 2.1 10.4) before the content is laid out in
                 * it: YouTube's suggestion list (`min-width:492px`) laid its rows at their text. */
                double min_w = box_min_width(bd, cbw);
                if (min_w > 0.0) {
                    double mnw = min_w + (ml > 0.0 ? ml : 0.0) + (mr > 0.0 ? mr : 0.0);
                    if (bd->box_sizing != CSS_BOXS_BORDER)
                        mnw += pl + pr + box_edge_px(bd->bord_lw) + box_edge_px(bd->bord_rw);
                    if (W < mnw) W = mnw;
                }
            }
            /* A picture takes its own size (CSS 2.1 10.3.8), and its margins only place it, below:
             * its box must not spend them too. */
            double rep_ml = 0.0, rep_mt = 0.0;
            if (replaced) {
                rep_ml = bx_lp_px(bd->box_l, bd->box_l_pct, cbw) - box_pad_px(bd->pad_l, bd->pad_l_pct, cbw);
                rep_mt = (bd->box_mt != PV_LEN_UNSET && bd->box_mt != PV_LEN_AUTO)
                         ? bx_lp_px(bd->box_mt, bd->box_mt_pct, cbw) : 0.0;
                double rmr = bx_lp_px(bd->box_r, bd->box_r_pct, cbw) - box_pad_px(bd->pad_r, bd->pad_r_pct, cbw);
                if (!declared_w && both_w && gw[a] < W) W = gw[a];
                else if (!declared_w && !both_w) W -= fmax(rep_ml, 0.0) + fmax(rmr, 0.0);
                vboxes[a].box_l = bd->pad_l; vboxes[a].box_l_pct = bd->pad_l_pct;
                vboxes[a].box_r = bd->pad_r; vboxes[a].box_r_pct = bd->pad_r_pct;
                vboxes[a].box_mt = vboxes[a].box_mb = PV_LEN_UNSET;
                vboxes[a].box_mt_pct = vboxes[a].box_mb_pct = 0;
                vboxes[a].box_center = 0;
            }
            if (W < 1.0) W = 1.0;
            if (bd->box_min_w_pct != 0) {
                vboxes[a].box_min_w = (int)(box_min_width(bd, cbw) + 0.5);
                vboxes[a].box_min_w_pct = 0;
            }
            if (bd->box_min_h_pct > 0 && cbh > 0.0) {
                double mnh = fmin(cbh * (double)bd->box_min_h_pct / 1000.0, (double)CSS_LEN_MAX);
                vboxes[a].box_min_h = (int)(mnh + 0.5);
                vboxes[a].box_min_h_pct = 0;
            }
            /* A max-width is a share of the containing block, not of the shrunk column. */
            if (bd->box_mw_pct != 0) {
                double cap = bx_width_cap(bd->box_mw, bd->box_mw_pct, cbw);
                vboxes[a].box_mw = (cap >= 1.0) ? (int)(cap + 0.5) : 0;
                vboxes[a].box_mw_pct = 0;
            }

            vboxes[a].position = BT_POS_STATIC;
            vboxes[a].parent_id = -1;
            /* height:auto between two declared insets is FORCED before layout
             * (CSS 2.1 10.6.4), so a flex column inside centres against it. */
            /* A `height: <percentage>` the style pass could not resolve (an
             * absolute box whose containing block has no declared height) is
             * resolved here against the containing block's laid-out height
             * (CSS 2.1 10.5); the containing block is the positioned ancestor's
             * padding box, which this uses as its border box (exact unless that
             * ancestor has a border). */
            int pct_h = (bd->box_h_pct != 0 && bd->box_h == 0 && !bd->box_h_set);
            /* A replaced box keeps its own height: `auto` there is not the room between the insets (10.6.5). */
            if (((both_h && !replaced) || pct_h) && bd->box_h == 0 && !bd->box_h_set) {
                double mt = (bd->box_mt != PV_LEN_UNSET)
                            ? bx_lp_px(bd->box_mt, bd->box_mt_pct, cbw) : 0.0;
                double mb = (bd->box_mb != PV_LEN_UNSET)
                            ? bx_lp_px(bd->box_mb, bd->box_mb_pct, cbw) : 0.0;
                double H = (pct_h ? cbh * (double)bd->box_h_pct / 1000.0 : avail_h)
                           - (pct_h ? 0.0 : mt + mb);
                if (bd->box_sizing != CSS_BOXS_BORDER)
                    H -= box_pad_px(bd->pad_t, bd->pad_t_pct, cbw)
                       + box_pad_px(bd->pad_b, bd->pad_b_pct, cbw)
                       + box_edge_px(bd->bord_tw) + box_edge_px(bd->bord_bw);
                if (H < 0.0) H = 0.0;
                vboxes[a].box_h = (int)(H + 0.5);
                vboxes[a].box_h_set = 1;
            }
            vd.blocks = doc->blocks + first[a];
            vd.count = endb[a] - first[a];
            vd.oof_view_root = (int)a + 1;

            rc_layout *Ls = (rc_layout *)malloc(sizeof *Ls);
            if (Ls == NULL) { vboxes[a] = *bd; continue; }
            layout_doc(cr, vw, W, Ls);
            vboxes[a] = *bd;   /* the next anchor sees the real tree again */

            /* The sub-layout owns the anchor's subtree. A run's container/float membership
             * can make layout_doc open boxes above it (the page's <body>, a nav wrapper);
             * those belong to the page layout, so here they have no area: they paint
             * nothing over the page and never register as in-flow geometry below. */
            for (size_t k = 0; k < Ls->nbox; ++k) {
                rc_box *rb = &Ls->boxes[k];
                if (rb->block_id >= 0
                    && bt_in_subtree(doc->boxes, nbox, a, (size_t)rb->block_id)) continue;
                rb->w = 0.0;
                rb->h = 0.0;
            }

            /* The anchor's border box in sub-layout space (union of fragments). */
            double bx0 = 0.0, by0 = 0.0, bx1 = W, by1 = Ls->total_h;
            int got = 0;
            for (size_t k = 0; k < Ls->nbox; ++k) {
                const rc_box *rb = &Ls->boxes[k];
                if (rb->block_id != (int)a) continue;
                if (!got || rb->x < bx0) bx0 = rb->x;
                if (!got || rb->top < by0) by0 = rb->top;
                if (!got || rb->x + rb->w > bx1) bx1 = rb->x + rb->w;
                if (!got || rb->top + rb->h > by1) by1 = rb->top + rb->h;
                got = 1;
            }
            gw[a] = (bx1 - bx0 > 0.0) ? bx1 - bx0 : 1.0;
            gh[a] = (by1 - by0 > 0.0) ? by1 - by0 : 1.0;

            /* The flow never met this box (its run came before its item's first line): the
             * static position is the content corner of its laid-out parent. */
            if (!L->oof_static_set[a] && bd->parent_id >= 0 && (size_t)bd->parent_id < nbox &&
                placed[bd->parent_id]) {
                size_t p = (size_t)bd->parent_id;
                const pv_box_def *pd = rd_box_at(doc, p);
                double l = box_edge_px(pd->bord_lw) + box_pad_px(pd->pad_l, pd->pad_l_pct, gw[p]);
                double t = box_edge_px(pd->bord_tw) + box_pad_px(pd->pad_t, pd->pad_t_pct, gw[p]);
                double ax = 0.0, ay = 0.0;
                const pv_cont_def *fc = flex_container_of(doc, (int)p);
                if (fc != NULL) {   /* Flexbox 4.1: placed as the container's sole item */
                    double cw = gw[p] - l - box_edge_px(pd->bord_rw) - box_pad_px(pd->pad_r, pd->pad_r_pct, gw[p]);
                    double ch = gh[p] - t - box_edge_px(pd->bord_bw) - box_pad_px(pd->pad_b, pd->pad_b_pct, gw[p]);
                    fx_abspos_static(fc->justify, fc->align_items, fc->direction, cw, ch,
                                     bx1 - bx0, by1 - by0, &ax, &ay);
                }
                oof_static_note(L, a, gx[p] + l + ax, gy[p] + t + ay);
            }
            double px = 0.0, py = 0.0;
            (void)bt_position_of(doc->boxes, nbox, a, gx, gy, gw, gh, L->oof_sx, L->oof_sy, placed,
                                 content_w, vp_h, &px, &py);
            /* The solver places the border box; a left/static-anchored box keeps its
             * own left margin (the margin box starts at the anchor point), a right-
             * anchored one ends at it. Same for the vertical axis. */
            int right_anchored = (bd->inset_left == PV_LEN_UNSET || bd->inset_left == PV_LEN_AUTO)
                                 && bd->inset_left_pct == 0
                                 && !((bd->inset_right == PV_LEN_UNSET || bd->inset_right == PV_LEN_AUTO)
                                      && bd->inset_right_pct == 0);
            int bottom_anchored = (bd->inset_top == PV_LEN_UNSET || bd->inset_top == PV_LEN_AUTO)
                                  && bd->inset_top_pct == 0
                                  && !((bd->inset_bottom == PV_LEN_UNSET || bd->inset_bottom == PV_LEN_AUTO)
                                       && bd->inset_bottom_pct == 0);
            double mr = bx_lp_px(bd->box_r, bd->box_r_pct, cbw) - box_pad_px(bd->pad_r, bd->pad_r_pct, cbw);
            double mb = (bd->box_mb != PV_LEN_UNSET) ? bx_lp_px(bd->box_mb, bd->box_mb_pct, cbw) : 0.0;
            double dx = right_anchored ? px - bx0 - mr : px + rep_ml;
            double dy = bottom_anchored ? py - by0 - mb : py + rep_mt;
            if (both_w && (declared_w || replaced))
                dx += bt_abs_auto_offset(avail_w - gw[a] - ((bd->oof_mauto & PV_MAUTO_RIGHT) ? 0.0 : mr),
                                         bd->oof_mauto & PV_MAUTO_LEFT, bd->oof_mauto & PV_MAUTO_RIGHT, 1);
            if (both_h)
                dy += bt_abs_auto_offset(avail_h - gh[a] - ((bd->oof_mauto & PV_MAUTO_BOTTOM) ? 0.0 : mb),
                                         bd->oof_mauto & PV_MAUTO_TOP, bd->oof_mauto & PV_MAUTO_BOTTOM, 0);
            subs[a].L = Ls;
            subs[a].dx = dx;
            subs[a].dy = dy;
            subs[a].w = W;

            gx[a] = bx0 + dx;
            gy[a] = by0 + dy;
            placed[a] = 1;
            for (size_t k = 0; k < Ls->nbox; ++k) {
                const rc_box *rb = &Ls->boxes[k];
                int b = rb->block_id;
                if (b < 0 || (size_t)b >= nbox || b == (int)a) continue;
                if (rb->w <= 0.0 && rb->h <= 0.0) continue;   /* foreign box, zeroed above */
                gx[b] = rb->x + dx;
                gy[b] = rb->top + dy;
                gw[b] = rb->w;
                gh[b] = rb->h;
                in_flow[b] = 1;
                placed[b] = 1;
            }
            for (size_t k = 0; k < nbox; ++k) {
                L->cut_off[k] |= Ls->cut_off[k];
                if (!Ls->oof_static_set[k]) continue;
                oof_static_note(L, k, Ls->oof_sx[k] + dx, Ls->oof_sy[k] + dy);
            }
        }
    }

    L->oof_sub = subs;
    L->noof_sub = nbox;
    free(first); free(endb); free(vboxes); free(vw);
}

/* The lower edge of the rect (x, y, bw, bh) seen through m. */
static double moved_bottom(const cairo_matrix_t *m, double x, double y, double bw, double bh) {
    double low = -HUGE_VAL;
    for (int k = 0; k < 4; ++k) {
        double px = x + ((k & 1) ? bw : 0.0), py = y + ((k & 2) ? bh : 0.0);
        cairo_matrix_transform_point(m, &px, &py);
        low = fmax(low, py);
    }
    return low;
}

/* Whether a box around `id` cuts what leaves it, or is moving now: a page does not grow and shrink with an
 * animation. */
static int cut_or_moving(const rd_doc *doc, int id) {
    size_t nbox = rd_box_count(doc);
    for (size_t guard = 0; id >= 0 && (size_t)id < nbox && guard < nbox; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d->mo != NULL && (d->mo->mask & CMO_G_TRANSFORM)) return 1;
        id = d->parent_id;
        const pv_box_def *up = (id >= 0 && (size_t)id < nbox) ? rd_box_at(doc, (size_t)id) : NULL;
        if (up != NULL && ov_box_clips(up)) return 1;
    }
    return 0;
}

/* The document is as tall as its tallest THING, not as its root box: the scrollable
 * overflow of the page covers every box and positioned box (CSS Overflow 3 section 2.2).
 * `html, body { height: 100% }` ends the body box at the viewport height while its
 * content overflows it visibly; sizing the scrollbar from the flow height alone stopped
 * such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flow rows at all. Folded into total_h so the window, the PNG export, --dump-layout
 * and the geometry published to scripts all read ONE extent. */
static void extend_total_to_overflow(const browser_window *w, rc_layout *L) {
    double h = L->total_h;
    cairo_matrix_t m;
    for (size_t i = 0; i < L->nbox; ++i) {
        double bot = L->boxes[i].top + L->boxes[i].h;
        if (L->boxes[i].view.on) continue;              /* reached by scrolling its container */
        if (bot > h) h = bot;
        const rc_box *bx = &L->boxes[i];                /* and where its transforms put it (CSS Overflow 3 2.2) */
        if (bx->w <= 0.0 || bx->h <= 0.0 || flow_matrix(w, L, bx->block_id, -1, 0.0, 0.0, &m) != FLOW_MOVED) continue;
        bot = moved_bottom(&m, bx->x, bx->top, bx->w, bx->h);
        if (bot > h && !cut_or_moving(w->doc, bx->block_id)) h = bot;
    }
    for (size_t i = 0; i < L->npositioned; ++i) {
        const bt_positioned *p = &L->positioned[i];
        const pv_box_def *d = rd_box_at(w->doc, (size_t)p->box_index);
        double bot = p->y + p->h;
        if (d != NULL && box_is_transformed(d) && (d->mo == NULL || !(d->mo->mask & CMO_G_TRANSFORM)) &&
            box_transform_matrix(d, p->x, p->y, p->w, p->h, &m)) bot = moved_bottom(&m, p->x, p->y, p->w, p->h);
        if (bot > h) h = bot;
    }
    L->total_h = h;
}

/* The lines an inline positioned box shares with text that is painted at another time. */
static void collect_mixed_rows(rc_layout *L) {
    free(L->mixed);
    L->mixed = NULL;
    L->nmixed = 0;
    size_t cap = 0;
    for (size_t i = 0; L->ndefer > 0 && i < L->nrow; ++i) {
        const rc_row *r = &L->rows[i];
        if (r->kind != RC_TEXT) continue;
        int own = defer_root_of(L, row_owner_block_id(L, r)), mixed = 0;
        for (size_t k = r->first; k < r->first + r->count && k < L->nfrag && !mixed; ++k)
            mixed = defer_root_of(L, L->frags[k].block_id) != own;
        if (!mixed) continue;
        if (L->nmixed == cap) {
            size_t nc = cap != 0 ? cap * 2 : 16;
            size_t *g = (size_t *)realloc(L->mixed, nc * sizeof *g);   /* nc <= 2 * nrow */
            if (g == NULL) return;
            L->mixed = g;
            cap = nc;
        }
        L->mixed[L->nmixed++] = i;
    }
}

void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                         double vp_h, rc_layout *L) {
    position_boxes(cr, w, content_w, vp_h, L);
    (void)iscroll_apply(w, L, 1);
    extend_total_to_overflow(w, L);
    (void)sticky_apply(w, L, w->scroll - page_gutter(w), vp_h);
}

/* The containing block of the out-of-flow box bid was cut off with the rest of what a clipping
 * ancestor does not show (CSS Overflow 3 section 3). */
static int hidden_with_cb(const rd_doc *doc, const rc_layout *L, const char *in_flow, size_t bid) {
    size_t nbox = rd_box_count(doc);
    int p = (bid < nbox) ? doc->boxes[bid].parent_id : -1;
    for (size_t guard = 0; p >= 0 && (size_t)p < nbox && guard < nbox; ++guard, p = doc->boxes[p].parent_id)
        if (doc->boxes[p].position > CSS_POS_STATIC) return L->cut_off[p] && !in_flow[p];
    return 0;
}

static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,
                           double vp_h, rc_layout *L) {
    const rd_doc *doc = w->doc;
    size_t nbox = rd_box_count(doc);
    if (nbox == 0) { L->npositioned = 0; return; }
    if (nbox > BT_MAX_POSITIONED) {
        /* Fail closed: a hostile page with too many boxes skips the positioning
         * pass for this frame rather than overflowing. */
        L->npositioned = 0;
        return;
    }

    /* Build the geometry arrays indexed by block_id (= pv_box_def index). */
    double gx[BT_MAX_POSITIONED] = {0};
    double gy[BT_MAX_POSITIONED] = {0};
    double gw[BT_MAX_POSITIONED] = {0};
    double gh[BT_MAX_POSITIONED] = {0};
    char   in_flow[BT_MAX_POSITIONED] = {0};

    /* In-flow boxes: their rc_box rect is the layout-space border-box. */
    for (size_t i = 0; i < L->nbox; ++i) {
        int bid = L->boxes[i].block_id;
        if (bid < 0 || (size_t)bid >= nbox) continue;
        /* A box can be emitted in several fragments (one per float column or band it spans):
         * the containing block for its absolute descendants is the WIDEST fragment, not
         * the last. A 1px column that merely re-opened a header's chain used to win and
         * every absolute child (Slashdot's byline) was shrink-wrapped to 1px. */
        if (in_flow[bid] && L->boxes[i].w < gw[bid]) continue;
        gx[bid] = L->boxes[i].x;
        gy[bid] = L->boxes[i].top;
        gw[bid] = L->boxes[i].w;
        gh[bid] = L->boxes[i].h;
        in_flow[bid] = 1;
    }

    /* Out-of-flow blocks: measure content so the solver has a final w/h. The
     * box-def's own box_w (an author width cap) is the first preference; the
     * content width is the fallback. Height is the measured text height for
     * text blocks, the image-display size for image blocks, the input height
     * for inputs, and a reasonable default otherwise. */
    const ui_theme *th = &w->theme;
    content_font(cr, th->body_font, 0, 0, CSS_FF_UNSET, 0);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    double default_h = fe.height;
    for (size_t i = 0; i < rd_count(doc); ++i) {
        const rd_block *b = rd_at(doc, i);
        if (b->block_id < 0) continue;
        /* Stage 2d: content belongs to its NEAREST absolute/fixed ancestor box
         * (or its own box when that box is itself out of flow) -- the whole
         * subtree left the flow, so the whole subtree sizes the box. */
        int anchor = bt_oof_anchor(doc->boxes, nbox, b->block_id);
        if (anchor < 0) continue;  /* in-flow content: rc_box already sized it */
        size_t bid = (size_t)anchor;
        if (in_flow[bid]) continue;  /* already set from rc_box */

        if (gw[bid] > 0.0) continue;  /* already sized from an earlier block of this box */

        const pv_box_def *bd = rd_box_at(doc, bid);
        if (bd == NULL) continue;

        /* The maximal run of blocks belonging to this box's subtree (they are
         * consecutive in document order), so a multi-fragment or multi-child
         * positioned element measures all of its content. A nested absolute box
         * ends the run (its content sizes that box, not this one). */
        size_t bend = i + 1;
        while (bend < rd_count(doc)) {
            const rd_block *bn = rd_at(doc, bend);
            if (bn->block_id < 0) break;
            if (bt_oof_anchor(doc->boxes, nbox, bn->block_id) != anchor) break;
            ++bend;
        }

        /* Width: an author width cap (px or %) wins. Otherwise `width: auto` on an
         * out-of-flow box SHRINK-WRAPS to its content (CSS 2.2 §10.3.7) -- it does
         * not fill its containing block. It used to fall back to the full content
         * width, which made every absolutely positioned badge/label/overlay a
         * full-width bar and sent `right`-anchored boxes far off-screen (their x is
         * cb_right - width). The both-left-and-right case is stretched by the solver,
         * which is the only place that knows the containing block. */
        double bw = def_declared_width(bd, content_w);
        if (bw <= 0.0) {
            double pl = box_pad_px(bd->pad_l, bd->pad_l_pct, content_w);
            double pr = box_pad_px(bd->pad_r, bd->pad_r_pct, content_w);
            double edges = pl + pr + box_edge_px(bd->bord_lw) + box_edge_px(bd->bord_rw);
            if (b->kind == RD_IMAGE) {
                double dw, dh;
                bw = image_display_size(w, b, content_w, &dw, &dh) ? dw : content_w;
            } else if (b->kind == RD_VIDEO) {
                double dh;
                video_display_size(w, b, content_w, &bw, &dh);
            } else if (b->kind == RD_INPUT) {
                bw = control_content_width(cr, w, b, content_w) + edges;
            } else {
                /* The same max-content measure as any shrink-to-fit box: it also counts
                 * the padding of the boxes between the text and this one (a padded
                 * `<a display:flex>` entry is as wide as its label PLUS its padding). */
                double sw = box_shrink_width(cr, w, th, doc, i, anchor);
                bw = ((sw > 0.0) ? sw : measure_inner_w(cr, w, th, doc, i, bend, FLEX_MEASURE_W, anchor)) + edges;
            }
            if (bw > content_w) bw = content_w;
            /* max-width still bounds a shrink-to-fit box (CSS 2.1 10.4). */
            double mwc = bx_width_cap(bd->box_mw, bd->box_mw_pct, content_w);
            if (mwc > 0.0 && bw > mwc) bw = mwc;
        }
        if (bw < 1.0) bw = 1.0;
        gw[bid] = bw;

        /* Height: one stacked line per block of the subtree run (the same
         * approximation the positioned painter uses), image/input rows at their
         * own heights. Runs that continue the previous line (no block_break)
         * don't add a line, so inline fragments don't inflate the box. */
        if (b->kind == RD_IMAGE) {
            double dw, dh;
            if (image_display_size(w, b, content_w, &dw, &dh) ||
                placeholder_display_size(doc, b, content_w, &dw, &dh)) {
                gh[bid] = dh;
            } else {
                gh[bid] = default_h;
            }
        } else if (b->kind == RD_VIDEO) {
            double dw;
            video_display_size(w, b, content_w, &dw, &gh[bid]);
        } else if (b->kind == RD_INPUT) {
            gh[bid] = default_h + 2.0 * UI_INPUT_PAD;
        } else {
            double sub_h = default_h;
            for (size_t k = i + 1; k < bend; ++k) {
                const rd_block *bk = rd_at(doc, k);
                if (bk->kind == RD_INPUT && rd_input_invisible(bk->input_type))
                    continue;
                if (bk->kind == RD_IMAGE || bk->kind == RD_INPUT || bk->block_break)
                    sub_h += default_h;
            }
            double pt = box_pad_px(bd->pad_t, bd->pad_t_pct, content_w);
            double pb = box_pad_px(bd->pad_b, bd->pad_b_pct, content_w);
            gh[bid] = sub_h + pt + pb
                    + box_edge_px(bd->bord_tw) + box_edge_px(bd->bord_bw);
        }
        /* Author height wins over the measured fallback (2026-07-19): a
         * positioned panel with height:160px must not collapse to one text
         * line. min-height raises the floor. */
        if (bd->box_h != PV_LEN_UNSET && bd->box_h > 0)
            gh[bid] = (double)bd->box_h;
        else if (bd->box_min_h != PV_LEN_UNSET && bd->box_min_h > 0 &&
                 gh[bid] < (double)bd->box_min_h)
            gh[bid] = (double)bd->box_min_h;
    }

    /* Stage 2f: the subtrees laid out by the real engine (outermost first). */
    char placed[BT_MAX_POSITIONED];
    memcpy(placed, in_flow, sizeof placed);
    oof_sublayouts(cr, w, content_w, vp_h, L, gx, gy, gw, gh, in_flow, placed);

    /* Stage 2b: pass the recorded static positions so auto-inset boxes land at
     * their hypothetical in-flow spot. Boxes never visited by layout_doc keep a
     * zero static position, but they also keep zero geometry (gw/gh == 0), so
     * the painter skips them regardless — the zero never reaches the screen. */
    bt_status st = bt_resolve_positioning_ex(
        doc->boxes, nbox, gx, gy, gw, gh, L->oof_sx, L->oof_sy, placed,
        content_w, vp_h,
        L->positioned, BT_MAX_POSITIONED, &L->npositioned);
    (void)st;  /* BT_OK / BT_ERR_NULL_ARG / BT_ERR_RANGE all logged via dom_debug */

    /* A position:relative box is already painted IN FLOW (open_box applied its inset
     * offset and its rc_box paints its decoration behind its rows). bt_resolve_
     * positioning also emits it (relative keeps in-flow geometry + inset), which would
     * make the painter repaint the box on TOP of its rows — covering everything past
     * the first block with the box background. So drop the in-flow (relative) boxes
     * here; the positioned repaint pass is left with only the true out-of-flow boxes
     * (absolute/fixed, which layout_doc skipped so they have no rc_box). */
    size_t keep = 0;
    for (size_t i = 0; i < L->npositioned; ++i) {
        size_t bid = L->positioned[i].box_index;
        if (bid < BT_MAX_POSITIONED && in_flow[bid]) continue;
        if (hidden_with_cb(doc, L, in_flow, bid)) continue;
        L->positioned[keep] = L->positioned[i];
        /* The solver puts the MARGIN box at the insets. With its subtree laid out the border box is
         * known: clips, the transform's pivot, clicks and script geometry all read this rect. */
        if (L->oof_sub != NULL && bid < L->noof_sub && L->oof_sub[bid].L != NULL) {
            L->positioned[keep].x = gx[bid];
            L->positioned[keep].y = gy[bid];
        }
        ++keep;
    }
    L->npositioned = keep;

    /* An in-flow positioned subtree that follows an out-of-flow box in the tree paints
     * above it (CSS 2.1 App E step 8), not below as "all flow first" would draw it. */
    L->ndefer = nbox;
    if (bt_defer_roots(doc->boxes, nbox, L->positioned, L->npositioned, in_flow,
                       L->defer_root, L->defer_order) == 0)
        L->ndefer = 0;
    collect_mixed_rows(L);
}

/* The deferred root (see rc_layout.defer_root) of box `bid`, or -1. */
int defer_root_of(const rc_layout *L, int bid) {
    if (bid < 0 || (size_t)bid >= L->ndefer) return -1;
    return L->defer_root[bid];
}

/* Whether an in-flow item owned by box `bid` is painted in the pass that serves
 * `only_root`: -1 is the normal in-flow pass (everything not deferred), a root
 * is the deferred pass for exactly that subtree. */
int defer_wants(const rc_layout *L, int bid, int only_root) {
    int r = defer_root_of(L, bid);
    return (only_root < 0) ? (r < 0) : (r == only_root);
}

/* Maps a replaced element's natural picture (nw x nh) into its box at the origin: object-fit and
 * object-position (CSS Images 3 5.4-5.5). `unset` is what the element's UA rule says: fill for an
 * image, contain for a video (HTML 15.4.1). The caller has clipped to the box. */
void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, double dh) {
    int of = blk->object_fit;
    if (of == 0) of = unset;
    /* object-position: the share of the free space before the image (0.5 =
     * centred, the initial value; CSS Images 3 5.4). */
    double opx = 0.5, opy = 0.5;
    if (blk->object_pos != 0) {
        opx = (double)CSS_OBJPOS_X(blk->object_pos) / 1000.0;
        opy = (double)CSS_OBJPOS_Y(blk->object_pos) / 1000.0;
    }
    switch (of) {
        case CSS_OFI_FILL:
            /* Stretch to fill box, ignoring aspect ratio. */
            cairo_scale(cr, dw / nw, dh / nh);
            break;
        case CSS_OFI_CONTAIN:
            /* Fit within box, aspect preserved, centred. */
            { double sx = dw / nw, sy = dh / nh;
              double s = (sx < sy) ? sx : sy;
              cairo_translate(cr, (dw - nw * s) * opx, (dh - nh * s) * opy);
              cairo_scale(cr, s, s); }
            break;
        case CSS_OFI_COVER:
            /* Fill box, aspect preserved, cropped. */
            { double sx = dw / nw, sy = dh / nh;
              double s = (sx > sy) ? sx : sy;
              cairo_translate(cr, (dw - nw * s) * opx, (dh - nh * s) * opy);
              cairo_scale(cr, s, s); }
            break;
        case CSS_OFI_NONE:
            /* No scaling, centred in box. */
            cairo_translate(cr, (dw - nw) * opx,
                            (dh - nh) * opy);
            break;
        case CSS_OFI_SCALE_DOWN:
            /* Like none or contain, whichever gives a SMALLER image. */
            { double sx = dw / nw, sy = dh / nh;
              double s = (sx < sy) ? sx : sy;
              if (s > 1.0) { s = 1.0;
                  cairo_translate(cr, (dw - nw) * opx,
                                  (dh - nh) * opy);
              } else {
                  cairo_translate(cr, (dw - nw * s) * opx,
                                  (dh - nh * s) * opy);
              }
              cairo_scale(cr, s, s); }
            break;
    }
}

/* Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit,
 * scaling filter and clipping. The size is the CALLER's (layout-resolved for rows,
 * frag-recorded for atomic inlines): this function never re-resolves a % width,
 * which would compound it against an already-resolved basis (tanda 42). */
void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                           double x, double y, double dw, double dh) {
    const ui_image *im = find_image(w, blk->href);
    if (im == NULL || im->surface == NULL) return;
    {
        cairo_save(cr);
        cairo_translate(cr, x, y);
        cairo_rectangle(cr, 0.0, 0.0, dw, dh);
        cairo_clip(cr);
        if (is_frame_href(blk->href)) {
            blit_frame_box(cr, w, blk, im, dw, dh);
            cairo_restore(cr);
            return;
        }
        cairo_matrix_t box;
        cairo_get_matrix(cr, &box);
        place_object(cr, blk, CSS_OFI_FILL, (double)im->nat_w, (double)im->nat_h, dw, dh);
        bui_draw_picture(cr, im->surface, (double)im->nat_w, (double)im->nat_h, &box, dw, dh,
                         blk->image_rendering == CSS_IR_PIXELATED || blk->image_rendering == CSS_IR_CRISP_EDGES);
        cairo_restore(cr);
        return;
    }
}

/* Paints one RD_IMAGE row inside the content rectangle: the decoded image blitted
 * and scaled to fit the content width (the bytes were fetched and decoded in the
 * confined worker), or, when no image is available (blocked / policy-rejected /
 * decode failed), a bordered placeholder box labelled with the render_policy
 * decision plus the alt text. The on-screen size comes from image_display_size, the
 * same source of truth the layout used to size this row, so paint and layout agree. */
/* Where an image row's picture lands (content box): the element's own margin, border and
 * padding frame it (the edges emit_replaced_row reserved for the row) and the parent's
 * text-align places it like a line of text. An image still without pixels answers with the
 * box its author declared (`*pending` = 1), 0 when it has none. ONE answer for the painter
 * and for page JS geometry: a lazy loader observes the box before it asks for the file. */
int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
                   double content_w, int flexed, double *x, double *y, double *dw, double *dh, int *pending) {
    repl_edges ed = replaced_edges(w->doc, blk, content_w);
    double box_w = repl_avail(w->doc, blk, &ed, content_w, flexed);
    *pending = !image_display_size(w, blk, box_w, dw, dh);
    if (*pending && !placeholder_display_size(w->doc, blk, box_w, dw, dh)) return 0;
    double ax = repl_row_shift(w->doc, blk, content_w - repl_edges_x(&ed) - *dw);
    *x = left + ed.ml + ed.bl + ed.pl + ax;
    *y = ry + ed.mt + ed.bt + ed.pt;
    return 1;
}

void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                            double left, double ry, double content_w, double row_h, int flexed) {
    const ui_theme *th = &w->theme;
    repl_edges ed = replaced_edges(w->doc, blk, content_w);
    double box_w = repl_avail(w->doc, blk, &ed, content_w, flexed);
    double ox = ed.ml + ed.bl + ed.pl, oy = ed.mt + ed.bt + ed.pt;

    double dw, dh, ix, iy;
    int pending = 0;
    if (image_row_rect(w, blk, left, ry, content_w, flexed, &ix, &iy, &dw, &dh, &pending) && !pending) {
        repl_fx fx;
        if (!repl_fx_begin(cr, w, blk, &ed, ix, iy, dw, dh, &fx)) return;
        paint_replaced_frame(cr, w, blk, &ed, ix, iy, dw, dh);
        repl_picture_clip(cr, w->doc, blk, &ed, ix, iy, dw, dh);
        if (w->video_host_href == NULL || blk->href == NULL
            || strcmp(blk->href, w->video_host_href) != 0
            || !blit_video_frame(cr, w, ix, iy, dw, dh))
            blit_image_box(cr, w, blk, ix, iy, dw, dh);
        cairo_restore(cr);
        repl_fx_end(cr, w, &fx);
        return;
    }

    /* When an ALLOWed image failed post-decision, show the diagnostic label
     * (e.g. "image (TLS/network error)"); otherwise show the policy label
     * ("image (allowed)", "image blocked: ..."). */
    int blocked = (blk->img_decision != RDP_IMG_ALLOW);
    const char *fail = (!blocked && blk->img_fail != IMG_FAIL_OK)
                     ? rd_image_fail_label(blk->img_fail) : NULL;
    set_rgb(cr, blocked ? th->image_blocked : th->image_box);
    cairo_set_line_width(cr, 1.0);

    /* A markup-sized image reserves its own box even when unavailable: draw a compact
     * bordered placeholder at the declared size, aligned by the parent's text-align
     * exactly like a real image, instead of a full-width bar that would spread a 64px
     * icon across the page (slashdot topic icons; any images-off page). The border
     * colour already flags "blocked"; the verbose label would not fit, so the alt text
     * is shown only when it fits inside the reserved box. */
    double pdw, pdh;
    if (placeholder_display_size(w->doc, blk, box_w, &pdw, &pdh)) {
        double ax = repl_row_shift(w->doc, blk, content_w - repl_edges_x(&ed) - pdw);
        double bx = left + ox + ax, by = ry + oy;
        paint_replaced_frame(cr, w, blk, &ed, bx, by, pdw, pdh);
        /* HTML 4.8.4.4: an unavailable image is its reserved box with its `alt`
         * text in it, in the element's colour, clipped to the box -- and nothing
         * else. The frame this used to stroke (red when blocked) was a diagnostic
         * drawn into the page; the reason lives in devtools (--dump-dom). */
        const char *alt = (blk->text != NULL) ? blk->text : "";
        if (alt[0] != '\0') {
            /* The alt is text of the element: its font, size and colour, shaped
             * like every other run (the toy API picked another face). */
            double asz; int ab, ai, au; ui_rgb ac;
            block_text_style(w, th, blk, &asz, &ab, &ai, &au, &ac);
            set_rgb(cr, ac);
            content_font(cr, asz, ab, ai, blk->font_family, 0);
            cairo_font_extents_t fe2;
            cairo_font_extents(cr, &fe2);
            cairo_save(cr);
            cairo_rectangle(cr, bx, by, pdw, pdh);
            cairo_clip(cr);
            draw_slice(cr, bx, by + fe2.ascent, alt, strlen(alt));
            cairo_restore(cr);
        }
        return;
    }

    /*
     * Unknown size. HTML 4.8.4.4: an image that is not available renders its
     * `alt` text in its place -- and nothing else. An `alt=""` is the author
     * declaring the image decorative, so it renders as nothing at all.
     *
     * What must NOT appear here is a diagnostic. Until 2026-08-11 this drew a
     * full-width bordered bar reading "image blocked: non-https : <alt>",
     * i.e. a string that exists in no stylesheet, no markup and no script,
     * injected into the page as if it were content. It also spread a missing
     * icon across the entire column. The reason an image was withheld is real
     * information, but it belongs to the reader in devtools -- rd_image_label
     * still serves --dump-dom -- not to the layout. (void)fail keeps that
     * distinction explicit rather than silently dropping the value.
     */
    (void)fail;
    const char *alt = (blk->text != NULL) ? blk->text : "";
    if (alt[0] == '\0') return;

    /* Alt text IS the element's content, so it takes the element's own colour
     * (author colour when caps.css allowed one, otherwise the theme's text
     * colour) -- not the "blocked" accent the border above uses. */
    set_rgb(cr, blk->fg_rgb >= 0 ? rgb_from_packed(blk->fg_rgb) : th->text);
    content_font(cr, th->body_font, 0, 0, CSS_FF_UNSET, 0);
    cairo_save(cr);
    cairo_rectangle(cr, left + ox, ry, box_w, row_h);
    cairo_clip(cr);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    cairo_move_to(cr, left + ox, ry + oy + fe.ascent);
    cairo_show_text(cr, alt);
    cairo_restore(cr);
}
