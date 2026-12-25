/*
 * bui_stack — painting order: overflow clips, filters, animations and stacking contexts
 * (CSS 2.1 Appendix E, spec/compositor.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"


/* Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying
 * block_id bid, returning 1 if any exists. A box is split into several rc_boxes
 * whenever its content spans more than one layout band -- a float column, or a
 * page-level `body{overflow:hidden}`/`overflow-x:hidden` wrapper whose flow
 * crosses the header into the results. Clipping overflow:hidden to the FIRST
 * fragment alone clamped the clip to that first band and hid everything below it
 * (DuckDuckGo results, any site that puts overflow:hidden on a top-level
 * wrapper). The clip must be the box's FULL border box. */
int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out) {
    int found = 0;
    double x0 = 0, y0 = 0, x1 = 0, y1 = 0, dx = 0, dy = 0;
    /* A box inside an out-of-flow subtree was laid out in that subtree's own layout. */
    const rc_layout *Lb = L;
    if (L->oof_sub != NULL) {
        int anchor = bt_oof_anchor(doc->boxes, rd_box_count(doc), bid);
        if (anchor >= 0 && anchor != bid && (size_t)anchor < L->noof_sub
            && L->oof_sub[anchor].L != NULL) {
            Lb = L->oof_sub[anchor].L;
            dx = L->oof_sub[anchor].dx; dy = L->oof_sub[anchor].dy;
        }
    }
    for (size_t i = 0; i < Lb->nbox; ++i) {
        const rc_box *b = &Lb->boxes[i];
        if (b->block_id != bid) continue;
        double bx0 = b->x + dx, by0 = b->top + dy, bx1 = bx0 + b->w, by1 = by0 + b->h;
        if (!found) { x0 = bx0; y0 = by0; x1 = bx1; y1 = by1; found = 1; }
        else {
            if (bx0 < x0) x0 = bx0;
            if (by0 < y0) y0 = by0;
            if (bx1 > x1) x1 = bx1;
            if (by1 > y1) y1 = by1;
        }
    }
    /* An absolute/fixed box has no in-flow fragment: its rect is the positioner's. */
    for (size_t i = 0; !found && i < L->npositioned; ++i) {
        const bt_positioned *p = &L->positioned[i];
        if ((int)p->box_index != bid) continue;
        x0 = p->x; y0 = p->y; x1 = p->x + p->w; y1 = p->y + p->h;
        found = 1;
    }
    if (!found) return 0;
    memset(out, 0, sizeof *out);
    out->x = x0; out->top = y0; out->w = x1 - x0; out->h = y1 - y0;
    out->block_id = bid;
    return 1;
}

/* Computes the PADDING-box rect (in page coords: y, x, w, h) of a box: the region
 * overflow clips to (CSS Overflow 3 2.2 -- the padding edge, i.e. the border box minus
 * the border only). Clipping to the content box instead hid every absolutely positioned
 * overlay (inset:0 / left:0;top:0;width:100%) of a padded section. */
static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            double origin, double left, double *oy, double *ox,
                            double *ow, double *oh) {
    double bl = box_edge_px(d->bord_lw), br = box_edge_px(d->bord_rw);
    double bt = box_edge_px(d->bord_tw), bb = box_edge_px(d->bord_bw);
    *oy = origin + bx->top + bt;
    *ox = left   + bx->x   + bl;
    double cw = bx->w - bl - br;
    double ch = bx->h - bt - bb;
    *ow = (cw >= 1.0) ? cw : 1.0;
    *oh = (ch >= 1.0) ? ch : 1.0;
}

/* Clips to the padding edge (cx, cy, cw, ch) of a box whose border box is bw x bh. The curve of
 * border-radius clips too (CSS Backgrounds 3 section 5.3): the inner radius of a corner is the
 * outer one less the wider of its two borders. */
static void ov_clip_to(cairo_t *cr, const pv_box_def *d, double bw, double bh,
                       double cx, double cy, double cw, double ch) {
    const int px[4] = { d->border_radius, d->border_radius_tr, d->border_radius_br, d->border_radius_bl };
    const int pm[4] = { d->radius_tl_pct, d->radius_tr_pct, d->radius_br_pct, d->radius_bl_pct };
    double bt = box_edge_px(d->bord_tw), br = box_edge_px(d->bord_rw);
    double bb = box_edge_px(d->bord_bw), bl = box_edge_px(d->bord_lw);
    const double edge[4] = { fmax(bt, bl), fmax(bt, br), fmax(bb, br), fmax(bb, bl) };
    double basis = (bw < bh) ? bw : bh, rc[4];
    for (int k = 0; k < 4; ++k)
        rc[k] = fmax(0.0, box_edge_px(px[k]) + basis * (double)pm[k] / 1000.0 - edge[k]);
    box_path4(cr, cx, cy, cw, ch, rc);
}

/* A row's owning box index (pv_box_def), for overflow-clip ancestor lookups and
 * (M1.1 increment 4) stacking-context grouping. rc_row.blk is populated ONLY for
 * RC_IMAGE rows (see its declaration); a text row's owning box instead rides its
 * first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alone silently resolved every text row to "no owning box" (-1),
 * which meant overflow:hidden ancestor clipping never engaged for a plain text
 * row (only for images). -1 when neither is available. */
int row_owner_block_id(const rc_layout *L, const rc_row *r) {
    if (r->blk != NULL) return (int)r->blk->block_id;
    if (r->owned) return r->owner;
    if (r->count > 0 && r->first < L->nfrag) return L->frags[r->first].block_id;
    return -1;
}

/* The path of a box's clip-path shape at x, y, its fill rule set. 0 when it has none. */
static int shape_path(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, double bh) {
    csh_shape s;
    csh_path p;
    if (def->clip_shape[0] == '\0' || !csh_parse(def->clip_shape, &s)) return 0;
    csh_resolve(&s, bw, bh, &p);
    cairo_new_path(cr);
    if (p.kind == CSH_POLYGON) {
        for (int i = 0; i < p.n; ++i) cairo_line_to(cr, x + p.x[i], y + p.y[i]);
        cairo_close_path(cr);
    } else if (p.kind == CSH_INSET) {
        static const double AT[4] = { M_PI, 1.5 * M_PI, 0.0, 0.5 * M_PI };
        for (int k = 0; k < 4 && p.x[1] > p.x[0] && p.y[1] > p.y[0]; ++k) {
            double rx = p.round[0][k], ry = p.round[1][k];
            int far_x = k == 1 || k == 2, far_y = k >= 2;
            if (!(rx > 0.0) || !(ry > 0.0)) { cairo_line_to(cr, x + p.x[far_x], y + p.y[far_y]); continue; }
            cairo_save(cr);
            cairo_translate(cr, x + p.x[far_x] + (far_x ? -rx : rx), y + p.y[far_y] + (far_y ? -ry : ry));
            cairo_scale(cr, rx, ry);
            cairo_arc(cr, 0.0, 0.0, 1.0, AT[k], AT[k] + 0.5 * M_PI);
            cairo_restore(cr);
        }
        cairo_close_path(cr);
    } else if (p.rx > 0.0 && p.ry > 0.0) {
        cairo_save(cr);
        cairo_translate(cr, x + p.cx, y + p.cy);
        cairo_scale(cr, p.rx, p.ry);
        cairo_arc(cr, 0.0, 0.0, 1.0, 0.0, 2.0 * M_PI);
        cairo_restore(cr);
    }
    cairo_set_fill_rule(cr, p.evenodd ? CAIRO_FILL_RULE_EVEN_ODD : CAIRO_FILL_RULE_WINDING);
    return 1;
}

/* Clips to a clip-path shape on the box at x, y. 0 when there is none: nothing was saved. */
static int clip_to_shape(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, double bh) {
    if (def->clip_shape[0] == '\0') return 0;
    cairo_save(cr);
    if (!shape_path(cr, def, x, y, bw, bh)) { cairo_restore(cr); return 0; }
    cairo_clip(cr);      /* an empty path clips everything, as an empty shape does */
    cairo_set_fill_rule(cr, CAIRO_FILL_RULE_WINDING);
    return 1;
}

#define CLIP_BY_PATH (1 << 24)   /* a clip-stack entry: the box's clip-path, not its overflow */
_Static_assert(BT_MAX_POSITIONED <= CLIP_BY_PATH, "box ids and the clip-path tag share an int");

/* Which clips of the box itself apply: none (its painter sets them), its clip-path (its decoration),
 * or its overflow too (its content). */
enum { OWN_NONE, OWN_PATH, OWN_ALL };

/* The clips around box `bid`, outermost first: overflow ones as ov_collect_chain finds them, and the
 * clip-path of every box, which cuts its whole subtree whatever its containing block (CSS Masking 1 3.5). */
static int clip_chain(const rd_doc *doc, int bid, int own, int out[OV_MAX_DEPTH]) {
    int of[OV_MAX_DEPTH], nof = ov_collect_chain(doc, bid, of, OV_MAX_DEPTH), rev[OV_MAX_DEPTH], n = 0;
    size_t guard = rd_box_count(doc);
    for (int id = bid; id >= 0 && guard > 0 && n < OV_MAX_DEPTH; --guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (nof > 0 && of[nof - 1] == id) {
            --nof;
            if (id != bid || own == OWN_ALL) rev[n++] = id;
        }
        if (n < OV_MAX_DEPTH && d->clip_shape[0] != '\0' && (id != bid || own != OWN_NONE))
            rev[n++] = id | CLIP_BY_PATH;
        id = d->parent_id;
    }
    for (int i = 0; i < n; ++i) out[i] = rev[n - 1 - i];
    return n;
}

/* Reconciles the cairo overflow clip stack: pops clips that are no longer
 * ancestors of block_id (common-prefix rule), pushes clips for new overflow:
 * hidden ancestors that aren't on the stack yet, outermost first. clip_stack
 * stores block_id of each active overflow:hidden box.
 *
 * Each clip sits where the transforms around its box put it (up to `stop`, exclusive: what the
 * caller's matrix already holds): clipping a `top:50%; translateY(-50%)` modal to its untransformed
 * rect cut off its upper half. */
