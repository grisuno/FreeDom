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
            double W = avail_w;
            if (declared_w) {
                /* A declared width wins over the room left by the insets
                 * (CSS 2.1 10.3.7): `left:50%; width:100%` is as wide as the
                 * containing block, not as wide as what remains of it. */
                double dw = (bd->box_w > 0) ? (double)bd->box_w
                                            : cbw * (double)bd->box_w_pct / 1000.0;
                if (bd->box_sizing != CSS_BOXS_BORDER)
                    dw += box_pad_px(bd->pad_l, bd->pad_l_pct, cbw)
                        + box_pad_px(bd->pad_r, bd->pad_r_pct, cbw)
                        + box_edge_px(bd->bord_lw) + box_edge_px(bd->bord_rw);
                if (dw > 0.0) W = dw;
            }
            if (!declared_w && !both_w) {
                double pl = box_pad_px(bd->pad_l, bd->pad_l_pct, cbw);
                double pr = box_pad_px(bd->pad_r, bd->pad_r_pct, cbw);
                double ml = bx_lp_px(bd->box_l, bd->box_l_pct, cbw) - pl;
                double mr = bx_lp_px(bd->box_r, bd->box_r_pct, cbw) - pr;
                double shrink = gw[a] + (ml > 0.0 ? ml : 0.0) + (mr > 0.0 ? mr : 0.0);
                if (shrink < W) W = shrink;
            }
            if (W < 1.0) W = 1.0;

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
            if ((both_h || pct_h) && bd->box_h == 0 && !bd->box_h_set) {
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
            double dx = right_anchored ? px - bx0 : px;
            double dy = bottom_anchored ? py - by0 : py;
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
                if (!Ls->oof_static_set[k] || L->oof_static_set[k]) continue;
                L->oof_sx[k] = Ls->oof_sx[k] + dx;
                L->oof_sy[k] = Ls->oof_sy[k] + dy;
                L->oof_static_set[k] = 1;
            }
        }
    }

    L->oof_sub = subs;
    L->noof_sub = nbox;
    free(first); free(endb); free(vboxes); free(vw);
}

/* The document is as tall as its tallest THING, not as its root box: the scrollable
 * overflow of the page covers every box and positioned box (CSS Overflow 3 section 2.2).
 * `html, body { height: 100% }` ends the body box at the viewport height while its
 * content overflows it visibly; sizing the scrollbar from the flow height alone stopped
 * such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no
 * in-flow rows at all. Folded into total_h so the window, the PNG export, --dump-layout
 * and the geometry published to scripts all read ONE extent. */
static void extend_total_to_overflow(rc_layout *L) {
    double h = L->total_h;
    for (size_t i = 0; i < L->nbox; ++i) {
        double bot = L->boxes[i].top + L->boxes[i].h;
        if (bot > h) h = bot;
    }
    for (size_t i = 0; i < L->npositioned; ++i) {
        double bot = L->positioned[i].y + L->positioned[i].h;
        if (bot > h) h = bot;
    }
    L->total_h = h;
}

void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                         double vp_h, rc_layout *L) {
    position_boxes(cr, w, content_w, vp_h, L);
    extend_total_to_overflow(L);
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
            } else if (b->kind == RD_INPUT) {
                bw = input_box_width(content_w);
            } else {
                /* The same max-content measure as any shrink-to-fit box: it also counts
                 * the padding of the boxes between the text and this one (a padded
                 * `<a display:flex>` entry is as wide as its label PLUS its padding). */
                double sw = box_shrink_width(cr, w, th, doc, i, anchor);
                bw = ((sw > 0.0) ? sw : measure_item_content_w(cr, w, th, doc, i, bend)) + edges;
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
                placeholder_display_size(b, content_w, &dw, &dh)) {
                gh[bid] = dh;
            } else {
                gh[bid] = default_h;
            }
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
        L->positioned[keep++] = L->positioned[i];
    }
    L->npositioned = keep;

    /* An in-flow positioned subtree that follows an out-of-flow box in the tree paints
     * above it (CSS 2.1 App E step 8), not below as "all flow first" would draw it. */
    L->ndefer = nbox;
    if (bt_defer_roots(doc->boxes, nbox, L->positioned, L->npositioned, in_flow,
                       L->defer_root, L->defer_order) == 0)
        L->ndefer = 0;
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