static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                            const browser_window *w, int block_id, int stop, const rc_layout *L,
                            double origin, double left, int own) {
    const rd_doc *doc = w->doc;
    int new_chain[OV_MAX_DEPTH];
    int new_depth = clip_chain(doc, block_id, own, new_chain);

    /* Find common prefix (the outer boxes that are still ancestors of the new
     * block_id and match the current stack). */
    int common = 0;
    while (common < *clip_depth && common < new_depth &&
           clip_stack[common] == new_chain[common])
        ++common;

    /* Pop clips that are no longer on the common prefix (innermost first). */
    while (*clip_depth > common) {
        cairo_restore(cr);
        (*clip_depth)--;
    }

    /* Push new clips (outermost first). Each entry in new_chain beyond the
     * common prefix needs a cairo_save + rectangle clip. */
    for (int k = common; k < new_depth; ++k) {
        int id = new_chain[k] & ~CLIP_BY_PATH, by_path = (new_chain[k] & CLIP_BY_PATH) != 0;
        rc_box bx;
        if (!ov_box_bounds(doc, L, id, &bx)) continue;  /* no rc_box (positioned?) */
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) continue;
        double cy, cx, cw, ch;
        ov_content_rect(&bx, d, origin, left, &cy, &cx, &cw, &ch);
        cairo_save(cr);
        cairo_matrix_t keep;
        cairo_get_matrix(cr, &keep);
        cairo_matrix_t around;
        if (flow_matrix(w, L, id, stop, left, origin, &around) == FLOW_MOVED)
            cairo_transform(cr, &around);
        int drawn = by_path ? shape_path(cr, d, left + bx.x, origin + bx.top, bx.w, bx.h) : 1;
        if (!by_path) ov_clip_to(cr, d, bx.w, bx.h, cx, cy, cw, ch);
        cairo_set_matrix(cr, &keep);
        if (drawn) cairo_clip(cr);
        cairo_set_fill_rule(cr, CAIRO_FILL_RULE_WINDING);
        clip_stack[*clip_depth] = new_chain[k];
        (*clip_depth)++;
    }
}

void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id,
                  int stop, const rc_layout *L, double origin, double left) {
    ov_reconcile_at(cr, clip_stack, clip_depth, w, block_id, stop, L, origin, left, OWN_ALL);
}

void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id,
                      int stop, const rc_layout *L, double origin, double left) {
    ov_reconcile_at(cr, clip_stack, clip_depth, w, block_id, stop, L, origin, left, OWN_PATH);
}

/* Does this box need its own offscreen compositing group? Single source of truth:
 * the compositor's cx_forms_stacking_context (spec/compositor.md), fed straight
 * from the box's resolved style -- the same predicate box_tree.c already uses to
 * decide Stage-2 paint ORDER now also decides the painter's compositing MECHANISM.
 * NULL-safe (cx_forms_stacking_context(NULL) is 0). */
int box_forms_stacking_context(const pv_box_def *def) {
    if (def == NULL) return 0;
    cx_style st = {
        .position = def->position,
        .z_index = (def->z_index == PV_LEN_UNSET) ? 0 : def->z_index,
        .z_auto = (def->z_index == PV_LEN_UNSET) ? 1 : 0,
        .opacity = def->opacity,
        .mix_blend = def->mix_blend,
        .isolation = def->isolation,
        .is_float = 0, .is_inline = 0,
        .has_transform = def->transform_tx != PV_LEN_UNSET ||
                         def->transform_ty != PV_LEN_UNSET ||
                         def->transform_tx_pct != 0 ||
                         def->transform_ty_pct != 0 ||
                         def->transform_sx != PV_LEN_UNSET ||
                         def->transform_sy != PV_LEN_UNSET ||
                         def->transform_rotate != PV_LEN_UNSET ||
                         def->transform_skx != PV_LEN_UNSET ||
                         def->transform_sky != PV_LEN_UNSET,
    };
    if (def->animated) return 1;                 /* spec/motion.md 4 */
    if (def->mask_n > 0) return 1;              /* a mask composes the box through a group */
    if (def->filter_blur > 0 || def->filter_grayscale > 0 ||
        def->filter_brightness > 0 || def->filter_contrast > 0 ||
        def->filter_sepia > 0 || def->filter_invert > 0 ||
        def->filter_saturate > 0 || def->filter_hue_rotate > 0 ||
        def->filter_drop_color >= 0) return 1;  /* R3: filter needs SC */
    if (def->backdrop_blur > 0) return 1;  /* backdrop-filter needs SC, like filter */
    return cx_forms_stacking_context(&st);
}

/* Maps CSS mix-blend-mode to the Cairo compositing operator used when a box's
 * offscreen group is blended back over its backdrop. Cairo's separable and
 * non-separable blend operators are a 1:1 match for the CSS values (both trace to
 * the same Porter-Duff/W3C Compositing spec); NORMAL/unset is the ordinary OVER
 * operator every other paint call in this file already uses implicitly. */
static cairo_operator_t bui_blend_operator(int mix_blend) {
    switch (mix_blend) {
        case CSS_MB_MULTIPLY:    return CAIRO_OPERATOR_MULTIPLY;
        case CSS_MB_SCREEN:      return CAIRO_OPERATOR_SCREEN;
        case CSS_MB_OVERLAY:     return CAIRO_OPERATOR_OVERLAY;
        case CSS_MB_DARKEN:      return CAIRO_OPERATOR_DARKEN;
        case CSS_MB_LIGHTEN:     return CAIRO_OPERATOR_LIGHTEN;
        case CSS_MB_COLOR_DODGE: return CAIRO_OPERATOR_COLOR_DODGE;
        case CSS_MB_COLOR_BURN:  return CAIRO_OPERATOR_COLOR_BURN;
        case CSS_MB_DIFFERENCE:  return CAIRO_OPERATOR_DIFFERENCE;
        case CSS_MB_EXCLUSION:   return CAIRO_OPERATOR_EXCLUSION;
        case CSS_MB_HUE:         return CAIRO_OPERATOR_HSL_HUE;
        case CSS_MB_SATURATION:  return CAIRO_OPERATOR_HSL_SATURATION;
        case CSS_MB_COLOR:       return CAIRO_OPERATOR_HSL_COLOR;
        case CSS_MB_LUMINOSITY:  return CAIRO_OPERATOR_HSL_LUMINOSITY;
        case CSS_MB_PLUS_LIGHTER: return CAIRO_OPERATOR_ADD;
        default:                  return CAIRO_OPERATOR_OVER;
    }
}

/* Gaussian blur of a premultiplied ARGB32 surface, standard deviation `sigma` px, in place
 * (CSS Filter Effects 1: `blur(N)` is a Gaussian of deviation N, and what lies outside the
 * surface is transparent -- not a clamped copy of the edge pixel, which smeared the border
 * colour across the whole blur). Each channel goes through the three-pass box approximation
 * in box_blur (premultiplied channels blur linearly, so channel by channel is exact). A
 * surface over BB_MAX_PIXELS is left sharp. */
const cairo_user_data_key_t bui_blur_cache_key;

static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma) {
    if (!(sigma > 0.0)) return;
    int sw = cairo_image_surface_get_width(surf);
    int sh = cairo_image_surface_get_height(surf);
    if (sw <= 0 || sh <= 0) return;
    int stride = cairo_image_surface_get_stride(surf);
    unsigned char *base = cairo_image_surface_get_data(surf);
    if (base == NULL) return;
    cairo_surface_flush(surf);
    /* Only the rectangle that holds ink plus the blur's reach can change: a group-sized surface
     * that holds one small element used to cost three passes over every pixel of every channel. */
    int rc[4];
    if (!bb_ink_rect(base, sw, sh, stride, sigma, rc)) return;
    int w = rc[2] - rc[0], h = rc[3] - rc[1];
    /* What the frame before blurred is most often what this one does (spec/blur_cache.md). */
    (void)bbc_blur((bbc_cache *)cairo_get_user_data(cr, &bui_blur_cache_key),
                   base + (size_t)rc[1] * (size_t)stride + (size_t)rc[0] * 4u, w, h, stride, sigma);
    cairo_surface_mark_dirty(surf);
}

/* backdrop-filter: blur (2026-07-19, glassmorphism v1). Samples the CURRENT
 * paint target under the box rect (device-space bounding box of the possibly
 * transformed user rect, expanded by the blur radius), blurs the sample with
 * the same bui_box_blur_surface filter blur uses, and paints it back clipped
 * to the box rect (border-radius honoured) -- the box's own translucent
 * background then composites on top. MUST be called BEFORE the box's
 * cairo_push_group (a freshly-pushed group is empty; the backdrop lives in the
 * surface below). Degrades to a no-op when the target is not sampleable (a
 * vector PDF surface) or on any surface error -- never a crash, never
 * non-finite coordinates. */
void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                    double bx, double by, double bw, double bh) {
    if (def == NULL || def->backdrop_blur <= 0) return;
    if (bw <= 0.0 || bh <= 0.0) return;
    int radius = def->backdrop_blur;
    if (radius > 256) radius = 256;
    cairo_surface_t *target = cairo_get_group_target(cr);
    if (target == NULL) return;
    if (cairo_surface_get_type(target) != CAIRO_SURFACE_TYPE_IMAGE) return;

    double cxs[4] = { bx, bx + bw, bx, bx + bw };
    double cys[4] = { by, by, by + bh, by + bh };
    double minx = 0.0, miny = 0.0, maxx = 0.0, maxy = 0.0;
    for (int i = 0; i < 4; ++i) {
        double dx = cxs[i], dy = cys[i];
        cairo_user_to_device(cr, &dx, &dy);
        if (i == 0 || dx < minx) minx = dx;
        if (i == 0 || dx > maxx) maxx = dx;
        if (i == 0 || dy < miny) miny = dy;
        if (i == 0 || dy > maxy) maxy = dy;
    }
    if (!isfinite(minx) || !isfinite(miny) || !isfinite(maxx) || !isfinite(maxy)) return;
    int sx0 = (int)floor(minx) - radius;
    int sy0 = (int)floor(miny) - radius;
    int sw = (int)ceil(maxx - minx) + 2 * radius;
    int sh = (int)ceil(maxy - miny) + 2 * radius;
    if (sw < 1 || sh < 1) return;
    if (sw > 4096) sw = 4096;
    if (sh > 4096) sh = 4096;

    cairo_surface_t *snap = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, sw, sh);
    if (cairo_surface_status(snap) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(snap);
        return;
    }
    cairo_surface_flush(target);
    cairo_t *scr = cairo_create(snap);
    cairo_set_source_surface(scr, target, (double)-sx0, (double)-sy0);
    cairo_paint(scr);
    cairo_destroy(scr);
    bui_gaussian_blur_surface(cr, snap, (double)radius);

    cairo_save(cr);
    double rad = (def->border_radius > 0 && def->border_radius != PV_LEN_UNSET)
               ? (double)def->border_radius : 0.0;
    box_path(cr, bx, by, bw, bh, rad);
    cairo_clip(cr);
    cairo_identity_matrix(cr);
    cairo_set_source_surface(cr, snap, (double)sx0, (double)sy0);
    cairo_paint(cr);
    cairo_restore(cr);
    cairo_surface_destroy(snap);
}

/* The layout rect (x, y, w, h) and rc_box of box `ref`, found among the in-flow boxes or the
 * positioned ones; 0 when it was laid out nowhere. */
static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out) {
    if (L == NULL || ref < 0) return 0;
    for (size_t i = 0; i < L->nbox; ++i) {
        if (L->boxes[i].block_id == ref) { *out = L->boxes[i]; return 1; }
    }
    for (size_t i = 0; i < L->npositioned; ++i) {
        const bt_positioned *pb = &L->positioned[i];
        if ((int)pb->box_index != ref) continue;
        memset(out, 0, sizeof *out);
        out->block_id = ref;
        out->x = pb->x; out->top = pb->y; out->w = pb->w; out->h = pb->h;
        return 1;
    }
    return 0;
}

static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,
                                       double ox, double oy, double alpha,
                                       const bui_mask_ctx *mc, int *out_x, int *out_y) {
    if (def == NULL || bx_in == NULL || def->mask_n <= 0) return NULL;
    /* An inherited mask is measured against the box that declared it (its rect, borders,
     * padding and radii), so every descendant box shows the same slice of one mask. */
    rc_box ref_box;
    const rc_box *bx = bx_in;
    const pv_box_def *gdef = def;
    if (def->mask_ref1 > 0 && mc != NULL && bui_mask_ref_rect(mc->L, def->mask_ref1 - 1, &ref_box)) {
        bx = &ref_box;
        if (mc->doc != NULL) {
            const pv_box_def *rdef = rd_box_at(mc->doc, (size_t)(def->mask_ref1 - 1));
            if (rdef != NULL) gdef = rdef;
        }
        /* a positioned ref carries no decoration of its own: take it from its def */
        if (gdef != def) {
            ref_box.bord_tw = gdef->bord_tw; ref_box.bord_rw = gdef->bord_rw;
            ref_box.bord_bw = gdef->bord_bw; ref_box.bord_lw = gdef->bord_lw;
            if (ref_box.radius_c[0] == 0.0 && ref_box.radius_c[1] == 0.0 &&
                ref_box.radius_c[2] == 0.0 && ref_box.radius_c[3] == 0.0) {
                ref_box.radius_c[0] = box_edge_px(gdef->border_radius);
                ref_box.radius_c[1] = box_edge_px(gdef->border_radius_tr);
                ref_box.radius_c[2] = box_edge_px(gdef->border_radius_br);
                ref_box.radius_c[3] = box_edge_px(gdef->border_radius_bl);
            }
        }
    }
    if (bx->w <= 0.0 || bx->h <= 0.0) return NULL;
    double x = ox + bx->x, y = oy + bx->top, w = bx->w, h = bx->h;
    int ix = (int)floor(x) - 1, iy = (int)floor(y) - 1;
    int iw = (int)ceil(w) + 3, ih = (int)ceil(h) + 3;
    if (iw < 1 || ih < 1 || iw > 8192 || ih > 8192 || (long long)iw * ih > (long long)BB_MAX_PIXELS)
        return NULL;
    /* Only what the clip lets through: a masked section is several screens tall, and its whole mask
     * was built on every frame. Nothing in sight leaves one clear pixel, which hides the box. */
    double vx0, vy0, vx1, vy1;
    cairo_clip_extents(cr, &vx0, &vy0, &vx1, &vy1);
    if (isfinite(vx0) && isfinite(vy0) && isfinite(vx1) && isfinite(vy1)
        && fabs(vx0) < 1e8 && fabs(vy0) < 1e8 && fabs(vx1) < 1e8 && fabs(vy1) < 1e8) {
        int rx = ix + iw, ry = iy + ih;
        if ((int)floor(vx0) - 1 > ix) ix = (int)floor(vx0) - 1;
        if ((int)floor(vy0) - 1 > iy) iy = (int)floor(vy0) - 1;
        if ((int)ceil(vx1) + 1 < rx) rx = (int)ceil(vx1) + 1;
        if ((int)ceil(vy1) + 1 < ry) ry = (int)ceil(vy1) + 1;
        iw = (rx > ix) ? rx - ix : 1;
        ih = (ry > iy) ? ry - iy : 1;
    }
    double bt = box_edge_px(bx->bord_tw), br = box_edge_px(bx->bord_rw);
    double bb = box_edge_px(bx->bord_bw), bl = box_edge_px(bx->bord_lw);
    double pt = box_pad_px(gdef->pad_t, gdef->pad_t_pct, w), pr = box_pad_px(gdef->pad_r, gdef->pad_r_pct, w);
    double pb = box_pad_px(gdef->pad_b, gdef->pad_b_pct, w), pl = box_pad_px(gdef->pad_l, gdef->pad_l_pct, w);
    double rad_basis = (w < h) ? w : h;
    double rc[4];
    for (int k = 0; k < 4; ++k)
        rc[k] = bx->radius_c[k] + ((bx->radius_pct[k] != 0) ? rad_basis * (double)bx->radius_pct[k] / 1000.0 : 0.0);

    cairo_surface_t *res = cairo_image_surface_create(CAIRO_FORMAT_A8, iw, ih);
    if (cairo_surface_status(res) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(res); return NULL; }
    cairo_t *c = cairo_create(res);
    int n = def->mask_n > CM_LAYERS ? CM_LAYERS : def->mask_n;
    int comp = def->mask_comp;
    for (int i = n - 1; i >= 0; --i) {
        cm_layer ly;
        cm_decode_layer(def->mask_w[i * 3], def->mask_w[i * 3 + 1], def->mask_w[i * 3 + 2], &ly);
        if (ly.kind == 0) continue;                       /* a `none` layer masks nothing */
        int clip = (def->mask_clip >> (2 * i)) & 3;
        /* The clip box and its corner radii: each step in shrinks the radii by that edge. */
        double cx0 = x, cy0 = y, cw = w, ch = h;
        double crc[4] = { rc[0], rc[1], rc[2], rc[3] };
        if (clip >= CM_CLIP_PADDING) {
            cx0 += bl; cy0 += bt; cw -= bl + br; ch -= bt + bb;
            crc[0] -= (bl > bt ? bl : bt); crc[1] -= (br > bt ? br : bt);
            crc[2] -= (br > bb ? br : bb); crc[3] -= (bl > bb ? bl : bb);
        }
        if (clip >= CM_CLIP_CONTENT) {
            cx0 += pl; cy0 += pt; cw -= pl + pr; ch -= pt + pb;
            crc[0] -= (pl > pt ? pl : pt); crc[1] -= (pr > pt ? pr : pt);
            crc[2] -= (pr > pb ? pr : pb); crc[3] -= (pl > pb ? pl : pb);
        }
        if (cw <= 0.0 || ch <= 0.0) continue;
        for (int k = 0; k < 4; ++k) if (crc[k] < 0.0) crc[k] = 0.0;
        int cols[4] = { 0, 0, 0, 0 };
        for (int k = 0; k < ly.nst; ++k) {
            int t = ((255 - ly.alpha[k]) * 127 + 127) / 255;   /* back to 0 opaque .. 127 clear */
            cols[k] = (t & 0x7f) << 24;
        }
        /* The first layer painted is the lowest; every later one composes onto what is there. */
        static const cairo_operator_t OPS[4] = {
            CAIRO_OPERATOR_OVER, CAIRO_OPERATOR_OUT, CAIRO_OPERATOR_IN, CAIRO_OPERATOR_XOR };
        cairo_set_operator(c, (i == n - 1) ? CAIRO_OPERATOR_OVER
                                           : OPS[(comp >= 0 && comp <= 3) ? comp : 0]);
        /* A url() image layer (always layer 0, css_mask.c): its decoded pixels ARE the
         * alpha, placed over the clip box like a background-image (bui_mask_img.c).
         * Not loaded / blocked / undecodable leaves the transparent layer: hidden. */
        if (i == 0 && gdef->mask_url[0] != '\0' && mc != NULL && mc->w != NULL) {
            const ui_bg_image *mi = find_bg_image(mc->w, gdef->mask_url);
            if (mi != NULL && mi->surface != NULL)
                (void)bui_paint_mask_image(c, mi->surface, mi->nat_w, mi->nat_h, gdef->mask_geo,
                                           cx0 - ix, cy0 - iy, cw, ch);
            continue;
        }
        cairo_pattern_t *pat = bui_linear_grad(cx0 - ix, cy0 - iy, cw, ch, ly.angle, cols, ly.pos, ly.nst, 1.0);
        cairo_set_source(c, pat);
        box_path4(c, cx0 - ix, cy0 - iy, cw, ch, crc);
        cairo_fill(c);
        cairo_pattern_destroy(pat);
    }
    cairo_destroy(c);
    if (alpha < 1.0) {                                   /* fold the box's opacity into the mask */
        cairo_surface_t *r2 = cairo_image_surface_create(CAIRO_FORMAT_A8, iw, ih);
        if (cairo_surface_status(r2) == CAIRO_STATUS_SUCCESS) {
            cairo_t *c2 = cairo_create(r2);
            cairo_set_source_rgba(c2, 0.0, 0.0, 0.0, alpha);
            cairo_mask_surface(c2, res, 0.0, 0.0);
            cairo_destroy(c2);
            cairo_surface_destroy(res);
            res = r2;
        } else {
            cairo_surface_destroy(r2);
        }
    }
    *out_x = ix; *out_y = iy;
    return res;
}