/* Width of a painted text-input box: the preferred width clamped to the content. */
double input_box_width(double content_w) {
    return (content_w < UI_INPUT_WIDTH) ? content_w : UI_INPUT_WIDTH;
}

/* An author background or border on the control's OWN box replaces the native
 * chrome (what Firefox does for a styled text field): the box engine already
 * painted that decoration around the row, so the field spans the row's content
 * width. Otherwise the theme's field. */
static int input_author_face(const browser_window *w, const rd_block *b) {
    const pv_box_def *own = (b->own_box_id >= 0)
                          ? rd_box_at(w->doc, (size_t)b->own_box_id) : NULL;
    return !w->force_theme &&
           (b->ctl_bare ||
            (own != NULL &&
             (own->bg_rgb >= 0 || own->grad_n > 0 || own->bord_tw > 0 ||
              own->bord_rw > 0 || own->bord_bw > 0 || own->bord_lw > 0 ||
              own->border_radius > 0)));
}

/* The painted width of a text-like control row (draw_input_row): the hit-test reads
 * the same number, or a styled field only takes clicks on its first 180 px. */
double input_field_width(const browser_window *w, const rd_block *b, double content_w) {
    return input_author_face(w, b) ? content_w : input_box_width(content_w);
}

double select_box_width(double content_w) {
    return input_box_width(content_w);
}

/* Width of a painted button: its label plus horizontal padding, clamped. */
double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                               double content_w) {
    (void)th;   /* the control font is fixed (UI_CONTROL_FONT), not the theme body size */
    content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
    const char *label = (b->text != NULL && b->text[0] != '\0') ? b->text
                        : rd_input_label(b->input_type);
    double bw = measure_slice(cr, label, strlen(label)) + 2.0 * UI_BUTTON_HPAD;
    return (bw > content_w) ? content_w : bw;
}

/* Paints one form control row: a filled button, or a bordered editable text box
 * with its value (masked for passwords), placeholder, and caret when focused. */