/* Composites the currently-pushed group back onto cr using def's opacity/mix-blend
 * (the group must already be open via cairo_push_group). Restores CAIRO_OPERATOR_OVER
 * afterwards so callers never leak a non-default operator into later paint calls. */
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy,
                                    const bui_mask_ctx *mc) {
    int needs_blur = (def && def->filter_blur > 0);
    int needs_grayscale = (def && def->filter_grayscale > 0);
    int needs_brightness = (def && def->filter_brightness > 0 && def->filter_brightness != 100);
    int needs_contrast = (def && def->filter_contrast > 0 && def->filter_contrast != 100);
    int needs_sepia = (def && def->filter_sepia > 0);
    int needs_invert = (def && def->filter_invert > 0);
    int needs_saturate = (def && def->filter_saturate > 0 && def->filter_saturate != 100);
    int needs_hue_rotate = (def && def->filter_hue_rotate > 0);
    int needs_drop = (def && def->filter_drop_color >= 0);
    int any_filter = needs_blur || needs_grayscale || needs_brightness || needs_contrast
                  || needs_sepia || needs_invert || needs_saturate || needs_hue_rotate
                  || needs_drop;
    cairo_pattern_t *group = NULL;
    cairo_surface_t *flt_surf = NULL;

    if (any_filter) {
        group = cairo_pop_group(cr);

        double x1, y1, x2, y2;
        cairo_clip_extents(cr, &x1, &y1, &x2, &y2);
        x1 = floor(x1); y1 = floor(y1);
        int fw = (int)ceil(x2 - x1), fh = (int)ceil(y2 - y1);
        if (fw < 1) fw = 1;
        if (fh < 1) fh = 1;
        if (fw > 4096) fw = 4096;
        if (fh > 4096) fh = 4096;

        flt_surf = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, fw, fh);
        cairo_t *fcr = cairo_create(flt_surf);
        /* The group is in cr's user space and the surface starts at the clip's corner: without
         * the shift a filtered box came out displaced by that corner (the window's toolbar). */
        cairo_translate(fcr, -x1, -y1);
        cairo_set_source(fcr, group);
        cairo_paint(fcr);

        /* Phase R3: filter operations applied in order (blur first, then
         * grayscale, matching CSS filter list semantics). */
        if (needs_blur) {
            int radius = def->filter_blur;
            if (radius > 256) radius = 256;
            bui_gaussian_blur_surface(cr, flt_surf, (double)radius);
        }

        /* Colour filters only: with blur alone this pass was an unpremultiply/premultiply
         * round trip that changed nothing but rounding, over every pixel of the group. */
        if (needs_grayscale || needs_brightness || needs_contrast
            || needs_sepia || needs_invert || needs_saturate || needs_hue_rotate) {
            unsigned char *data = cairo_image_surface_get_data(flt_surf);
            int stride = cairo_image_surface_get_stride(flt_surf);
            int gs_pct = (def) ? def->filter_grayscale : 0;
            if (gs_pct > 100) gs_pct = 100;
            double gs_factor = (double)gs_pct / 100.0;
            double br_factor = def ? cv_filter_scale(def->filter_brightness) : 1.0;
            double ct_factor = def ? cv_filter_scale(def->filter_contrast) : 1.0;
            double se_factor = (def && def->filter_sepia > 0)
                             ? (double)def->filter_sepia / 100.0 : 0.0;
            double in_factor = (def && def->filter_invert > 0)
                             ? (double)def->filter_invert / 100.0 : 0.0;
            double sa_factor = def ? cv_filter_scale(def->filter_saturate) : 1.0;
            int h_rot = (def) ? def->filter_hue_rotate : 0;
            for (int y = 0; y < fh; ++y) {
                uint32_t *row = (uint32_t *)(data + y * stride);
                for (int x = 0; x < fw; ++x) {
                    uint32_t px = row[x];
                    /* The surface is premultiplied ARGB: a transparent pixel has
                     * no colour to filter, and running invert()/brightness() on
                     * its zero channels made (255,255,255,alpha 0) -- an invalid
                     * premultiplied value Cairo composites as ADDITIVE white over
                     * everything behind the group. Filter the straight colour of
                     * the pixels that have one and premultiply the result. */
                    double fa = (double)(px >> 24);
                    if (fa <= 0.0) continue;
                    double un = 255.0 / fa;
                    double fr = (double)((px >> 16) & 0xff) * un;
                    double fg = (double)((px >> 8) & 0xff) * un;
                    double fb = (double)(px & 0xff) * un;
                    if (fr > 255.0) fr = 255.0;
                    if (fg > 255.0) fg = 255.0;
                    if (fb > 255.0) fb = 255.0;
                    /* 1. Grayscale */
                    if (gs_pct > 0) {
                        double gray = fr * 0.299 + fg * 0.587 + fb * 0.114;
                        fr += (gray - fr) * gs_factor;
                        fg += (gray - fg) * gs_factor;
                        fb += (gray - fb) * gs_factor;
                    }
                    /* 2. Sepia */
                    if (se_factor > 0.0) {
                        double sr = fr * 0.393 + fg * 0.769 + fb * 0.189;
                        double sg = fr * 0.349 + fg * 0.686 + fb * 0.168;
                        double sb = fr * 0.272 + fg * 0.534 + fb * 0.131;
                        fr += (sr - fr) * se_factor;
                        fg += (sg - fg) * se_factor;
                        fb += (sb - fb) * se_factor;
                    }
                    /* 3. Hue-rotate (RGB → HSL → rotate → RGB) */
                    if (h_rot > 0) {
                        double hr = fr / 255.0, hg = fg / 255.0, hb = fb / 255.0;
                        double hmx = hr, hmn = hr;
                        if (hg > hmx) hmx = hg;
                        if (hb > hmx) hmx = hb;
                        if (hg < hmn) hmn = hg;
                        if (hb < hmn) hmn = hb;
                        double hl = (hmx + hmn) / 2.0;
                        double hs = 0.0, hh = 0.0;
                        if (hmx > hmn) {
                            double hd = hmx - hmn;
                            hs = (hl > 0.5) ? hd / (2.0 - hmx - hmn) : hd / (hmx + hmn);
                            if (hmx == hr) hh = (hg - hb) / hd + (hg < hb ? 6.0 : 0.0);
                            else if (hmx == hg) hh = (hb - hr) / hd + 2.0;
                            else hh = (hr - hg) / hd + 4.0;
                            hh /= 6.0;
                        }
                        hh += (double)h_rot / 360.0;
                        if (hh > 1.0) hh -= 1.0;
                        /* HSL → RGB: inline hue2rgb helper */
                        double hq2 = (hl < 0.5) ? hl * (1.0 + hs) : hl + hs - hl * hs;
                        double hp2 = 2.0 * hl - hq2;
                        double hh3 = hh + 1.0/3.0;
                        if (hh3 > 1.0) hh3 -= 1.0;
                        double hh1 = hh - 1.0/3.0;
                        if (hh1 < 0.0) hh1 += 1.0;
                        #define H2R(p,q,t) (((t) < 1.0/6.0) ? (p) + ((q)-(p))*6.0*(t) : \
                                           ((t) < 1.0/2.0) ? (q) : \
                                           ((t) < 2.0/3.0) ? (p) + ((q)-(p))*(2.0/3.0-(t))*6.0 : (p))
                        fr = H2R(hp2, hq2, hh1) * 255.0;
                        fg = H2R(hp2, hq2, hh) * 255.0;
                        fb = H2R(hp2, hq2, hh3) * 255.0;
                        #undef H2R
                    }
                    /* 4. Saturate (mix with grayscale) */
                    if (sa_factor != 1.0) {
                        double gray = fr * 0.299 + fg * 0.587 + fb * 0.114;
                        fr += (fr - gray) * (sa_factor - 1.0);
                        fg += (fg - gray) * (sa_factor - 1.0);
                        fb += (fb - gray) * (sa_factor - 1.0);
                    }
                    /* 5. Contrast */
                    if (ct_factor != 1.0) {
                        fr = (fr - 128.0) * ct_factor + 128.0;
                        fg = (fg - 128.0) * ct_factor + 128.0;
                        fb = (fb - 128.0) * ct_factor + 128.0;
                    }
                    /* 6. Brightness (multiply) */
                    if (br_factor != 1.0) {
                        fr *= br_factor;
                        fg *= br_factor;
                        fb *= br_factor;
                    }
                    /* 7. Invert */
                    if (in_factor > 0.0) {
                        fr += (255.0 - fr - fr) * in_factor;
                        fg += (255.0 - fg - fg) * in_factor;
                        fb += (255.0 - fb - fb) * in_factor;
                    }
                    /* Clamp */
                    int nr = (int)(fr + 0.5); if (nr < 0) nr = 0; if (nr > 255) nr = 255;
                    int ng = (int)(fg + 0.5); if (ng < 0) ng = 0; if (ng > 255) ng = 255;
                    int nb = (int)(fb + 0.5); if (nb < 0) nb = 0; if (nb > 255) nb = 255;
                    double pm = fa / 255.0;
                    nr = (int)(nr * pm + 0.5);
                    ng = (int)(ng * pm + 0.5);
                    nb = (int)(nb * pm + 0.5);
                    row[x] = (px & 0xff000000) | ((uint32_t)nr << 16) | ((uint32_t)ng << 8) | (uint32_t)nb;
                }
            }
        }
        cairo_destroy(fcr);
        if (needs_drop) {
            /* filter: drop-shadow (2026-07-19): tint the ALPHA silhouette of
             * the (already filtered) group with the shadow color, blur it, and
             * paint it under the group at the declared offset -- the shadow
             * follows the real content shape (PNG transparency, glyphs), not
             * the box rect like box-shadow. */
            cairo_surface_t *sh = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, fw, fh);
            if (cairo_surface_status(sh) == CAIRO_STATUS_SUCCESS) {
                cairo_t *scr = cairo_create(sh);
                ui_rgb dc = rgb_from_packed(def->filter_drop_color & 0xffffff);
                double da = 1.0 - (double)((def->filter_drop_color >> 24) & 0x7f) / 127.0;
                cairo_set_source_rgba(scr, dc.r, dc.g, dc.b, da);
                cairo_mask_surface(scr, flt_surf, 0, 0);
                cairo_destroy(scr);
                int drad = def->filter_drop_blur;
                if (drad > 256) drad = 256;
                if (drad > 0) bui_gaussian_blur_surface(cr, sh, (double)drad / 2.0);
                cairo_set_source_surface(cr, sh,
                                         x1 + (double)def->filter_drop_dx,
                                         y1 + (double)def->filter_drop_dy);
                cairo_paint(cr);
            }
            cairo_surface_destroy(sh);
        }
        cairo_set_source_surface(cr, flt_surf, x1, y1);
        cairo_pattern_destroy(group);
    } else {
        cairo_pop_group_to_source(cr);
    }
    double alpha = box_alpha_now(def);
    cairo_set_operator(cr, bui_blend_operator(def ? def->mix_blend : CSS_MB_UNSET));
    int mask_x = 0, mask_y = 0;
    /* A mask is drawn in the coordinates of the box that declared it: the transforms of that box and of
     * those around it move both (CSS Transforms 1 section 3). */
    cairo_matrix_t turn;
    int turned = 0;
    if (def != NULL && def->mask_n > 0 && mbx != NULL) {
        int at = def->mask_ref1 > 0 ? def->mask_ref1 - 1 : mbx->block_id;
        rc_box known;                       /* a positioned box is in no layout: its own transform is all */
        turned = (mc != NULL && mc->w != NULL && mc->L != NULL && ov_box_bounds(mc->doc, mc->L, at, &known))
                     ? flow_matrix(mc->w, mc->L, at, mc->stop, mox, moy, &turn) == FLOW_MOVED
                     : box_transform_matrix(def, mox + mbx->x, moy + mbx->top, mbx->w, mbx->h, &turn);
    }
    cairo_save(cr);
    if (turned) cairo_transform(cr, &turn);
    cairo_surface_t *mask = bui_build_mask(cr, def, mbx, mox, moy, alpha, mc, &mask_x, &mask_y);
    if (mask != NULL) {
        cairo_mask_surface(cr, mask, (double)mask_x, (double)mask_y);
        cairo_surface_destroy(mask);
    } else {
        cairo_paint_with_alpha(cr, alpha);
    }
    cairo_restore(cr);
    cairo_set_operator(cr, CAIRO_OPERATOR_OVER);
    if (flt_surf != NULL) cairo_surface_destroy(flt_surf);
}

/* Paints one IN-FLOW box's decoration ONLY (M1.1 increment 4), compositing it
 * through an offscreen group when it forms a stacking context. Used where
 * grouping the box's own rows too (paint_box_and_direct_rows below) isn't worth
 * the added bookkeeping -- currently just the PDF path, whose pagination already
 * anchors box decoration to a page-specific box_oy per box, and which already
 * documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this way still shows the SAME artifact this file's opacity/blend work
 * was written to avoid elsewhere: its background/border fades or blends
 * correctly, but a row's own cascaded background-color (paint_content_row's
 * r->bg_rgb fill, a separate draw call) does not, and paints solid on top. */

void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                                         const rc_box *bx, double ox, double oy) {
    const pv_box_def *def = (bx->block_id >= 0) ? rd_box_at(w->doc, bx->block_id) : NULL;
    const ui_bg_image *bgimg = (def != NULL) ? find_bg_image(w, def->bg_image_url) : NULL;
    const ui_bg_image *bgimg2 = (def != NULL) ? find_bg_image(w, def->bg_image_url2) : NULL;
    const ui_theme *th = &w->theme;
    rc_box bx_anim = *bx;
    motion_background(def, &bx_anim);
    if (!box_forms_stacking_context(def)) {
        paint_box_decoration(cr, &bx_anim, ox, oy, bgimg, bgimg2, th);
        return;
    }
    cairo_matrix_t m;
    if (!box_transform_matrix(def, ox + bx->x, oy + bx->top, bx->w, bx->h, &m))
        return;
    bui_paint_backdrop_blur(cr, def, ox + bx->x, oy + bx->top, bx->w, bx->h);
    int group = bui_group_begin(cr, w, bx->block_id);
    cairo_save(cr);
    cairo_transform(cr, &m);
    paint_box_decoration(cr, &bx_anim, ox, oy, bgimg, bgimg2, th);
    cairo_restore(cr);
    bui_group_end(cr, w, group, bx, ox, oy, NULL);
}

/* Whether the line holds text of a box inside `owner` (a button's label): that box is painted after
 * its owner, so a line painted together with the owner would end up under it. */
static int row_holds_boxes(const rc_layout *L, const rc_row *r, int owner) {
    for (size_t k = r->first; r->kind == RC_TEXT && k < r->first + r->count && k < L->nfrag; ++k)
        if (L->frags[k].block_id >= 0 && L->frags[k].block_id != owner) return 1;
    return 0;
}

/* Paints one IN-FLOW box's decoration AND every row that belongs directly to it
 * (blk->block_id match), together, when the box forms a stacking context -- so a
 * translucent/blended box's background and its text row(s) fade or blend as ONE
 * coherent unit. Grouping decoration alone is not enough: a row's own background
 * fill (paint_content_row's r->bg_rgb branch) cascades the SAME author
 * background-color as the box, but paints in the caller's separate row pass --
 * left ungrouped, it shows as a solid, un-faded rectangle sitting on top of an
 * otherwise-correctly-translucent box, which looks more broken than doing
 * nothing. Consumed rows are marked in row_done (indexed like L->rows) so the
 * caller's row loop skips them. Glyph color still uses the pre-existing
 * pv_run.opacity/set_rgb_alpha path (untouched, already correct); this only adds
 * the row BACKGROUND and the box's own decoration to the group. A box that opens no
 * group paints its decoration only, and its rows stay in the normal row loop.
 * Does not recurse into nested child boxes/their rows -- a full nested layer tree
 * is out of scope, see spec/compositor.md. */
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
                                      const rc_box *bx, double left, double origin,
                                      double content_w, double page_w,
                                      double content_top, double content_h,
                                      int stop, char *row_done) {
    const pv_box_def *def = (bx->block_id >= 0) ? rd_box_at(w->doc, bx->block_id) : NULL;
    if (iscroll_out_of_view(&bx->view, bx->top, bx->h)) return;   /* scrolled out of its container */
    const ui_bg_image *bgimg = (def != NULL) ? find_bg_image(w, def->bg_image_url) : NULL;
    const ui_bg_image *bgimg2 = (def != NULL) ? find_bg_image(w, def->bg_image_url2) : NULL;
    const ui_theme *th = &w->theme;
    rc_box bx_anim = *bx;
    motion_background(def, &bx_anim);
    /* The transforms around the box move it too (Transforms 1 section 3): a flip inside a flip is
     * upright, not upside down. */
    cairo_matrix_t around, m;
    int moved = flow_matrix(w, L, (def != NULL) ? def->parent_id : -1, stop, left, origin, &around);
    if (!box_forms_stacking_context(def)) {
        if (moved == FLOW_NOT_RENDERED) return;
        cairo_save(cr);
        if (moved == FLOW_MOVED) cairo_transform(cr, &around);
        paint_box_decoration(cr, &bx_anim, left, origin, bgimg, bgimg2, th);
        cairo_restore(cr);
        return;
    }
    int shown = moved != FLOW_NOT_RENDERED
                && box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);
    if (shown && moved == FLOW_MOVED) cairo_matrix_multiply(&m, &m, &around);
    if (!shown) {
        /* Not rendered: neither the box nor its own rows (the caller's row pass
         * must not paint them untransformed either). */
        for (size_t j = 0; j < L->nrow && row_done != NULL; ++j)
            if (row_owner_block_id(L, &L->rows[j]) == bx->block_id) row_done[j] = 1;
        return;
    }
    double cull_y = content_top, cull_h = content_h;
    cull_band(&m, left, page_w, &cull_y, &cull_h);
    int group = bui_group_begin(cr, w, bx->block_id);
    /* Its rows are painted here only to compose with it; otherwise the row pass, after every box, has them. */
    int grouped = 0;
    for (int i = 0; i < w->nfade_open; ++i) grouped |= w->fade_open[i] == bx->block_id;
    cairo_save(cr);
    cairo_transform(cr, &m);
    paint_box_decoration(cr, &bx_anim, left, origin, bgimg, bgimg2, th);
    cairo_restore(cr);
    /* CSS 2.1 Appendix E: the context's background, then its negative z-index children, then its
     * content. After the rows, a `::before{z-index:-1}` backdrop covered the text it sits behind. */
    paint_owned_negz(cr, w, L, left, origin, content_top, content_h, page_w, bx->block_id);
    int ov_stack[OV_MAX_DEPTH] = {0};
    int ov_depth = 0;
    /* When overflow:hidden (or scroll/clip) is set on a box with a declared
     * height (including 0px), clip its own in-flow content to the padding edge
     * so height:0 + overflow:hidden hides all content (CSS standard overflow
     * clipping). */
    int own_clip = 0;
    if (def != NULL && ov_box_clips(def)) {
        double cy, cx, cw, ch;
        rc_box whole = *bx;                      /* every fragment of the box, not just this one */
        (void)ov_box_bounds(w->doc, L, bx->block_id, &whole);
        ov_content_rect(&whole, def, origin, left, &cy, &cx, &cw, &ch);
        if (bx->box_h_set && whole.h <= 0.0) ch = 0.0;   /* height:0 + overflow:hidden hides it all */
        cairo_save(cr);
        own_clip = 1;
        /* The box's own clip moves with its transform (Transforms 1 section 3): a selected tile
         * `transform:scale(.8); overflow:hidden` showed its image over the unscaled rect. */
        cairo_matrix_t ctm;
        cairo_get_matrix(cr, &ctm);
        cairo_transform(cr, &m);
        ov_clip_to(cr, def, whole.w, whole.h, cx, cy, cw, ch);
        cairo_set_matrix(cr, &ctm);
        cairo_clip(cr);
    }
    for (size_t j = 0; j < L->nrow; ++j) {
        const rc_row *r = &L->rows[j];
        if (!grouped || row_owner_block_id(L, r) != bx->block_id || row_holds_boxes(L, r, bx->block_id)) continue;
        /* The ANCESTORS' overflow clips do not move with the box itself. */
        ov_reconcile(cr, ov_stack, &ov_depth, w, def->parent_id, stop, L, origin, left);
        double ry = origin + r->top;
        if (!(ry + r->height < cull_y || ry > cull_y + cull_h)) {
            cairo_save(cr);
            cairo_transform(cr, &m);
            paint_content_row(cr, w, L, r, left, ry, content_w, page_w);
            cairo_restore(cr);
        }
        if (row_done != NULL) row_done[j] = 1;
    }
    while (ov_depth > 0) { cairo_restore(cr); ov_depth--; }
    if (own_clip) cairo_restore(cr);
    bui_group_end(cr, w, group, bx, left, origin,
                             &(bui_mask_ctx){ L, w->doc, w, stop });
}