void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b,
                           double left, double content_w, double ry,
                           double ascent, double height) {
    const ui_theme *th = &w->theme;
    int focused = (w->focused_input >= 0 && (size_t)w->focused_input < w->input_count
                   && w->inputs[w->focused_input].blk == b);
    /* Author opacity on the box that wraps this input: 0 = hidden. */
    if (b->block_id >= 0) {
        const pv_box_def *def = rd_box_at(w->doc, (size_t)b->block_id);
        if (def != NULL && def->opacity == 0) return;
    }

    if (b->input_type == PV_IN_SUBMIT || b->input_type == PV_IN_BUTTON) {
        const char *label = (b->text != NULL && b->text[0] != '\0') ? b->text
                            : rd_input_label(b->input_type);
        double bw = button_box_width(cr, th, b, content_w);
        /* Firefox's UA face for a non-native button -- the same values PV_UA_CSS
         * gives <button> -- unless the user forced the theme. */
        if (!w->force_theme) {
            ui_rgb face = { 0xe9 / 255.0, 0xe9 / 255.0, 0xed / 255.0 };
            ui_rgb edge = { 0x8f / 255.0, 0x8f / 255.0, 0x9d / 255.0 };
            const double rc4[4] = { 4.0, 4.0, 4.0, 4.0 };
            box_path4(cr, left + 0.5, ry + 0.5, bw - 1.0, height - 1.0, rc4);
            set_rgb(cr, face);
            cairo_fill_preserve(cr);
            set_rgb(cr, edge);
            cairo_set_line_width(cr, 1.0);
            cairo_stroke(cr);
        } else {
            set_rgb(cr, th->button_bg);
            cairo_rectangle(cr, left, ry, bw, height);
            cairo_fill(cr);
        }
        cairo_save(cr);
        cairo_rectangle(cr, left, ry, bw, height);
        cairo_clip(cr);
        if (!w->force_theme) cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);
        else set_rgb(cr, th->button_text);
        content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
        draw_slice(cr, left + UI_BUTTON_HPAD, ry + ascent + UI_INPUT_PAD, label, strlen(label));
        cairo_restore(cr);
        return;
    }

    if (b->input_type == PV_IN_CHECKBOX || b->input_type == PV_IN_RADIO) {
        /* Checkbox: square box; Radio: circle. Both 14×14 px, UX clickable. */
        double bx = left, by = ry + (height - 14.0) * 0.5;
        int is_checked = (b->checked >= 1) ? 1 : 0;
        for (size_t ci = 0; ci < w->input_count; ++ci)       /* the live state wins over the markup */
            if (w->inputs[ci].blk == b) { is_checked = w->inputs[ci].checked; break; }
        double lw = 1.5;
        set_rgb(cr, focused ? th->link : th->input_border);
        cairo_set_line_width(cr, lw);
        if (b->input_type == PV_IN_RADIO) {
            double r = 6.5;
            cairo_arc(cr, bx + 7.0, by + 7.0, r, 0, 2 * M_PI);
            cairo_stroke(cr);
            if (is_checked) {
                set_rgb(cr, focused ? th->link : th->button_bg);
                cairo_arc(cr, bx + 7.0, by + 7.0, 4.0, 0, 2 * M_PI);
                cairo_fill(cr);
            }
        } else {
            cairo_rectangle(cr, bx + 1.0, by + 1.0, 12.0, 12.0);
            cairo_stroke(cr);
            if (is_checked) {
                set_rgb(cr, th->link);
                cairo_move_to(cr, bx + 3.0, by + 7.0);
                cairo_line_to(cr, bx + 6.5, by + 10.5);
                cairo_line_to(cr, bx + 11.0, by + 3.0);
                cairo_set_line_width(cr, 2.0);
                cairo_stroke(cr);
            }
        }
        /* Label after the widget */
        if (b->text != NULL && b->text[0] != '\0') {
            set_rgb(cr, th->input_text);
            content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
            draw_slice(cr, bx + 18.0, ry + ascent + UI_INPUT_PAD, b->text, strlen(b->text));
        }
        return;
    }

    if (b->input_type == PV_IN_SELECT) {
        double bw = select_box_width(content_w);
        set_rgb(cr, focused ? th->input_bg_focused : th->input_bg);
        cairo_rectangle(cr, left, ry, bw, height);
        cairo_fill(cr);
        set_rgb(cr, focused ? th->link : th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_rectangle(cr, left, ry, bw, height);
        cairo_stroke(cr);
        /* Look up the display label for the current value from options. */
        char selbuf[128];
        const char *shown = selbuf;
        selbuf[0] = '\0';
        if (b->select_opts != NULL) {
            const char *opts = b->select_opts;
            const char *needle = (b->value != NULL) ? b->value : "";
            while (*opts) {
                const char *sep = strstr(opts, "||");
                if (sep == NULL) break;
                size_t vlen = (size_t)(sep - opts);
                const char *lbl_start = sep + 2;
                size_t ll = strcspn(lbl_start, "|");
                if (vlen == strlen(needle) && memcmp(opts, needle, vlen) == 0) {
                    size_t cp = (ll < sizeof selbuf - 1) ? ll : sizeof selbuf - 1;
                    memcpy(selbuf, lbl_start, cp);
                    selbuf[cp] = '\0';
                    break;
                }
                opts = lbl_start + ll;
                if (*opts == '|') opts++; /* skip second | */
                if (*opts == '|') opts++;
                if (*opts == '\0') break;
            }
        }
        if (selbuf[0] == '\0' && b->value != NULL && b->value[0] != '\0')
            shown = b->value;
        if (shown[0] == '\0' && b->text != NULL && b->text[0] != '\0') {
            set_rgb(cr, th->input_placeholder);
            shown = b->text;
        } else {
            set_rgb(cr, th->input_text);
        }
        content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
        cairo_save(cr);
        cairo_rectangle(cr, left + 2.0, ry + 1.0, bw - 24.0, height - 2.0);
        cairo_clip(cr);
        draw_slice(cr, left + UI_INPUT_PAD, ry + ascent + UI_INPUT_PAD, shown, strlen(shown));
        cairo_restore(cr);
        /* Downward triangle */
        set_rgb(cr, th->input_border);
        double ax = left + bw - 16.0;
        double ay = ry + height * 0.5;
        cairo_move_to(cr, ax, ay - 3.0);
        cairo_line_to(cr, ax + 8.0, ay - 3.0);
        cairo_line_to(cr, ax + 4.0, ay + 4.0);
        cairo_close_path(cr);
        cairo_fill(cr);
        return;
    }

    if (b->input_type == PV_IN_PROGRESS || b->input_type == PV_IN_METER) {
        double bar_w = input_box_width(content_w);
        if (bar_w < 20.0) bar_w = 20.0;
        double bar_h = height - 4.0;
        if (bar_h < 4.0) bar_h = 4.0;
        double bar_x = left;
        double bar_y = ry + (height - bar_h) * 0.5;

        /* Parse value and max (the same fields used by the text-input fallthrough) */
        double val_d = 0.0, max_d = 1.0;
        if (b->value != NULL) val_d = atof(b->value);
        if (b->input_type == PV_IN_PROGRESS) {
            if (b->text != NULL && b->text[0] != '\0') max_d = atof(b->text);
        } else {
            /* meter: text holds "min,max,low,high,optimum" */
            double min_d = 0.0, low_d = 0.0, high_d = 0.0, opt_d = 0.0;
            if (b->text != NULL && b->text[0] != '\0') {
                int nf = sscanf(b->text, "%lf,%lf,%lf,%lf,%lf",
                                &min_d, &max_d, &low_d, &high_d, &opt_d);
                (void)nf;
            }
            if (max_d <= min_d) max_d = min_d + 1.0;
            if (val_d < min_d) val_d = min_d;
            if (val_d > max_d) val_d = max_d;
            double span = max_d - min_d;
            double ratio = (span > 0.0) ? (val_d - min_d) / span : 0.0;

            /* Background track */
            set_rgb(cr, th->input_bg);
            cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
            cairo_fill(cr);

            /* Determine color band: green (good), yellow (warn), red (danger)
             * using low/high as the "good" range and optimum for coloring. */
            ui_rgb fill_col = { 0.4, 0.8, 0.3 }; /* green default */
            int has_low = (low_d > min_d && low_d <= max_d);
            int has_high = (high_d >= min_d && high_d < max_d);
            double good_low = has_low ? low_d : min_d;
            double good_high = has_high ? high_d : max_d;

            if (val_d < good_low) {
                /* Below the low threshold: yellow if optimum is high, red otherwise */
                fill_col = (opt_d >= good_high) ? (ui_rgb){0.9, 0.7, 0.1} : (ui_rgb){0.9, 0.3, 0.2};
            } else if (val_d > good_high) {
                /* Above the high threshold: yellow if optimum is low, red otherwise */
                fill_col = (opt_d <= good_low) ? (ui_rgb){0.9, 0.7, 0.1} : (ui_rgb){0.9, 0.3, 0.2};
            }

            double fill_w = ratio * bar_w;
            if (fill_w > 0.0) {
                cairo_set_source_rgb(cr, fill_col.r, fill_col.g, fill_col.b);
                cairo_rectangle(cr, bar_x, bar_y, fill_w, bar_h);
                cairo_fill(cr);
            }

            /* Thin border */
            set_rgb(cr, th->input_border);
            cairo_set_line_width(cr, 1.0);
            cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
            cairo_stroke(cr);

            /* Label: value/max */
            char label[64];
            cairo_save(cr);
            content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
            cairo_font_extents_t fe;
            cairo_font_extents(cr, &fe);
            int nw = snprintf(label, sizeof label, "%.*g/%.*g",
                              (val_d == (int)val_d) ? 0 : 2, val_d,
                              (max_d == (int)max_d) ? 0 : 2, max_d);
            (void)nw;
            set_rgb(cr, th->input_text);
            double lx = bar_x + 4.0;
            double ly = bar_y + (bar_h - fe.height) * 0.5 + fe.ascent;
            draw_slice(cr, lx, ly, label, strlen(label));
            cairo_restore(cr);
            return;
        }

        if (max_d <= 0.0) max_d = 1.0;
        if (val_d < 0.0) val_d = 0.0;
        if (val_d > max_d) val_d = max_d;
        double ratio = val_d / max_d;

        /* Background track (unfilled portion) */
        set_rgb(cr, th->input_bg);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_fill(cr);

        /* Filled portion */
        if (ratio > 0.0) {
            double fill_w = ratio * bar_w;
            if (fill_w < 1.0 && ratio > 0.0) fill_w = 1.0;
            set_rgb(cr, th->link);
            cairo_rectangle(cr, bar_x, bar_y, fill_w, bar_h);
            cairo_fill(cr);
        }

        /* Thin border */
        set_rgb(cr, th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_stroke(cr);

        /* Label: value / max */
        char label[64];
        cairo_save(cr);
        content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        int nw = snprintf(label, sizeof label, "%.*g / %.*g",
                          (val_d == (int)val_d) ? 0 : 2, val_d,
                          (max_d == (int)max_d) ? 0 : 2, max_d);
        (void)nw;
        set_rgb(cr, th->input_text);
        double lx = bar_x + 4.0;
        double ly = bar_y + (bar_h - fe.height) * 0.5 + fe.ascent;
        draw_slice(cr, lx, ly, label, strlen(label));
        cairo_restore(cr);
        return;
    }

    if (b->input_type == PV_IN_RANGE) {
        double bar_w = input_box_width(content_w);
        if (bar_w < 40.0) bar_w = 40.0;
        double bar_h = 6.0;
        double thumb_r = 8.0;
        double bar_x = left;
        double bar_y = ry + (height - bar_h) * 0.5;

        double val_d = 0.0, min_d = 0.0, max_d = 100.0;
        if (b->value != NULL) val_d = atof(b->value);
        if (b->text != NULL && b->text[0] != '\0') {
            double tmin = 0.0, tmax = 100.0;
            int nf = sscanf(b->text, "%lf,%lf", &tmin, &tmax);
            if (nf >= 1) min_d = tmin;
            if (nf >= 2) max_d = tmax;
        }
        if (max_d <= min_d) max_d = min_d + 1.0;
        if (val_d < min_d) val_d = min_d;
        if (val_d > max_d) val_d = max_d;
        double ratio = (max_d > min_d) ? (val_d - min_d) / (max_d - min_d) : 0.0;

        /* Track background */
        set_rgb(cr, th->input_bg);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_fill(cr);

        /* Track fill (highlighted portion up to value) */
        if (ratio > 0.0) {
            double fill_w = ratio * bar_w;
            if (fill_w < 1.0) fill_w = 1.0;
            set_rgb(cr, th->link);
            cairo_rectangle(cr, bar_x, bar_y, fill_w, bar_h);
            cairo_fill(cr);
        }

        /* Track border */
        set_rgb(cr, th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_stroke(cr);

        /* Thumb (circle) at the value position */
        double thumb_cx = bar_x + ratio * bar_w;
        double thumb_cy = bar_y + bar_h / 2.0;
        set_rgb(cr, th->button_bg);
        cairo_arc(cr, thumb_cx, thumb_cy, thumb_r, 0.0, 2.0 * M_PI);
        cairo_fill(cr);
        set_rgb(cr, th->text);
        cairo_set_line_width(cr, 1.5);
        cairo_arc(cr, thumb_cx, thumb_cy, thumb_r, 0.0, 2.0 * M_PI);
        cairo_stroke(cr);

        /* Value label */
        char label[32];
        cairo_save(cr);
        content_font(cr, UI_CONTROL_FONT - 2.0, 0, 0, CSS_FF_UNSET, 0);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        int nw = snprintf(label, sizeof label, "%.*g",
                          (val_d == (int)val_d) ? 0 : 2, val_d);
        (void)nw;
        set_rgb(cr, th->input_text);
        double lx = bar_x + bar_w + 8.0;
        double ly = ry + (height - fe.height) * 0.5 + fe.ascent;
        draw_slice(cr, lx, ly, label, strlen(label));
        cairo_restore(cr);
        return;
    }

    if (b->input_type == PV_IN_LEGEND) {
        const char *legend = (b->text != NULL && b->text[0] != '\0') ? b->text
                           : (b->value != NULL ? b->value : "");
        if (legend[0] == '\0') return;
        cairo_save(cr);
        content_font(cr, UI_CONTROL_FONT, 1, 0, CSS_FF_UNSET, 0); /* bold */
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        double lx = left + 4.0;
        double ly = ry + ascent - 1.0;
        /* White background behind the legend text so it covers the border line */
        double tw = measure_slice(cr, legend, strlen(legend));
        set_rgb(cr, th->content_bg);
        cairo_rectangle(cr, lx - 2.0, ly - fe.ascent, tw + 4.0, fe.height);
        cairo_fill(cr);
        set_rgb(cr, th->text);
        draw_slice(cr, lx, ly, legend, strlen(legend));
        cairo_restore(cr);
        return;
    }

    int author_face = input_author_face(w, b);
    double bw = input_field_width(w, b, content_w);
    if (!author_face) {
        set_rgb(cr, focused ? th->input_bg_focused : th->input_bg);
        cairo_rectangle(cr, left, ry, bw, height);
        cairo_fill(cr);
        set_rgb(cr, focused ? th->link : th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_rectangle(cr, left, ry, bw, height);
        cairo_stroke(cr);
    }

    ui_input_state *st = find_input_state(w, b);
    const char *val = (st != NULL) ? tf_text(&st->field) : (b->value != NULL ? b->value : "");

    content_font(cr, UI_CONTROL_FONT, 0, 0, CSS_FF_UNSET, 0);
    cairo_save(cr);
    /* A styled field's text starts at its content edge: the native 2 px inset would clip
     * its first glyph. */
    double inset = author_face ? 0.0 : 2.0;
    cairo_rectangle(cr, left + inset, ry + 1.0, bw - 2.0 * inset, height - 2.0);
    cairo_clip(cr);
    double tx = author_face ? left : left + UI_INPUT_PAD;
    double ty = ry + ascent + UI_INPUT_PAD;

    /* A password is shown as a run of '*' (one per value byte). */
    char maskbuf[TF_CAP];
    const char *shown = val;
    if (b->input_type == PV_IN_PASSWORD) {
        size_t vl = strlen(val);
        if (vl >= sizeof maskbuf) vl = sizeof maskbuf - 1;
        memset(maskbuf, '*', vl);
        maskbuf[vl] = '\0';
        shown = maskbuf;
    }

    if (shown[0] == '\0' && b->text != NULL && b->text[0] != '\0') {
        /* ::placeholder: hidden (opacity 0 / transparent), the author's color, or
         * the theme's (rd_block.ph_color, caps.css-gated upstream). */
        if (b->ph_color != PV_PH_HIDDEN || w->force_theme) {
            if (b->ph_color >= 0 && !w->force_theme)
                set_rgb(cr, rgb_from_packed(b->ph_color));
            else
                set_rgb(cr, th->input_placeholder);
            draw_slice(cr, tx, ty, b->text, strlen(b->text));
        }
    } else {
        set_rgb(cr, th->input_text);
        draw_slice(cr, tx, ty, shown, strlen(shown));
    }

    if (focused && st != NULL) {
        size_t cur = tf_cursor(&st->field);
        size_t slen = strlen(shown);
        if (cur > slen) cur = slen;
        double cx = tx + measure_slice(cr, shown, cur);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        /* caret-color (2026-07-10): the author tint, already caps.css-gated by
         * rd_build (-1 = auto/off -> theme caret). */
        if (b->caret_color >= 0 && !w->force_theme)
            set_rgb(cr, rgb_from_packed(b->caret_color));
        else
            set_rgb(cr, th->caret);
        cairo_rectangle(cr, cx, ty - fe.ascent, 1.5, fe.height);
        cairo_fill(cr);
    }
    cairo_restore(cr);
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
        int of = blk->object_fit;
        if (of == 0) of = CSS_OFI_FILL; /* unset = fill */
        /* object-position: the share of the free space before the image (0.5 =
         * centred, the initial value; CSS Images 3 5.4). */
        double opx = 0.5, opy = 0.5;
        if (blk->object_pos != 0) {
            opx = (double)CSS_OBJPOS_X(blk->object_pos) / 1000.0;
            opy = (double)CSS_OBJPOS_Y(blk->object_pos) / 1000.0;
        }
        cairo_save(cr);
        cairo_translate(cr, x, y);
        cairo_rectangle(cr, 0.0, 0.0, dw, dh);
        cairo_clip(cr);
        switch (of) {
            case CSS_OFI_FILL:
                /* Stretch to fill box, ignoring aspect ratio. */
                cairo_scale(cr, dw / (double)im->nat_w, dh / (double)im->nat_h);
                break;
            case CSS_OFI_CONTAIN:
                /* Fit within box, aspect preserved, centred. */
                { double sx = dw / (double)im->nat_w, sy = dh / (double)im->nat_h;
                  double s = (sx < sy) ? sx : sy;
                  cairo_translate(cr, (dw - im->nat_w * s) * opx, (dh - im->nat_h * s) * opy);
                  cairo_scale(cr, s, s); }
                break;
            case CSS_OFI_COVER:
                /* Fill box, aspect preserved, cropped. */
                { double sx = dw / (double)im->nat_w, sy = dh / (double)im->nat_h;
                  double s = (sx > sy) ? sx : sy;
                  cairo_translate(cr, (dw - im->nat_w * s) * opx, (dh - im->nat_h * s) * opy);
                  cairo_scale(cr, s, s); }
                break;
            case CSS_OFI_NONE:
                /* No scaling, centred in box. */
                cairo_translate(cr, (dw - (double)im->nat_w) * opx,
                                (dh - (double)im->nat_h) * opy);
                break;
            case CSS_OFI_SCALE_DOWN:
                /* Like none or contain, whichever gives a SMALLER image. */
                { double sx = dw / (double)im->nat_w, sy = dh / (double)im->nat_h;
                  double s = (sx < sy) ? sx : sy;
                  if (s > 1.0) { s = 1.0;
                      cairo_translate(cr, (dw - (double)im->nat_w) * opx,
                                      (dh - (double)im->nat_h) * opy);
                  } else {
                      cairo_translate(cr, (dw - im->nat_w * s) * opx,
                                      (dh - im->nat_h * s) * opy);
                  }
                  cairo_scale(cr, s, s); }
                break;
        }
        cairo_set_source_surface(cr, im->surface, 0.0, 0.0);
        int nearest = (blk->image_rendering == CSS_IR_PIXELATED ||
                       blk->image_rendering == CSS_IR_CRISP_EDGES);
        cairo_pattern_set_filter(cairo_get_source(cr),
                                 nearest ? CAIRO_FILTER_NEAREST : CAIRO_FILTER_GOOD);
        cairo_paint(cr);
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
 * text-align places it like a line of text. 0 when the image has no display size (a
 * placeholder is painted instead). ONE answer for the painter and for page JS geometry. */
int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
                   double content_w, double *x, double *y, double *dw, double *dh) {
    repl_edges ed = replaced_edges(w->doc, blk, content_w);
    double box_w = content_w - repl_edges_x(&ed);
    if (!image_display_size(w, blk, box_w, dw, dh)) return 0;
    double ax = 0.0, img_slack = box_w - *dw;
    if (img_slack > 0.0) {
        if (blk->text_align == CSS_ALIGN_CENTER)     ax = img_slack / 2.0;
        else if (blk->text_align == CSS_ALIGN_RIGHT) ax = img_slack;
    }
    *x = left + ed.ml + ed.bl + ed.pl + ax;
    *y = ry + ed.mt + ed.bt + ed.pt;
    return 1;
}

void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                            double left, double ry, double content_w, double row_h) {
    const ui_theme *th = &w->theme;
    (void)row_h;
    repl_edges ed = replaced_edges(w->doc, blk, content_w);
    double box_w = content_w - repl_edges_x(&ed);
    double ox = ed.ml + ed.bl + ed.pl, oy = ed.mt + ed.bt + ed.pt;

    double dw, dh, ix, iy;
    if (image_row_rect(w, blk, left, ry, content_w, &ix, &iy, &dw, &dh)) {
        paint_replaced_frame(cr, w->doc, blk, &ed, ix, iy, dw, dh);
        if (w->video_host_href != NULL && blk->href != NULL
            && strcmp(blk->href, w->video_host_href) == 0
            && blit_video_frame(cr, w, ix, iy, dw, dh)) return;
        blit_image_box(cr, w, blk, ix, iy, dw, dh);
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
    if (placeholder_display_size(blk, box_w, &pdw, &pdh)) {
        double ax = 0.0, slack = box_w - pdw;
        if (slack > 0.0) {
            if (blk->text_align == CSS_ALIGN_CENTER)     ax = slack / 2.0;
            else if (blk->text_align == CSS_ALIGN_RIGHT) ax = slack;
        }
        double bx = left + ox + ax, by = ry + oy;
        paint_replaced_frame(cr, w->doc, blk, &ed, bx, by, pdw, pdh);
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