/* Paints one Stage-2 out-of-flow positioned box: its decoration, then (if it holds
 * a paragraph/heading/link block) one synthetic text row at its content origin. v1
 * only paints the FIRST rd_block whose block_id matches; a positioned box with
 * multiple runs would be a follow-up. Honours overflow:hidden ancestor clipping via
 * ov_reconcile against the caller's clip stack. Shared by the negative-z (paints
 * BEHIND in-flow content) and non-negative-z (paints ABOVE) passes in
 * paint_structured/write_doc_png — CSS 2.1 Appendix E puts negative z-index
 * stacking contexts in a paint-order layer that precedes in-flow content, so the
 * two passes bracket the in-flow painting rather than running back-to-back (see
 * spec/compositor.md and cx_box_layer). No-ops on missing geometry/box-def
 * (fail-open on hostile/malformed input, matching the rest of the painter).
 *
 * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context
 * (box_forms_stacking_context: opacity<1, mix-blend != normal, isolation:isolate,
 * transform != none, or the position+z-index triggers cx_forms_stacking_context
 * already needed for paint ORDER) is composited as ONE unit -- its decoration and
 * content blended together first, then the whole result faded/blended -- not each
 * piece faded independently (naive per-draw alpha double-blends wherever e.g.
 * background and content overlap). cairo_push_group redirects the box's paint
 * calls to a fresh offscreen surface (bounded by the current clip, so this is
 * exactly the "layer" spec/compositor.md describes); bui_pop_group_composite
 * blends that surface back with the box's opacity and mix-blend-mode.
 * box_transform_matrix (M1.2 translate; M1.2b scale/rotate) shifts where
 * decoration/content PAINT -- the box's stored rect used for hit-testing is
 * untouched, see include/page_view.h. */
/* The stacking-context box that OWNS a negative-z positioned box: the nearest ancestor box
 * that forms a context (CSS 2.1 App E: a negative z-index paints in ITS context, just above
 * that context's background, not under the whole page). -1 = the root context, painted by
 * the global negative pass. A box inside a negative one goes with it. Fail-open: an owner that has no
 * box in the layout is not one. */
int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb) {
    int neg = bt_behind_root(w->doc->boxes, rd_box_count(w->doc), pb->box_index);
    const pv_box_def *def = neg >= 0 ? rd_box_at(w->doc, (size_t)neg) : NULL;
    if (def == NULL) return -1;
    int bid = def->parent_id;
    for (int guard = 0; bid >= 0 && guard < 256; ++guard) {
        const pv_box_def *d = rd_box_at(w->doc, (size_t)bid);
        if (d == NULL) return -1;
        if (box_forms_stacking_context(d)) {
            for (size_t i = 0; i < L->nbox; ++i)
                if (L->boxes[i].block_id == bid) return bid;
            return -1;
        }
        bid = d->parent_id;
    }
    return -1;
}

size_t behind_count(const browser_window *w, const rc_layout *L) {
    return bt_behind_count(w->doc->boxes, rd_box_count(w->doc), L->positioned, L->npositioned);
}

/* Stage 2f: paints one out-of-flow subtree's own layout at its translation. The
 * anchor's decoration is painted flat (the caller already opened its stacking
 * group and transform); every other box keeps its own stacking behaviour, exactly
 * as in the page flow. */
/* The scroll a viewport-pinned box adds back to the page origin in this frame: the window's
 * pin_dy for a box bt_fixed_pinned accepts, 0 otherwise (and always 0 in PNG/PDF, which
 * paint the whole page at scroll 0). */
double pinned_dy_at(const browser_window *w, int box_index, double pin) {
    if (pin == 0.0 || w->doc == NULL) return 0.0;
    return bt_fixed_pinned(w->doc->boxes, rd_box_count(w->doc), box_index) ? pin : 0.0;
}

static double pinned_dy(const browser_window *w, int box_index) {
    return pinned_dy_at(w, box_index, w->pin_dy);
}

/* The outermost box between `box` (inclusive) and `anchor` (exclusive) that is an in-flow
 * positioned box with a positive z-index, or a faded one (bt_fades): a stacking level of its own inside the anchor's context
 * (CSS 2.1 App E step 9), painted above the anchor's z:0 positioned children. -1 when none. */
static int sub_defer_root(const rd_doc *doc, int box, int anchor) {
    size_t nbox = rd_box_count(doc);
    int found = -1;
    for (size_t guard = 0; box >= 0 && (size_t)box < nbox && box != anchor && guard < nbox; ++guard) {
        const pv_box_def *d = &doc->boxes[box];
        if ((d->position == CSS_POS_RELATIVE && d->z_index != CSS_LEN_UNSET && d->z_index > 0) ||
            (d->position == CSS_POS_STICKY && (d->z_index == CSS_LEN_UNSET || d->z_index >= 0)) ||
            bt_fades(doc->boxes, nbox, (size_t)box)) found = box;
        box = d->parent_id;
    }
    return (box == anchor) ? found : -1;
}

int box_within(const rd_doc *doc, int box, int root) {
    size_t nbox = rd_box_count(doc);
    for (size_t guard = 0; box >= 0 && (size_t)box < nbox && guard < nbox; ++guard) {
        if (box == root) return 1;
        box = doc->boxes[box].parent_id;
    }
    return 0;
}

/* Whether a box of a sub-layout waits in the queue as part of a positive-z subtree. */
static int sub_is_queued(const browser_window *w, const rc_oof_sub *sub, int box, int anchor) {
    int dr = w->nsub_defer > 0 ? sub_defer_root(w->doc, box, anchor) : -1;
    for (int k = 0; dr >= 0 && k < w->nsub_defer; ++k)
        if (w->sub_defer[k].sub == sub && w->sub_defer[k].root == dr) return 1;
    return 0;
}

int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f) {
    const struct frag_pass *p = &w->frag_pass;
    if (p->L != L) return 1;
    if (p->sub == NULL) return defer_wants(L, f->block_id, p->root);
    return p->root >= 0 ? box_within(w->doc, f->block_id, p->root) : !sub_is_queued(w, p->sub, f->block_id, p->anchor);
}

int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r) {
    for (size_t k = r->first; r->kind == RC_TEXT && k < r->first + r->count && k < L->nfrag; ++k)
        if (frag_in_pass(w, L, &L->frags[k])) return 1;
    return 0;
}

/* The decoration of an out-of-flow box whose subtree was laid out: painted before the box clips, since
 * overflow clips at the padding edge and the border is outside (CSS Overflow 3 section 3). */
static void paint_sub_anchor(cairo_t *cr, const browser_window *w, const rc_oof_sub *sub, int anchor,
                             double left, double origin) {
    const pv_box_def *def = rd_box_at(w->doc, (size_t)anchor);
    for (size_t bi = 0; bi < sub->L->nbox; ++bi) {
        rc_box ba = sub->L->boxes[bi];
        if (ba.block_id != anchor) continue;
        motion_background(def, &ba);
        paint_box_decoration(cr, &ba, left + sub->dx, origin + sub->dy,
                             def ? find_bg_image(w, def->bg_image_url) : NULL,
                             def ? find_bg_image(w, def->bg_image_url2) : NULL, &w->theme);
    }
}

/* only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the
 * positive-z subtrees, which are queued in w->sub_defer. only_root >= 0: that subtree only. */
void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                          int anchor, double left, double origin, double page_w,
                          double content_top, double content_h, int only_root) {
    const rc_layout *Ls = sub->L;
    double sl = left + sub->dx, so = origin + sub->dy;
    char *row_done = (Ls->nrow > 0) ? (char *)calloc(Ls->nrow, 1) : NULL;
    int collect = (only_root < 0 && w->sub_defer_on);
    flow_fade whole;
    if (!flow_root_open(cr, w, only_root, &whole)) { free(row_done); return; }
    struct frag_pass outer_pass = w->frag_pass;
    w->frag_pass = (struct frag_pass){ Ls, sub, only_root, anchor };
    int ov_stack[OV_MAX_DEPTH] = {0};
    int ov_depth = 0;
    for (size_t bi = 0; bi < Ls->nbox; ++bi) {
        const rc_box *bx = &Ls->boxes[bi];
        if (only_root >= 0) {
            if (!box_within(w->doc, bx->block_id, only_root)) continue;
        } else if (collect) {
            int dr = sub_defer_root(w->doc, bx->block_id, anchor);
            if (dr >= 0) {
                int have = 0;
                for (int k = 0; k < w->nsub_defer; ++k)
                    if (w->sub_defer[k].sub == sub && w->sub_defer[k].root == dr) have = 1;
                if (!have && w->nsub_defer < (int)(sizeof w->sub_defer / sizeof w->sub_defer[0])) {
                    struct sub_defer_item *it = &w->sub_defer[w->nsub_defer++];
                    memset(it, 0, sizeof *it);
                    it->sub = sub; it->anchor = anchor; it->root = dr;
                    it->z = (w->doc->boxes[dr].z_index == PV_LEN_UNSET) ? 0 : w->doc->boxes[dr].z_index;
                    it->left = left; it->origin = origin; it->page_w = page_w;
                    it->ct = content_top; it->ch = content_h;
                    have = 1;
                }
                if (have) continue;   /* a full queue paints in place (old order) */
            }
        }
        if (bx->block_id == anchor) continue;   /* paint_sub_anchor drew it, outside its own clip */
        flow_fade fade;
        ov_reconcile_box(cr, ov_stack, &ov_depth, w, bx->block_id, anchor, Ls, so, sl);
        if (!flow_group_open(cr, w, bx->block_id, anchor, &fade)) continue;
        paint_box_and_direct_rows(cr, w, Ls, bx, sl, so, sub->w, page_w,
                                  content_top, content_h, anchor, row_done);
        flow_group_close(cr, w, &fade);
    }
    for (size_t i = 0; i < Ls->nrow; ++i) {
        if (row_done != NULL && row_done[i]) continue;
        const rc_row *r = &Ls->rows[i];
        int owner = row_owner_block_id(Ls, r);
        int own = only_root >= 0 ? box_within(w->doc, owner, only_root) : !sub_is_queued(w, sub, owner, anchor);
        if (!own && !row_in_pass(w, Ls, r)) continue;
        double ry = so + r->top;
        cairo_matrix_t around;
        if (iscroll_out_of_view(&r->view, r->top, r->height)) continue;
        if (!flow_span_shown(w, Ls, owner, anchor, sl, so, page_w, ry, r->height, 0.0,
                             content_top, content_h, &around)) continue;
        ov_reconcile(cr, ov_stack, &ov_depth, w, owner, anchor, Ls, so, sl);
        flow_fade fade;
        cairo_save(cr);
        cairo_transform(cr, &around);
        if (flow_row_open(cr, w, r, owner, anchor, ry, &fade)) {
            paint_content_row_ex(cr, w, Ls, r, sl, ry, sub->w, page_w, own ? ROW_PAINT_ALL : ROW_PAINT_CONTENT);
            flow_row_close(cr, w, &fade);
        }
        cairo_restore(cr);
    }
    while (ov_depth > 0) { cairo_restore(cr); ov_depth--; }
    w->frag_pass = outer_pass;
    flow_group_close(cr, w, &whole);
    free(row_done);
}

static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
                                    const bt_positioned *pb, const pv_box_def *def, double left,
                                    double origin, double content_top, double content_h,
                                    double page_w, const rc_layout *L);

void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                                 const bt_positioned *pb, double left, double origin,
                                 double content_top, double content_h, double page_w,
                                 int *clip_stack, int *clip_depth, const rc_layout *L) {
    if (pb->w < 1.0 || pb->h < 1.0) return;
    const pv_box_def *def = rd_box_at(w->doc, pb->box_index);
    if (def == NULL) return;
    /* Stage 2b visibility gate: a positioned box with visibility:hidden/collapse
     * on itself or an ancestor box paints nothing (out-of-flow reserves no
     * in-flow space, so nothing is reserved either). Pure walk, cycle-bounded. */
    if (bt_box_hidden(w->doc->boxes, rd_box_count(w->doc), pb->box_index)) return;
    /* position:fixed (or inside it): its containing block is the viewport, so in the
     * window it stays where it was laid out at scroll 0 (spec/box_engine.md). */
    origin += pinned_dy(w, (int)pb->box_index);
    /* Constrain the positioned box to its overflow:hidden ancestors. */
    ov_reconcile_at(cr, clip_stack, clip_depth, w, (int)pb->box_index, -1, L, origin, left, OWN_NONE);
    cairo_matrix_t outer;
    cairo_get_matrix(cr, &outer);
    flow_fade fade;                                    /* a negative-z box paints inside its owner's group */
    if (!flow_group_open(cr, w, (int)pb->box_index, negz_owner_box(w, L, pb), &fade)) return;
    cairo_matrix_t around;
    int moved = flow_matrix(w, L, def->parent_id, -1, left, origin, &around);
    if (moved != FLOW_NOT_RENDERED) {
        if (moved == FLOW_MOVED) cairo_transform(cr, &around);
        /* The ancestors' transforms move this box too: what is on screen is judged after them. */
        cairo_matrix_t above, undo = outer;
        cairo_get_matrix(cr, &above);
        if (cairo_matrix_invert(&undo) == CAIRO_STATUS_SUCCESS) {
            cairo_matrix_multiply(&above, &above, &undo);
            cull_band(&above, left, page_w, &content_top, &content_h);
        }
        paint_positioned_placed(cr, w, th, pb, def, left, origin, content_top, content_h, page_w, L);
    }
    cairo_set_matrix(cr, &outer);
    flow_group_close(cr, w, &fade);
}

/* Paints it in the space its ancestors' transforms left, its clips already open. */
static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
                                    const bt_positioned *pb, const pv_box_def *def, double left,
                                    double origin, double content_top, double content_h,
                                    double page_w, const rc_layout *L) {
    /* A non-invertible transform: the box and its subtree are not rendered. */
    cairo_matrix_t m;
    if (!box_transform_matrix(def, left + pb->x, origin + pb->y, pb->w, pb->h, &m))
        return;

    /* clip: rect(...) for this positioned box (CSS 2.1 §11.1.2). The rect is
     * relative to the border-box top-left; auto on a side means the edge. */
    int clip_saved = 0;
    if (def->clip_top != PV_LEN_UNSET || def->clip_right != PV_LEN_UNSET
        || def->clip_bottom != PV_LEN_UNSET || def->clip_left != PV_LEN_UNSET) {
        /* An edge is its px part plus a per-mille share of the border box (clip-path:
         * inset() writes both halves; clip: rect() only the px one). */
        double c_l = (def->clip_left  != PV_LEN_UNSET)
            ? (double)def->clip_left + (double)def->clip_left_pm * pb->w / 1000.0 : 0.0;
        double c_t = (def->clip_top   != PV_LEN_UNSET)
            ? (double)def->clip_top + (double)def->clip_top_pm * pb->h / 1000.0 : 0.0;
        double c_r = (def->clip_right != PV_LEN_UNSET)
            ? (double)def->clip_right + (double)def->clip_right_pm * pb->w / 1000.0 : pb->w;
        double c_b = (def->clip_bottom!= PV_LEN_UNSET)
            ? (double)def->clip_bottom + (double)def->clip_bottom_pm * pb->h / 1000.0 : pb->h;
        double c_w = c_r - c_l, c_h = c_b - c_t;
        if (c_w >= 0.0 && c_h >= 0.0) {
            cairo_save(cr);
            clip_saved = 1;
            cairo_rectangle(cr, left + pb->x + c_l, origin + pb->y + c_t, c_w, c_h);
            cairo_clip(cr);
        }
    }

    int shape_saved = clip_to_shape(cr, def, left + pb->x, origin + pb->y, pb->w, pb->h);
    int needs_group = box_forms_stacking_context(def), group = 0;
    double cull_y = content_top, cull_h = content_h;
    cull_band(&m, left, page_w, &cull_y, &cull_h);
    if (needs_group) {
        bui_paint_backdrop_blur(cr, def, left + pb->x, origin + pb->y, pb->w, pb->h);
        group = bui_group_begin(cr, w, (int)pb->box_index);
    }

    /* Build a transient rc_box for the existing paint helper. */
    rc_box bx = {
        .x = pb->x, .top = pb->y, .w = pb->w, .h = pb->h, .block_id = -1,
        .bord_tw = def->bord_tw, .bord_rw = def->bord_rw,
        .bord_bw = def->bord_bw, .bord_lw = def->bord_lw,
        .bord_ts = def->bord_ts, .bord_rs = def->bord_rs,
        .bord_bs = def->bord_bs, .bord_ls = def->bord_ls,
        .bord_tc = def->bord_tc, .bord_rc = def->bord_rc,
        .bord_bc = def->bord_bc, .bord_lc = def->bord_lc,
        .radius_c = { box_edge_px(def->border_radius),
                      box_edge_px(def->border_radius_tr),
                      box_edge_px(def->border_radius_br),
                      box_edge_px(def->border_radius_bl) },
        .bsh_dx = def->bsh_dx, .bsh_dy = def->bsh_dy,
        .bsh_blur = def->bsh_blur, .bsh_spread = def->bsh_spread,
        .bsh_color = def->bsh_color, .bsh_inset = def->bsh_inset,
        .bsh_n = def->bsh_n,
        .outline_w = def->outline_w, .outline_style = def->outline_style,
        .outline_color = def->outline_color,
        .bg_rgb = def->bg_rgb,
        .bg_alpha = def->bg_alpha,
        .grad_n = def->grad_n, .grad_angle = def->grad_angle,
        .grad_c = { def->grad_c0, def->grad_c1, def->grad_c2, def->grad_c3 },
        .grad_radial = def->bg_grad_radial,
        .rad_size = def->bg_rad_size, .rad_cx = def->bg_rad_cx, .rad_cy = def->bg_rad_cy,
        .rad_rx = def->bg_rad_rx, .rad_ry = def->bg_rad_ry,
        .canvas_bg = def->canvas_bg,
        .bg_size = def->bg_size, .bg_repeat = def->bg_repeat,
        .bg_pos_x = def->bg_pos_x, .bg_pos_y = def->bg_pos_y,
        .bg_pos_x_pct = def->bg_pos_x_pct, .bg_pos_y_pct = def->bg_pos_y_pct,
        .bg_size_w = def->bg_size_w, .bg_size_h = def->bg_size_h,
        .bg_size_w_pct = def->bg_size_w_pct, .bg_size_h_pct = def->bg_size_h_pct,
    };
    memcpy(bx.grad_pos, def->bg_grad_pos, sizeof bx.grad_pos);
    memcpy(bx.grad_c + 4, def->grad_more, sizeof def->grad_more);
    memcpy(bx.bg2_geo, def->bg2_geo, sizeof bx.bg2_geo);
    bx.grad_behind = def->bg_image_url[0] != '\0';
    motion_background(def, &bx);
    memcpy(bx.bsh_x, def->bsh_x, sizeof bx.bsh_x);
    const ui_bg_image *bgimg = find_bg_image(w, def->bg_image_url);
    const ui_bg_image *bgimg2 = find_bg_image(w, def->bg_image_url2);
    const rc_oof_sub *sub = (L != NULL && L->oof_sub != NULL && pb->box_index < L->noof_sub
                             && L->oof_sub[pb->box_index].L != NULL)
                            ? &L->oof_sub[pb->box_index] : NULL;
    if (needs_group) { cairo_save(cr); cairo_transform(cr, &m); }
    if (sub == NULL) paint_box_decoration(cr, &bx, left, origin, bgimg, bgimg2, th);
    else paint_sub_anchor(cr, w, sub, (int)pb->box_index, left, origin);
    if (needs_group) cairo_restore(cr);
    /* A box that clips (overflow other than visible) clips its OWN content to its
     * padding box (CSS Overflow 3 2.2). ov_reconcile only knows in-flow rc_boxes,
     * so a positioned box's own clip is set here -- without it the visually-hidden
     * idiom (`.sr-only`: absolute, 1x1, overflow:hidden) painted its whole label. */
    int own_clip = ov_box_clips(def);
    if (own_clip) {
        double obl = box_edge_px(def->bord_lw), obr = box_edge_px(def->bord_rw);
        double obt = box_edge_px(def->bord_tw), obb = box_edge_px(def->bord_bw);
        double ow = pb->w - obl - obr, oh = pb->h - obt - obb;
        cairo_save(cr);
        /* The clip belongs to the box, so it moves with the box's transform: built untransformed it
         * stayed where the box was laid out while its text was translated out of it (Facebook's
         * floating field label, translateY(-13px) + overflow:hidden, lost its top half). */
        cairo_matrix_t keep;
        cairo_get_matrix(cr, &keep);
        if (needs_group) cairo_transform(cr, &m);
        ov_clip_to(cr, def, pb->w, pb->h, left + pb->x + obl, origin + pb->y + obt,
                   (ow > 0.0) ? ow : 0.0, (oh > 0.0) ? oh : 0.0);
        cairo_set_matrix(cr, &keep);
        cairo_clip(cr);
    }
    /* Stage 2f: the subtree's real layout, when it was built. */
    if (sub != NULL) {
        if (needs_group) { cairo_save(cr); cairo_transform(cr, &m); }
        int first = w->nsub_defer;
        int was_on = w->sub_defer_on;
        /* A group that changes how the box composites (opacity, blend, filter, transform) keeps
         * its subtree inside it; a context made only by z-index does not change pixels. */
        int alters = (def->opacity >= 0 && def->opacity < 100) || def->mix_blend != 0
                     || (def->filter_blur != 0 && def->filter_blur != PV_LEN_UNSET)
                     || def->transform_tx != PV_LEN_UNSET || def->transform_ty != PV_LEN_UNSET
                     || def->transform_sx != PV_LEN_UNSET || def->transform_tx_pct != 0
                     || def->transform_ty_pct != 0;
        if (needs_group && alters) w->sub_defer_on = 0;
        paint_oof_sub(cr, w, sub, (int)pb->box_index, left, origin, page_w,
                      cull_y, cull_h, -1);
        w->sub_defer_on = was_on;
        for (int k = first; k < w->nsub_defer && own_clip; ++k) {   /* deferred, still clipped */
            double obl = box_edge_px(def->bord_lw), obr = box_edge_px(def->bord_rw);
            double obt = box_edge_px(def->bord_tw), obb = box_edge_px(def->bord_bw);
            w->sub_defer[k].clip = 1;
            w->sub_defer[k].clx = left + pb->x + obl; w->sub_defer[k].cly = origin + pb->y + obt;
            w->sub_defer[k].clw = pb->w - obl - obr;  w->sub_defer[k].clh = pb->h - obt - obb;
        }
        if (needs_group) cairo_restore(cr);
    }
    /* Stage 2d: paint every block of the box's out-of-flow SUBTREE (nearest
     * absolute/fixed anchor == this box), stacked one line per block inside the
     * content origin -- not just the first block whose block_id matches. A block
     * under a hidden child box is skipped individually; a nested absolute box's
     * content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL) {
        size_t doc_nbox = rd_box_count(w->doc);
        double edge_l = box_edge_px(def->bord_lw) + ((def->pad_l > 0) ? (double)def->pad_l : 0.0);
        double edge_t = box_edge_px(def->bord_tw) + ((def->pad_t > 0) ? (double)def->pad_t : 0.0);
        double edge_r = box_edge_px(def->bord_rw) + ((def->pad_r > 0) ? (double)def->pad_r : 0.0);
        double cx = pb->x + edge_l;
        double cy = pb->y + edge_t;
        double cw = pb->w - edge_l - edge_r;
        if (cw < 1.0) cw = 1.0;
        double pen_x = cx;  /* inline advance for continuation runs on one line */
        int seen = 0;
        for (size_t bi = 0; bi < rd_count(w->doc); ++bi) {
            const rd_block *b = rd_at(w->doc, bi);
            if (b->block_id < 0 ||
                bt_oof_anchor(w->doc->boxes, doc_nbox, b->block_id) != (int)pb->box_index) {
                if (seen) break;  /* the subtree run is consecutive: past its end */
                continue;
            }
            /* A hidden child box inside a visible positioned box: skip its rows. */
            if ((size_t)b->block_id != pb->box_index &&
                bt_box_hidden(w->doc->boxes, doc_nbox, (size_t)b->block_id)) {
                seen = 1;
                continue;
            }
            if (b->kind == RD_INPUT) {
                if (needs_group) { cairo_save(cr); cairo_transform(cr, &m); }
                draw_input_row(cr, w, b, left + cx, cw, origin + cy, 0, pb->h);
                if (needs_group) cairo_restore(cr);
                control_font(cr, &w->theme, b);
                cairo_font_extents_t fei;
                cairo_font_extents(cr, &fei);
                double ppx, ppy;
                control_pad(w, b, &ppx, &ppy);
                cy += fei.height + 2.0 * ppy;
                seen = 1;
                continue;
            }
            if (b->kind == RD_VIDEO) {
                double dw, dh;
                video_display_size(w, b, cw, &dw, &dh);
                if (needs_group) { cairo_save(cr); cairo_transform(cr, &m); }
                paint_video_row(cr, w, b, left + cx, origin + cy, dw, dh);
                if (needs_group) cairo_restore(cr);
                cy += dh;
                seen = 1;
                continue;
            }
            if (b->kind == RD_IMAGE) {
                if (needs_group) { cairo_save(cr); cairo_transform(cr, &m); }
                paint_image_row(cr, w, b, left + cx, origin + cy, cw, 0, 0);
                if (needs_group) cairo_restore(cr);
                double dw, dh;
                cy += image_display_size(w, b, cw, &dw, &dh) ? dh : 0.0;
                seen = 1;
                continue;
            }
            if (b->kind != RD_PARAGRAPH && b->kind != RD_HEADING &&
                b->kind != RD_LINK) {
                seen = 1;
                continue;
            }
            content_font(cr, th->body_font, b->bold, b->italic, CSS_FF_UNSET, 0);
            cairo_font_extents_t fe;
            cairo_font_extents(cr, &fe);
            /* A continuation run (no break) shares the previous block's line and
             * advances the pen; a break starts a fresh line at the content left. */
            if (seen && b->block_break) { cy += fe.height; pen_x = cx; }
            rc_frag fg = {
                .x = 0, .width = 0, .font_size = th->body_font,
                .bold = b->bold, .italic = b->italic,
                .underline = 0, .strike = 0, .overline = 0,
                .color = th->text,
                .text = b->text, .len = strlen(b->text),
                .href = b->href, .node_id = b->node_id,
                .family = CSS_FF_UNSET, .transform = 0,
                .letter_spacing = 0, .valign_dy = 0,
                .shadow_dx = 0, .shadow_dy = 0, .shadow_color = -1,
                .opacity = -1,
                /* -1 = no inline background. Omitting it would zero-init to 0, which
                 * is a VALID colour (black) rather than "unset", and the per-fragment
                 * fill would paint a black rect over the positioned box. */
                .bg_rgb = -1,
            };
            cairo_text_extents_t te;
            cairo_text_extents(cr, b->text, &te);
            fg.width = te.x_advance;
            rc_row row = {
                .kind = RC_TEXT, .top = cy, .height = fe.height,
                .ascent = fe.ascent, .first = 0, .count = 1,
                .banner = 0, .bg_rgb = (!w->force_theme) ? b->bg_rgb : -1,
                .x_off = pen_x, .align = 0, .blk = b,
            };
            rc_layout mini = { .frags = &fg, .nfrag = 1, .capfrag = 1,
                               .rows = &row, .nrow = 1, .caprow = 1,
                               .boxes = NULL, .nbox = 0, .capbox = 0,
                               .total_h = pb->h, .npositioned = 0 };
            double ry = origin + cy;
            seen = 1;
            pen_x += fg.width;
            if (ry + fe.height < cull_y || ry > cull_y + cull_h)
                continue;  /* off-screen row: skip the paint, keep stacking */
            if (needs_group) { cairo_save(cr); cairo_transform(cr, &m); }
            paint_content_row(cr, w, &mini, &row, left, ry, cw, page_w);
            if (needs_group) cairo_restore(cr);
        }
    }

    if (own_clip) cairo_restore(cr);
    if (needs_group) bui_group_end(cr, w, group, &bx, left, origin,
                                                &(bui_mask_ctx){ L, w->doc, w, def->parent_id });
    if (shape_saved) cairo_restore(cr);
    if (clip_saved) cairo_restore(cr);
}

/* Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after
 * that box's own decoration and before its in-flow descendants (see negz_owner_box). */
void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,
                             double origin, double content_top, double content_h,
                             double page_w, int owner) {
    int ov_stack[OV_MAX_DEPTH] = {0};
    int ov_depth = 0;
    size_t behind = behind_count(w, L);
    for (size_t i = 0; i < behind; ++i) {
        if (negz_owner_box(w, L, &L->positioned[i]) != owner) continue;
        paint_positioned_one(cr, w, &w->theme, &L->positioned[i], left, origin,
                             content_top, content_h, page_w, ov_stack, &ov_depth, L);
    }
    while (ov_depth > 0) { cairo_restore(cr); ov_depth--; }
}

/* R6: recursively paints child boxes of `parent_id` that form stacking
 * contexts, inside the parent's already-open cairo group. Non-SC children
 * are painted flat. Marks children in box_done. */
void paint_nested_children(cairo_t *cr, browser_window *w,
                                   const rc_layout *L, int parent_id,
                                   double left, double origin, double content_w,
                                   double content_top, double content_h,
                                   char *box_done, char *row_done) {
    for (size_t j = 0; j < L->nbox; ++j) {
        if (box_done != NULL && box_done[j]) continue;
        int cbid = L->boxes[j].block_id;
        if (cbid < 0) continue;
        const pv_box_def *cdef = rd_box_at(w->doc, cbid);
        if (cdef == NULL || cdef->parent_id != parent_id) continue;
        int csc = box_forms_stacking_context(cdef);
        int ov_stack[OV_MAX_DEPTH] = {0}, ov_depth = 0;
        if (csc) {
            ov_reconcile_box(cr, ov_stack, &ov_depth, w, cbid, -1, L, origin, left);
            bui_paint_backdrop_blur(cr, cdef, left + L->boxes[j].x,
                                    origin + L->boxes[j].top,
                                    L->boxes[j].w, L->boxes[j].h);
            int group = bui_group_begin(cr, w, cbid);
            paint_box_and_direct_rows(cr, w, L, &L->boxes[j], left, origin,
                                       content_w, (double)w->width, content_top,
                                       content_h, -1, row_done);
            box_done[j] = 1;
            paint_nested_children(cr, w, L, cbid, left, origin, content_w,
                                  content_top, content_h, box_done, row_done);
            bui_group_end(cr, w, group, &L->boxes[j], left, origin,
                                    &(bui_mask_ctx){ L, w->doc, w, -1 });
        } else {
            /* A non-context child paints only its decoration here (its rows stay in the
             * caller's row pass, which culls them itself): off screen, there is nothing to
             * draw. Culled where its transforms put it, grown by its ink reach. */
            const rc_box *cb = &L->boxes[j];
            cairo_matrix_t around;
            if (flow_span_shown(w, L, cbid, -1, left, origin, (double)w->width, origin + cb->top, cb->h,
                                box_ink_reach(cb), content_top, content_h, &around)) {
                ov_reconcile_box(cr, ov_stack, &ov_depth, w, cbid, -1, L, origin, left);
                paint_box_and_direct_rows(cr, w, L, cb, left, origin,
                                           content_w, (double)w->width, content_top,
                                           content_h, -1, row_done);
            }
            box_done[j] = 1;
        }
        while (ov_depth > 0) { cairo_restore(cr); --ov_depth; }
    }
}
